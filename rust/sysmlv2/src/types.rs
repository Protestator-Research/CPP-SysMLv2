//! Result types of the checker.

use std::fmt;

use serde_json::Value;

use crate::error::Error;
use crate::model::Model;

macro_rules! forward_compatible_enum {
    ($(#[$meta:meta])* $name:ident { $($(#[$vmeta:meta])* $variant:ident => $text:literal),+ $(,)? }) => {
        $(#[$meta])*
        #[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
        #[non_exhaustive]
        pub enum $name {
            $($(#[$vmeta])* $variant,)+
            /// A value this version of the crate does not know (see the `raw` member of the owner).
            Unknown,
        }

        impl $name {
            /// The upper-case name used by the Python package (`"GRAMMAR"`, ...).
            pub fn as_str(&self) -> &'static str {
                match self {
                    $($name::$variant => $text,)+
                    $name::Unknown => "UNKNOWN",
                }
            }
        }

        impl fmt::Display for $name {
            fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
                f.write_str(self.as_str())
            }
        }
    };
}

forward_compatible_enum! {
    /// Severity class of a diagnostic.
    Category {
        /// Syntax error of the text.
        Grammar => "GRAMMAR",
        /// Unresolved name, missing required element, structure violation, misused keyword.
        Logic => "LOGIC",
        /// Warning of the parser.
        Warning => "WARNING",
    }
}

forward_compatible_enum! {
    /// Which check produced a diagnostic.
    Source {
        /// The grammar.
        Syntax => "SYNTAX",
        /// A name that could not be resolved.
        Unresolved => "UNRESOLVED",
        /// A structure violation.
        Structure => "STRUCTURE",
        /// A required element is missing.
        Required => "REQUIRED",
        /// An error in the given text (`vorgabe`).
        GivenText => "GIVEN_TEXT",
    }
}

forward_compatible_enum! {
    /// Why a request was rejected as a whole ([`CheckResult::error`]).
    ErrorKind {
        /// Text or token count above the limit.
        TooLarge => "TOO_LARGE",
        /// Nesting or operator chain too deep.
        TooDeep => "TOO_DEEP",
        /// Feature chain or qualified name too long.
        TooLong => "TOO_LONG",
        /// Parse or library load deadline passed.
        Timeout => "TIMEOUT",
        /// Any other rejection.
        InvalidRequest => "INVALID_REQUEST",
        /// Internal error of the native library.
        Internal => "INTERNAL",
    }
}

/// One finding. `line` is 1-based, `column` 0-based in Unicode code points; both are `None` if unknown.
///
/// Equality ignores [`raw`](Diagnostic::raw).
#[derive(Debug, Clone)]
#[non_exhaustive]
pub struct Diagnostic {
    /// Severity class.
    pub category: Category,
    /// The check that produced the diagnostic.
    pub source: Source,
    /// Human-readable message.
    pub message: String,
    /// 1-based line, if known.
    pub line: Option<i64>,
    /// 0-based column, if known.
    pub column: Option<i64>,
    /// The name concerned (e.g. the unresolved name), if any.
    pub name: Option<String>,
    /// The element concerned, if any.
    pub element: Option<String>,
    /// The property concerned, if any.
    pub property_name: Option<String>,
    /// The diagnostic as sent by the native library (a JSON object).
    pub raw: Value,
}

impl PartialEq for Diagnostic {
    fn eq(&self, other: &Self) -> bool {
        self.category == other.category
            && self.source == other.source
            && self.message == other.message
            && self.line == other.line
            && self.column == other.column
            && self.name == other.name
            && self.element == other.element
            && self.property_name == other.property_name
    }
}

impl Eq for Diagnostic {}

impl fmt::Display for Diagnostic {
    /// `line:column: CATEGORY/SOURCE: message`; the position is left out if the line is unknown
    /// and an unknown column is shown as `?`.
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        if let Some(line) = self.line {
            match self.column {
                Some(column) => write!(f, "{line}:{column}: ")?,
                None => write!(f, "{line}:?: ")?,
            }
        }
        write!(f, "{}/{}: {}", self.category, self.source, self.message)
    }
}

/// A named element of the text.
#[derive(Debug, Clone, PartialEq, Eq)]
#[non_exhaustive]
pub struct ElementInfo {
    /// The metaclass, e.g. `"PartDefinition"`.
    pub metaclass: String,
    /// The qualified name, e.g. `"P::A"`.
    pub qualified_name: String,
}

/// An element the text must declare.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct RequiredElement {
    /// The metaclass, e.g. `"PartDefinition"`.
    pub metaclass: String,
    /// The name (declared, short or qualified).
    pub name: String,
}

impl RequiredElement {
    /// Creates a required element.
    pub fn new(metaclass: impl Into<String>, name: impl Into<String>) -> Self {
        RequiredElement { metaclass: metaclass.into(), name: name.into() }
    }
}

impl<M: Into<String>, N: Into<String>> From<(M, N)> for RequiredElement {
    fn from((metaclass, name): (M, N)) -> Self {
        RequiredElement::new(metaclass, name)
    }
}

/// The answer to one request.
///
/// A request the checker rejects as a whole is still an `Ok(CheckResult)`: look at
/// [`error`](CheckResult::error) (or [`ok`](CheckResult::ok)).
#[derive(Debug, Clone)]
#[non_exhaustive]
pub struct CheckResult {
    /// All diagnostics about the text.
    pub diagnostics: Vec<Diagnostic>,
    /// Diagnostics about the given text; they do not count against the text.
    pub given_text_errors: Vec<Diagnostic>,
    /// The named elements of the text.
    pub elements: Vec<ElementInfo>,
    /// The parsed model, if requested.
    pub model: Option<Model>,
    /// Number of diagnostics left out because of `maxDiagnosen`.
    pub more_diagnostics: u64,
    /// Number of given-text diagnostics left out.
    pub more_given_text_errors: u64,
    /// Number of errors while building the model.
    pub model_errors: u64,
    /// The model is incomplete (element limit reached).
    pub model_incomplete: bool,
    /// Why the request was rejected as a whole, if it was.
    pub error: Option<ErrorKind>,
    /// Message belonging to [`error`](CheckResult::error).
    pub error_message: Option<String>,
    /// The `id` of the request, echoed by the library.
    pub request_id: Option<Value>,
    /// The decoded response as sent by the native library, without the member `modell`: the elements of the model
    /// are moved into [`model`](CheckResult::model), not kept twice.
    pub raw: Value,
}

impl CheckResult {
    /// Decodes the JSON response of the native library.
    ///
    /// Decoding is tolerant: unknown members and values are ignored, members of the wrong type are
    /// treated as missing. It fails only if the text is not a JSON object or announces an
    /// unsupported protocol version.
    pub fn from_json(response: &str) -> Result<CheckResult, Error> {
        crate::protocol::decode_response(response)
    }

    /// No grammar or logic diagnostic and the request was not rejected.
    pub fn ok(&self) -> bool {
        self.error.is_none() && self.errors().next().is_none()
    }

    /// The diagnostics of category [`Category::Grammar`] or [`Category::Logic`].
    pub fn errors(&self) -> impl Iterator<Item = &Diagnostic> {
        self.diagnostics.iter().filter(|d| matches!(d.category, Category::Grammar | Category::Logic))
    }

    /// The diagnostics of category [`Category::Warning`].
    pub fn warnings(&self) -> impl Iterator<Item = &Diagnostic> {
        self.diagnostics.iter().filter(|d| d.category == Category::Warning)
    }
}
