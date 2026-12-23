//! Safe Rust API for checking and parsing SysML v2 / KerML text with the native `sysmlv2check`
//! library. It is a port of the Python package `sysmlv2`.
//!
//! The native library must be provided when building (environment variable `SYSMLV2_LIB_DIR`,
//! see the README).
//!
//! ```no_run
//! let result = sysmlv2::check("package P { part def A; part a : A; }")?;
//! if result.ok() {
//!     println!("ok, {} named elements", result.elements.len());
//! } else {
//!     for diagnostic in result.errors() {
//!         println!("{diagnostic}");
//!     }
//! }
//! # Ok::<(), sysmlv2::Error>(())
//! ```
//!
//! # Process-wide context
//!
//! The native library has exactly one context per process and serializes calls itself. Therefore
//! the API consists of free functions: [`configure`] changes the limits for the whole process, and
//! concurrent calls from several threads run one after the other.
//!
//! # Slow first request, no timeout
//!
//! The first request that needs a standard library package parses it and takes seconds; use
//! [`preload`] at start-up. A running check cannot be interrupted, and hostile input can take a
//! long time: set the limits with [`configure`] when you process untrusted text.
//!
//! # Rejected requests
//!
//! A request the checker rejects as a whole (too large, timeout, ...) is `Ok(CheckResult)` with
//! [`CheckResult::error`] set, not an `Err`.
#![warn(missing_docs)]
#![deny(unsafe_code)]

mod error;
mod limits;
mod model;
#[allow(unsafe_code)]
mod native;
mod protocol;
mod request;
mod types;

pub use error::Error;
pub use limits::Limits;
pub use model::{Element, Model};
pub use request::CheckRequest;
pub use types::{Category, CheckResult, Diagnostic, ElementInfo, ErrorKind, RequiredElement, Source};

/// Checks `text`.
///
/// Equivalent to `CheckRequest::new(text).run()`.
pub fn check(text: &str) -> Result<CheckResult, Error> {
    CheckRequest::new(text).run()
}

/// Checks `text` and returns the parsed model in [`CheckResult::model`].
///
/// Equivalent to `CheckRequest::new(text).model(true).run()`.
pub fn parse(text: &str) -> Result<CheckResult, Error> {
    CheckRequest::new(text).model(true).run()
}

/// Loads standard library packages (`"Parts"`, `"ISQ"`, `"*"` for all) in advance and returns the
/// number of library files loaded.
///
/// `"*"` takes many seconds and a lot of memory.
pub fn preload<I, S>(packages: I) -> Result<usize, Error>
where
    I: IntoIterator<Item = S>,
    S: AsRef<str>,
{
    let list: Vec<String> = packages.into_iter().map(|s| s.as_ref().to_owned()).collect();
    let json = serde_json::to_string(&list).map_err(|e| Error::InvalidInput(e.to_string()))?;
    let count = native::preload(&json)?;
    usize::try_from(count).map_err(|_| Error::Rejected("preload: the argument is not a list of package names".into()))
}

/// Sets the input limits of the process-wide context; unset limits stay unchanged.
///
/// Values of 2^63 and above are rejected with [`Error::InvalidInput`]. The limits apply to all
/// threads of the process.
pub fn configure(limits: &Limits) -> Result<(), Error> {
    let config = protocol::build_config(limits)?;
    if config.is_empty() {
        return Ok(());
    }
    if native::configure(&serde_json::Value::Object(config).to_string())? != 1 {
        return Err(Error::Rejected("the native library rejected the configuration".into()));
    }
    Ok(())
}
