//! Smoke tests against the native library (requires `SYSMLV2_LIB_DIR` at build time).

use std::ffi::{CStr, CString};
use std::ptr;

use sysmlv2_sys::*;

#[test]
fn check_returns_response() {
    let req = CString::new(r#"{"quelltext":"package P { part def A; }"}"#).unwrap();
    unsafe {
        let resp = sysml_pruefe(req.as_ptr());
        assert!(!resp.is_null());
        let text = CStr::from_ptr(resp).to_str().unwrap().to_owned();
        sysml_freigeben(resp);
        assert!(text.contains("\"version\""), "response: {text}");
        assert!(text.contains("\"diagnosen\""), "response: {text}");
    }
}

#[test]
fn free_null_is_fine() {
    unsafe { sysml_freigeben(ptr::null()) };
}

#[test]
fn preload_rejects_invalid_json() {
    let bad = CString::new("not json").unwrap();
    assert_eq!(unsafe { sysml_vorwaermen(bad.as_ptr()) }, -1);
}

#[test]
fn configure_validates_argument() {
    // 102400 is the default: the limits are process-wide, so the other tests must not see a change.
    let ok = CString::new(r#"{"maxBytes":102400}"#).unwrap();
    let bad = CString::new("[]").unwrap();
    unsafe {
        assert_eq!(sysml_konfigurieren(ok.as_ptr()), 1);
        assert_eq!(sysml_konfigurieren(bad.as_ptr()), 0);
    }
}

#[test]
fn memory_is_zero_natively() {
    assert_eq!(unsafe { sysml_speicher() }, 0);
}
