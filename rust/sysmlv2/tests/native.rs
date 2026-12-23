//! Tests against the real native library (in-process cases of `python/tests/test_native.py`).
//!
//! The library has one process-wide context and Rust runs tests in parallel, so everything that
//! changes limits lives in one test that restores generous limits at the end; `LIMITS_LOCK`
//! keeps the other tests from running while limits are tightened.

use std::sync::{Mutex, MutexGuard, Once};

use serde_json::json;
use sysmlv2::{Category, CheckRequest, ErrorKind, Error, Limits, Source};

static LIMITS_LOCK: Mutex<()> = Mutex::new(());
static PRELOAD: Once = Once::new();

/// Serializes against the limits test and preloads `Parts` once (the first request that needs it takes long).
fn setup() -> MutexGuard<'static, ()> {
    let guard = LIMITS_LOCK.lock().unwrap_or_else(|e| e.into_inner());
    PRELOAD.call_once(|| {
        sysmlv2::preload(["Parts"]).expect("preload");
    });
    guard
}

fn generous_limits() -> Limits {
    Limits::default().max_bytes(100 * 1024).max_diagnostics(200).max_model_elements(20000)
}

#[test]
fn valid_text() {
    let _g = setup();
    let result = sysmlv2::check("package P { part def A; part a : A; }").unwrap();
    assert!(result.ok() && result.error.is_none());
    assert!(result.diagnostics.is_empty());
    assert!(result.elements.iter().any(|e| e.metaclass == "PartDefinition" && e.qualified_name == "P::A"));
    assert!(result.model.is_none());
}

#[test]
fn syntax_error_has_line() {
    let _g = setup();
    let result = sysmlv2::check("package P {\n  part def A\n}").unwrap();
    assert!(!result.ok());
    let grammar = result.diagnostics.iter().find(|d| d.category == Category::Grammar).expect("grammar error");
    assert_eq!(grammar.source, Source::Syntax);
    assert_eq!(grammar.line, Some(3));
}

#[test]
fn unresolved_name() {
    let _g = setup();
    let result = sysmlv2::check("package P { part x : Unknown; }").unwrap();
    let unresolved = result.diagnostics.iter().find(|d| d.source == Source::Unresolved).expect("unresolved");
    assert_eq!(unresolved.category, Category::Logic);
    assert_eq!(unresolved.name.as_deref(), Some("Unknown"));
    assert!(!result.ok());
}

#[test]
fn required_elements() {
    let _g = setup();
    let result = CheckRequest::new("package P { part def A; }")
        .required_elements([("PartDefinition", "A"), ("PartDefinition", "Missing")])
        .run()
        .unwrap();
    let required: Vec<_> = result.diagnostics.iter().filter(|d| d.source == Source::Required).collect();
    assert_eq!(required.len(), 1);
    assert_eq!(required[0].name.as_deref(), Some("Missing"));
    assert_eq!(required[0].category, Category::Logic);
    assert!(!result.ok());
}

#[test]
fn given_text_errors_are_separate() {
    let _g = setup();
    let result =
        CheckRequest::new("package P { part def A; }").given_text("package G { part def B }").run().unwrap();
    assert!(result.ok()); // the given text's errors do not count against the text
    assert!(!result.given_text_errors.is_empty());
    assert_eq!(result.given_text_errors[0].category, Category::Grammar);
}

#[test]
fn given_text_is_usable() {
    let _g = setup();
    let result = CheckRequest::new("package P { import G::*; part x : B; }")
        .given_text("package G { part def B; }")
        .run()
        .unwrap();
    assert!(result.ok(), "{:?}", result.diagnostics);
}

#[test]
fn model_contents() {
    let _g = setup();
    let result = sysmlv2::parse("package P { part def A; }").unwrap();
    assert!(result.ok() && !result.model_incomplete && result.model_errors == 0);
    let model = result.model.as_ref().expect("model");
    assert_eq!(model.root().expect("root")["@type"], "Namespace");
    let parts = model.of_type("PartDefinition");
    assert_eq!(parts.len(), 1);
    let part = parts[0];
    assert_eq!(part["declaredName"], "A");
    assert_eq!(model.find("P::A"), Some(part));
    assert_eq!(model.by_id(part["@id"].as_str().unwrap()), Some(part));
    let package = model.find("P").expect("package P");
    assert_eq!(model.resolve_one(&part["owner"]), Some(package));
    assert!(model.owned_elements(package).contains(&part));
    assert!(model.owned_elements(model.root().unwrap()).contains(&package));
    // every non-null reference to a text element resolves
    for element in model {
        if let Some(reference) = element.get("owningNamespace").filter(|r| !r.is_null()) {
            assert!(model.resolve_one(reference).is_some());
        }
    }
}

#[test]
fn model_flag_and_request_id() {
    let _g = setup();
    let result = CheckRequest::new("package P;").model(true).request_id(json!("r-1")).run().unwrap();
    assert!(result.model.is_some());
    assert_eq!(result.request_id, Some(json!("r-1")));
}

#[test]
fn preload_returns_count() {
    let _g = setup();
    assert!(sysmlv2::preload(["Parts"]).is_ok());
    assert!(sysmlv2::preload(Vec::<String>::new()).is_ok());
}

#[test]
fn unicode_text() {
    let _g = setup();
    let result = CheckRequest::new("package P { part def 'Käfer €'; }")
        .required_element("PartDefinition", "Käfer €")
        .run()
        .unwrap();
    assert!(result.ok(), "{:?}", result.diagnostics);
}

#[test]
fn nul_byte_in_text_does_not_crash() {
    let _g = setup();
    // The request JSON escapes the NUL as \u0000, so the native call is made; the library must cope.
    let result = sysmlv2::check("package P { }\0");
    assert!(result.is_ok(), "{result:?}");
}

#[test]
fn nul_byte_in_package_name_is_not_truncated() {
    // Preload names go through serde_json (the NUL is escaped), so the name reaches the library whole and not as the
    // truncated C string "Parts": it is an unknown package, nothing is loaded.
    let _g = setup();
    assert_eq!(sysmlv2::preload(["Parts\0x"]).unwrap(), 0);
}

#[test]
fn concurrent_checks() {
    let _g = setup();
    let handles: Vec<_> = (0..4)
        .map(|i| {
            std::thread::spawn(move || {
                let text = format!("package P{i} {{ part def A; }}");
                let result = sysmlv2::check(&text).unwrap();
                assert!(result.ok());
                assert!(result.elements.iter().any(|e| e.qualified_name == format!("P{i}::A")));
            })
        })
        .collect();
    for h in handles {
        h.join().unwrap();
    }
}

/// Everything that changes global limits; restores generous limits at the end (also on failure).
#[test]
fn limits() {
    let _g = setup();
    struct Restore;
    impl Drop for Restore {
        fn drop(&mut self) {
            let _ = sysmlv2::configure(&generous_limits());
        }
    }
    let _restore = Restore;

    sysmlv2::configure(&Limits::default().max_bytes(50)).unwrap();
    let result = sysmlv2::check(&format!("package P {{ {} }}", "part def A; ".repeat(20))).unwrap();
    assert_eq!(result.error, Some(ErrorKind::TooLarge));
    assert!(!result.ok());
    assert!(result.error_message.as_deref().is_some_and(|m| !m.is_empty()));

    // validation and no-op
    assert!(matches!(sysmlv2::configure(&Limits::default().max_bytes(1u64 << 63)), Err(Error::InvalidInput(_))));
    sysmlv2::configure(&Limits::default()).unwrap();
    // still tight: the rejected and the empty configuration did not change anything
    let again = sysmlv2::check(&format!("package P {{ {} }}", "part def A; ".repeat(20))).unwrap();
    assert_eq!(again.error, Some(ErrorKind::TooLarge));

    sysmlv2::configure(&generous_limits()).unwrap();
    assert!(sysmlv2::check("package P;").unwrap().ok());

    // the diagnostics limit: the rest is only counted
    sysmlv2::configure(&Limits::default().max_diagnostics(1)).unwrap();
    let many = sysmlv2::check("package P { part a : X1; part b : X2; part c : X3; }").unwrap();
    assert_eq!(many.diagnostics.len(), 1);
    assert!(many.more_diagnostics > 0, "{many:?}");
}
