//! Tests that do not call the native library: mapping of the JSON protocol and the model helper.

use serde_json::{json, Value};
use sysmlv2::{
    Category, CheckRequest, CheckResult, Element, ErrorKind, Error, Limits, Model, RequiredElement, Source,
};

fn decode(value: Value) -> CheckResult {
    CheckResult::from_json(&value.to_string()).expect("decodable")
}

fn element(value: Value) -> Element {
    match value {
        Value::Object(map) => map,
        _ => panic!("not an object"),
    }
}

#[test]
fn category_and_source_mapping() {
    let result = decode(json!({
        "diagnosen": [
            {"kategorie": "GRAMMATIK", "quelle": "SYNTAX", "zeile": 3, "spalte": 14, "meldung": "m"},
            {"kategorie": "LOGIK", "quelle": "UNRESOLVED", "name": "X", "meldung": "u"},
            {"kategorie": "LOGIK", "quelle": "STRUKTUR", "element": "Part", "eigenschaft": "p", "meldung": "s"},
            {"kategorie": "LOGIK", "quelle": "PFLICHT", "meldung": "r"},
            {"kategorie": "WARNUNG", "quelle": "SYNTAX", "meldung": "w"},
        ],
        "vorgabeFehler": [{"kategorie": "GRAMMATIK", "quelle": "VORGABE", "meldung": "g"}],
        "elemente": [{"metaklasse": "PartDefinition", "qualifiedName": "P::A"}],
        "weitereDiagnosen": 4,
        "weitereVorgabeFehler": 1,
        "id": {"a": 1},
    }));
    let d = &result.diagnostics;
    let categories: Vec<_> = d.iter().map(|x| x.category).collect();
    assert_eq!(
        categories,
        [Category::Grammar, Category::Logic, Category::Logic, Category::Logic, Category::Warning]
    );
    let sources: Vec<_> = d.iter().map(|x| x.source).collect();
    assert_eq!(
        sources,
        [Source::Syntax, Source::Unresolved, Source::Structure, Source::Required, Source::Syntax]
    );
    assert_eq!((d[0].line, d[0].column), (Some(3), Some(14)));
    assert_eq!(d[1].name.as_deref(), Some("X"));
    assert_eq!(d[2].element.as_deref(), Some("Part"));
    assert_eq!(d[2].property_name.as_deref(), Some("p"));
    assert_eq!(result.given_text_errors[0].source, Source::GivenText);
    assert_eq!(result.elements[0].qualified_name, "P::A");
    assert_eq!(result.elements[0].metaclass, "PartDefinition");
    assert_eq!((result.more_diagnostics, result.more_given_text_errors), (4, 1));
    assert_eq!(result.request_id, Some(json!({"a": 1})));
    assert!(!result.ok());
    assert_eq!(result.errors().count(), 4);
    assert_eq!(result.warnings().count(), 1);
    assert!(result.model.is_none() && result.error.is_none());
    assert_eq!(d[0].raw["meldung"], "m");
}

#[test]
fn error_mapping() {
    let cases = [
        ("zuGross", ErrorKind::TooLarge),
        ("zuTief", ErrorKind::TooDeep),
        ("zuLang", ErrorKind::TooLong),
        ("zeitueberschreitung", ErrorKind::Timeout),
        ("quelltext fehlt", ErrorKind::InvalidRequest),
        ("internal error: boom", ErrorKind::Internal),
        ("Internal Error: boom", ErrorKind::Internal),
    ];
    for (fehler, kind) in cases {
        let result = decode(json!({"fehler": fehler, "meldung": "text", "diagnosen": []}));
        assert_eq!(result.error, Some(kind), "{fehler}");
        assert_eq!(result.error_message.as_deref(), Some("text"));
        assert!(!result.ok());
    }
}

#[test]
fn error_message_falls_back_to_code() {
    assert_eq!(decode(json!({"fehler": "boom"})).error_message.as_deref(), Some("boom"));
    assert_eq!(decode(json!({"fehler": "boom", "meldung": ""})).error_message.as_deref(), Some("boom"));
}

#[test]
fn ok_and_warnings_only() {
    let result = decode(json!({"diagnosen": [{"kategorie": "WARNUNG", "quelle": "SYNTAX", "meldung": "w"}]}));
    assert!(result.ok());
    assert_eq!(result.warnings().count(), 1);
}

#[test]
fn unknown_values_do_not_crash() {
    let result = decode(json!({"diagnosen": [{"kategorie": "NEU", "quelle": "ANDERS", "meldung": "x", "zeile": "1"}]}));
    let d = &result.diagnostics[0];
    assert_eq!((d.category, d.source), (Category::Unknown, Source::Unknown));
    assert_eq!(d.line, None);
    assert_eq!(d.raw["kategorie"], "NEU");
    assert!(result.ok()); // Unknown is neither Grammar nor Logic
}

#[test]
fn tolerant_decoding() {
    let result = decode(json!({
        "diagnosen": [1, "x", null, {"kategorie": "LOGIK", "quelle": "SYNTAX", "meldung": "m", "zeile": true, "name": 5}],
        "elemente": {"not": "a list"},
        "vorgabeFehler": "no",
        "weitereDiagnosen": "4",
        "modellFehler": true,
        "modellUnvollstaendig": 1,
        "modell": [1, {"@id": "a"}, "x"],
        "fehler": 7,
    }));
    assert_eq!(result.diagnostics.len(), 1);
    assert_eq!(result.diagnostics[0].line, None);
    assert_eq!(result.diagnostics[0].name, None);
    assert!(result.elements.is_empty() && result.given_text_errors.is_empty());
    assert_eq!((result.more_diagnostics, result.model_errors), (0, 0));
    assert!(!result.model_incomplete);
    assert_eq!(result.model.as_ref().map(Model::len), Some(1));
    assert!(result.error.is_none());
    // empty object is a valid response
    let empty = decode(json!({}));
    assert!(empty.ok() && empty.diagnostics.is_empty() && empty.request_id.is_none());
}

#[test]
fn model_in_result() {
    let result = decode(json!({
        "modell": [{"@id": "a", "@type": "Namespace"}], "modellFehler": 2, "modellUnvollstaendig": true
    }));
    assert!(result.model.is_some());
    assert_eq!(result.model_errors, 2);
    assert!(result.model_incomplete);
}

#[test]
fn diagnostic_display() {
    let result = decode(json!({"diagnosen": [
        {"kategorie": "GRAMMATIK", "quelle": "SYNTAX", "zeile": 3, "spalte": 14, "meldung": "oops"},
        {"kategorie": "LOGIK", "quelle": "PFLICHT", "meldung": "missing"},
    ]}));
    assert_eq!(result.diagnostics[0].to_string(), "3:14: GRAMMAR/SYNTAX: oops");
    assert_eq!(result.diagnostics[1].to_string(), "LOGIC/REQUIRED: missing");
}

#[test]
fn build_request() {
    let request = CheckRequest::new("package P;")
        .given_text("package Q;")
        .required_element("PartDefinition", "A")
        .required_elements([("Package", "P")])
        .required_elements(vec![RequiredElement::new("Package", "R")])
        .model(true)
        .request_id(json!(7));
    let parsed: Value = serde_json::from_str(&request.to_json()).unwrap();
    assert_eq!(
        parsed,
        json!({
            "quelltext": "package P;",
            "vorgabe": "package Q;",
            "pflichtelemente": [
                {"metaklasse": "PartDefinition", "name": "A"},
                {"metaklasse": "Package", "name": "P"},
                {"metaklasse": "Package", "name": "R"},
            ],
            "modell": true,
            "id": 7,
        })
    );
    let minimal: Value = serde_json::from_str(&CheckRequest::new("x").to_json()).unwrap();
    assert_eq!(minimal, json!({"quelltext": "x"}));
    let unicode: Value = serde_json::from_str(&CheckRequest::new("part def 'Käfer';").to_json()).unwrap();
    assert_eq!(unicode["quelltext"], "part def 'Käfer';");
    // null id and model(false) are left out; an empty requirement list is sent as an empty list
    let odd: Value =
        serde_json::from_str(&CheckRequest::new("x").request_id(Value::Null).model(false).required_elements::<[(&str, &str); 0]>([]).to_json())
            .unwrap();
    assert_eq!(odd, json!({"quelltext": "x", "pflichtelemente": []}));
}

#[test]
fn response_version_checked() {
    assert!(CheckResult::from_json(r#"{"version": "1.2", "diagnosen": []}"#).unwrap().ok());
    assert!(CheckResult::from_json(r#"{"version": 1, "diagnosen": []}"#).unwrap().ok());
    assert!(CheckResult::from_json(r#"{"diagnosen": []}"#).unwrap().ok());
    assert!(matches!(
        CheckResult::from_json(r#"{"version": "2", "diagnosen": []}"#),
        Err(Error::UnsupportedProtocol(_))
    ));
    assert!(matches!(CheckResult::from_json(r#"{"version": "10"}"#), Err(Error::UnsupportedProtocol(_))));
}

#[test]
fn invalid_responses() {
    assert!(matches!(CheckResult::from_json("not json"), Err(Error::InvalidResponse(_))));
    assert!(matches!(CheckResult::from_json("[1]"), Err(Error::InvalidResponse(_))));
    assert!(matches!(CheckResult::from_json(""), Err(Error::InvalidResponse(_))));
}

#[test]
fn limits_are_validated() {
    // Validation happens before any native call, so this works without a configured library state.
    let too_big = Limits::default().max_bytes(1u64 << 63);
    assert!(matches!(sysmlv2::configure(&too_big), Err(Error::InvalidInput(_))));
    // An empty configuration is a no-op that does not reach the native library.
    assert_eq!(sysmlv2::configure(&Limits::default()), Ok(()));
}

#[test]
fn limits_setters() {
    let limits = Limits::default()
        .max_bytes(1)
        .max_depth(2)
        .max_tokens(3)
        .max_chain_length(4)
        .max_operators(5)
        .max_parse_ms(6)
        .max_load_ms(7)
        .max_diagnostics(8)
        .max_model_elements(9);
    assert_eq!(limits.max_bytes, Some(1));
    assert_eq!(limits.max_model_elements, Some(9));
    assert_eq!(Limits::default().max_bytes, None);
}

#[test]
fn model_single_object_reference() {
    let model = Model::new([
        element(json!({"@id": "a", "ownedRelationship": {"@id": "m"}})),
        element(json!({"@id": "m", "ownedRelatedElement": {"@id": "a"}})),
    ]);
    let root = model.root().unwrap();
    assert_eq!(model.owned_relationships(root), vec![&model.elements()[1]]);
    assert_eq!(model.owned_elements(root), vec![root]);
}

#[test]
fn model_helpers() {
    let elements = vec![
        element(json!({"@id": "ns", "@type": "Namespace", "ownedRelationship": [{"@id": "m"}]})),
        element(json!({"@id": "m", "@type": "OwningMembership", "ownedRelatedElement": [{"@id": "a"}, {"@id": "lib"}]})),
        element(json!({"@id": "a", "@type": "PartDefinition", "declaredName": "A", "qualifiedName": "P::A", "ownedRelationship": []})),
    ];
    let model = Model::new(elements.clone());
    assert_eq!(model.len(), 3);
    assert!(!model.is_empty());
    assert_eq!(model.root(), Some(&elements[0]));
    assert_eq!(model.by_id("a"), Some(&elements[2]));
    assert_eq!(model.by_id("zz"), None);
    assert_eq!(model.resolve_one(&json!({"@id": "a"})), Some(&elements[2]));
    assert_eq!(model.resolve_one(&json!({"@id": "lib"})), None);
    assert_eq!(model.resolve_one(&Value::Null), None);
    assert_eq!(model.resolve_many(&json!([{"@id": "a"}, {"@id": "lib"}])), vec![&elements[2]]);
    assert_eq!(model.resolve_many(&json!({"@id": "a"})), vec![&elements[2]]);
    assert!(model.resolve_many(&Value::Null).is_empty());
    assert_eq!(model.of_type("PartDefinition"), vec![&elements[2]]);
    assert!(model.of_type("Part").is_empty());
    assert_eq!(model.find("P::A"), Some(&elements[2]));
    assert_eq!(model.owned_relationships(&elements[0]), vec![&elements[1]]);
    assert_eq!(model.owned_elements(&elements[0]), vec![&elements[2]]);
    assert_eq!(model.iter().count(), 3);
    assert_eq!((&model).into_iter().count(), 3);
    assert!(Model::new([]).root().is_none() && Model::new([]).is_empty());
}

#[test]
fn model_first_wins_and_dedup() {
    let model = Model::new([
        element(json!({"@id": "r", "ownedRelationship": [{"@id": "m1"}, {"@id": "m2"}]})),
        element(json!({"@id": "m1", "ownedRelatedElement": [{"@id": "x"}]})),
        element(json!({"@id": "m2", "ownedRelatedElement": [{"@id": "x"}, {"@id": "x"}]})),
        element(json!({"@id": "x", "qualifiedName": "Q", "n": 1})),
        element(json!({"@id": "x", "qualifiedName": "Q", "n": 2})),
    ]);
    assert_eq!(model.by_id("x").unwrap()["n"], 1);
    assert_eq!(model.find("Q").unwrap()["n"], 1);
    let owned = model.owned_elements(model.root().unwrap());
    assert_eq!(owned.len(), 1);
    assert_eq!(owned[0]["n"], 1);
}

#[test]
fn public_types_are_send_and_sync() {
    fn assert_send_sync<T: Send + Sync>() {}
    assert_send_sync::<CheckResult>();
    assert_send_sync::<Model>();
    assert_send_sync::<Error>();
    assert_send_sync::<Limits>();
    assert_send_sync::<CheckRequest<'static>>();
}

#[test]
fn error_is_std_error() {
    let e: Box<dyn std::error::Error + Send + Sync> = Box::new(Error::NoResponse);
    assert!(e.to_string().contains("no response"));
}

#[test]
fn limits_key_mapping() {
    // The native library silently ignores unknown keys, so a typo in a key would go unnoticed without this test.
    let all = Limits::default()
        .max_bytes(1)
        .max_depth(2)
        .max_tokens(3)
        .max_chain_length(4)
        .max_operators(5)
        .max_parse_ms(6)
        .max_load_ms(7)
        .max_diagnostics(8)
        .max_model_elements(9);
    let config: Value = serde_json::from_str(&all.to_json().unwrap()).unwrap();
    assert_eq!(
        config,
        json!({"maxBytes": 1, "maxTiefe": 2, "maxTokens": 3, "maxKette": 4, "maxOperatoren": 5, "maxMs": 6,
               "maxLadeMs": 7, "maxDiagnosen": 8, "maxModellElemente": 9})
    );
    assert_eq!(Limits::default().to_json().unwrap(), "{}");
    assert_eq!(Limits::default().max_bytes((1u64 << 63) - 1).to_json().unwrap(), r#"{"maxBytes":9223372036854775807}"#);
    assert!(matches!(Limits::default().max_parse_ms(1u64 << 63).to_json(), Err(Error::InvalidInput(_))));
}

#[test]
fn model_is_moved_out_of_raw() {
    let result = decode(json!({"version": "1", "diagnosen": [], "modell": [{"@id": "a", "@type": "Package"}, 7]}));
    assert_eq!(result.model.as_ref().map(Model::len), Some(1));
    assert!(result.raw.get("modell").is_none());
    assert_eq!(result.raw["version"], "1");
    // a member of the wrong type is no model and stays where it is
    let odd = decode(json!({"version": "1", "modell": true}));
    assert!(odd.model.is_none());
    assert_eq!(odd.raw["modell"], true);
}
