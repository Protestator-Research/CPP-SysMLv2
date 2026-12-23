//! Safe wrappers around the five functions of the native library. The only module with `unsafe`.

use std::ffi::{CStr, CString};
use std::os::raw::c_char;
use std::ptr::NonNull;

use sysmlv2_sys as sys;

use crate::error::Error;

fn to_c_string(what: &str, text: &str) -> Result<CString, Error> {
    CString::new(text).map_err(|_| Error::InvalidInput(format!("{what} contains a NUL byte")))
}

/// A response of `sysml_pruefe`; released with `sysml_freigeben` when dropped.
struct Response(NonNull<c_char>);

impl Response {
    fn into_string(self) -> Result<String, Error> {
        // SAFETY: the pointer is a valid zero-terminated string owned by this guard until it is dropped.
        let c_str = unsafe { CStr::from_ptr(self.0.as_ptr()) };
        c_str
            .to_str()
            .map(str::to_owned)
            .map_err(|e| Error::InvalidResponse(format!("response is not valid UTF-8: {e}")))
    }
}

impl Drop for Response {
    fn drop(&mut self) {
        // SAFETY: the pointer came from `sysml_pruefe` and is released exactly once, here.
        unsafe { sys::sysml_freigeben(self.0.as_ptr()) }
    }
}

/// Checks one request (request JSON in, response JSON out).
pub(crate) fn check(request_json: &str) -> Result<String, Error> {
    let request = to_c_string("the request", request_json)?;
    // SAFETY: `request` is a valid zero-terminated string for the duration of the call.
    let pointer = unsafe { sys::sysml_pruefe(request.as_ptr()) };
    let response = NonNull::new(pointer as *mut c_char).map(Response).ok_or(Error::NoResponse)?;
    response.into_string()
}

/// Preloads library packages; returns the number of files loaded, or a negative value if rejected.
pub(crate) fn preload(packages_json: &str) -> Result<i32, Error> {
    let packages = to_c_string("the package list", packages_json)?;
    // SAFETY: valid zero-terminated string for the duration of the call.
    Ok(unsafe { sys::sysml_vorwaermen(packages.as_ptr()) })
}

/// Sets limits; returns 1 on success, 0 if rejected.
pub(crate) fn configure(config_json: &str) -> Result<i32, Error> {
    let config = to_c_string("the configuration", config_json)?;
    // SAFETY: valid zero-terminated string for the duration of the call.
    Ok(unsafe { sys::sysml_konfigurieren(config.as_ptr()) })
}
