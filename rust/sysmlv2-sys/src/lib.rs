//! Raw FFI bindings to the C interface of the native `sysmlv2check` library
//! (SysML v2 / KerML parser and checker).
//!
//! This crate only declares the five `extern "C"` functions; use a safe wrapper for real work.
//!
//! # Linking
//!
//! The crate does not build the native library. Its build script links the shared library
//! `sysmlv2check_native` (`libsysmlv2check_native.so`, `libsysmlv2check_native.dylib`, or
//! `sysmlv2check_native.dll` with the import library `sysmlv2check_native.lib`) from the
//! directory named by the environment variable `SYSMLV2_LIB_DIR`. The directory is exported to
//! dependent crates as `DEP_SYSMLV2CHECK_NATIVE_LIB_DIR`. At run time the library must be found
//! by the loader (rpath, `LD_LIBRARY_PATH`, or next to the executable on Windows).
//!
//! # Threading
//!
//! The library has ONE process-wide context and guards it with a mutex, so the functions may be
//! called from any thread, but checks, preloads and configuration changes do not run in parallel
//! and configuration affects the whole process. A call that hangs keeps the mutex: every later
//! [`sysml_pruefe`], [`sysml_vorwaermen`] and [`sysml_konfigurieren`] of the process then blocks.
//!
//! All strings are zero-terminated UTF-8 JSON; the JSON keys are German (see the C header
//! `sysml_pruefe.h`).

use core::ffi::{c_char, c_int, c_uint};

extern "C" {
    /// Checks one request with the process-wide checking context.
    ///
    /// `anfrage_json` is the request as a zero-terminated UTF-8 JSON string and must be a valid
    /// non-null pointer for the duration of the call.
    ///
    /// Returns the response as a zero-terminated UTF-8 JSON string, or null only if there is no
    /// memory left for it. The caller owns the returned pointer and must release it exactly once
    /// with [`sysml_freigeben`]; it must not be freed any other way.
    ///
    /// The call can take seconds (much longer for hostile input) and cannot be cancelled: a
    /// thread inside this function cannot be aborted. A host that needs a timeout must run the
    /// check in a separate process that it can terminate.
    pub fn sysml_pruefe(anfrage_json: *const c_char) -> *const c_char;

    /// Loads standard library packages in advance and warms the parser (optional).
    ///
    /// `pakete_json` is a zero-terminated JSON array of package names, e.g. `["ISQ","SI"]`.
    ///
    /// Returns the number of library files loaded, or -1 if the argument is not a JSON array of
    /// strings or loading failed.
    pub fn sysml_vorwaermen(pakete_json: *const c_char) -> c_int;

    /// Sets the input limits of the process-wide context.
    ///
    /// `konfig_json` is a zero-terminated JSON object with the optional members `maxBytes`,
    /// `maxTiefe`, `maxTokens`, `maxKette`, `maxOperatoren`, `maxMs`, `maxLadeMs`, `maxDiagnosen`
    /// and `maxModellElemente`, e.g. `{"maxBytes":50000}`. The setting applies to the whole
    /// process. Members that are absent keep their current value (they are not reset to the
    /// default); members that are not unsigned integers are ignored.
    ///
    /// Returns 1 on success, or 0 if the argument is not a JSON object.
    pub fn sysml_konfigurieren(konfig_json: *const c_char) -> c_int;

    /// Size of the WebAssembly linear memory in bytes; always 0 on native targets.
    pub fn sysml_speicher() -> c_uint;

    /// Frees a response returned by [`sysml_pruefe`].
    ///
    /// Accepts null (no-op). Passing any other pointer, or the same pointer twice, is undefined
    /// behavior.
    pub fn sysml_freigeben(antwort: *const c_char);
}
