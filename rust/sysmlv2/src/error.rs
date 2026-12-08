//! The error type of the crate.

use std::fmt;

/// Why a call failed.
///
/// A request that the checker *rejects* (text too large, timeout, ...) is **not** an error of this
/// type: it is reported as `Ok(CheckResult)` with [`CheckResult::error`](crate::CheckResult::error) set.
#[derive(Debug, Clone, PartialEq, Eq)]
#[non_exhaustive]
pub enum Error {
    /// An argument cannot be passed to the native library (interior NUL byte, limit out of range).
    InvalidInput(String),
    /// The native library returned no response (out of memory).
    NoResponse,
    /// The response of the native library is not UTF-8, not JSON, or not a JSON object.
    InvalidResponse(String),
    /// The response announces a protocol version this crate does not speak (it speaks 1).
    UnsupportedProtocol(String),
    /// The native library rejected a `configure` or `preload` call.
    Rejected(String),
}

impl fmt::Display for Error {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            Error::InvalidInput(m) => write!(f, "invalid input: {m}"),
            Error::NoResponse => f.write_str("the native library returned no response (out of memory)"),
            Error::InvalidResponse(m) => write!(f, "invalid response of the native library: {m}"),
            Error::UnsupportedProtocol(m) => write!(f, "unsupported protocol: {m}"),
            Error::Rejected(m) => write!(f, "rejected by the native library: {m}"),
        }
    }
}

impl std::error::Error for Error {}
