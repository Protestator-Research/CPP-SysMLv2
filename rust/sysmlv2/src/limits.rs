//! Input limits of the native library.

macro_rules! limit_setters {
    ($($(#[$meta:meta])* $name:ident),+ $(,)?) => {
        $(
            $(#[$meta])*
            pub fn $name(mut self, value: u64) -> Self {
                self.$name = Some(value);
                self
            }
        )+
    };
}

/// Input limits for [`configure`](crate::configure). A limit that is `None` stays unchanged.
///
/// Build it from `Limits::default()` with the setters:
///
/// ```
/// let limits = sysmlv2::Limits::default().max_bytes(100_000).max_diagnostics(200);
/// assert_eq!(limits.max_bytes, Some(100_000));
/// ```
#[derive(Debug, Clone, Default, PartialEq, Eq)]
#[non_exhaustive]
pub struct Limits {
    /// Maximum size of a text in bytes.
    pub max_bytes: Option<u64>,
    /// Maximum nesting depth.
    pub max_depth: Option<u64>,
    /// Maximum number of tokens.
    pub max_tokens: Option<u64>,
    /// Maximum length of a feature chain / qualified name.
    pub max_chain_length: Option<u64>,
    /// Maximum number of operators in an expression.
    pub max_operators: Option<u64>,
    /// Maximum parse time in milliseconds.
    pub max_parse_ms: Option<u64>,
    /// Maximum time for loading library packages in milliseconds.
    pub max_load_ms: Option<u64>,
    /// Maximum number of diagnostics reported.
    pub max_diagnostics: Option<u64>,
    /// Maximum number of model elements reported.
    pub max_model_elements: Option<u64>,
}

impl Limits {
    /// The configuration JSON that [`configure`](crate::configure) sends to the native library (limits that are
    /// `None` are left out). Fails with [`Error::InvalidInput`](crate::Error::InvalidInput) for a limit of 2^63 or more.
    pub fn to_json(&self) -> Result<String, crate::Error> {
        crate::protocol::build_config(self).map(|config| serde_json::Value::Object(config).to_string())
    }

    limit_setters! {
        /// Sets [`max_bytes`](Limits::max_bytes).
        max_bytes,
        /// Sets [`max_depth`](Limits::max_depth).
        max_depth,
        /// Sets [`max_tokens`](Limits::max_tokens).
        max_tokens,
        /// Sets [`max_chain_length`](Limits::max_chain_length).
        max_chain_length,
        /// Sets [`max_operators`](Limits::max_operators).
        max_operators,
        /// Sets [`max_parse_ms`](Limits::max_parse_ms).
        max_parse_ms,
        /// Sets [`max_load_ms`](Limits::max_load_ms).
        max_load_ms,
        /// Sets [`max_diagnostics`](Limits::max_diagnostics).
        max_diagnostics,
        /// Sets [`max_model_elements`](Limits::max_model_elements).
        max_model_elements,
    }
}
