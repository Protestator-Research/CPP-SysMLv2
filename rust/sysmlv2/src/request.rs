//! The request builder.

use serde_json::Value;

use crate::error::Error;
use crate::types::{CheckResult, RequiredElement};

/// A check request with all options; build it with [`CheckRequest::new`] and run it with [`run`](CheckRequest::run).
///
/// ```no_run
/// let result = sysmlv2::CheckRequest::new("package P { part def A; }")
///     .required_element("PartDefinition", "A")
///     .model(true)
///     .run()?;
/// assert!(result.ok());
/// # Ok::<(), sysmlv2::Error>(())
/// ```
#[derive(Debug, Clone)]
pub struct CheckRequest<'a> {
    pub(crate) text: &'a str,
    pub(crate) given_text: Option<&'a str>,
    pub(crate) required_elements: Option<Vec<RequiredElement>>,
    pub(crate) model: bool,
    pub(crate) request_id: Option<Value>,
}

impl<'a> CheckRequest<'a> {
    /// A request that checks `text`.
    pub fn new(text: &'a str) -> Self {
        CheckRequest { text, given_text: None, required_elements: None, model: false, request_id: None }
    }

    /// A reference text (`vorgabe`) whose declarations the checked text may use; its own errors are
    /// reported separately in [`CheckResult::given_text_errors`].
    pub fn given_text(mut self, given_text: &'a str) -> Self {
        self.given_text = Some(given_text);
        self
    }

    /// Requires the text to declare an element of this metaclass and name.
    pub fn required_element(mut self, metaclass: impl Into<String>, name: impl Into<String>) -> Self {
        self.required_elements.get_or_insert_with(Vec::new).push(RequiredElement::new(metaclass, name));
        self
    }

    /// Requires several elements; `(metaclass, name)` tuples work.
    pub fn required_elements<I>(mut self, elements: I) -> Self
    where
        I: IntoIterator,
        I::Item: Into<RequiredElement>,
    {
        self.required_elements.get_or_insert_with(Vec::new).extend(elements.into_iter().map(Into::into));
        self
    }

    /// Whether the response contains the parsed model ([`CheckResult::model`]).
    pub fn model(mut self, model: bool) -> Self {
        self.model = model;
        self
    }

    /// An arbitrary JSON value the library echoes in [`CheckResult::request_id`] (`null` is left out).
    ///
    /// Keep it shallow: a response whose JSON nests deeper than 128 levels cannot be decoded
    /// ([`Error::InvalidResponse`](crate::Error::InvalidResponse)).
    pub fn request_id(mut self, id: Value) -> Self {
        self.request_id = Some(id);
        self
    }

    /// The request JSON that is sent to the native library.
    pub fn to_json(&self) -> String {
        crate::protocol::build_request(self)
    }

    /// Runs the check with the process-wide native context.
    ///
    /// The call blocks until the check is done and cannot be interrupted.
    pub fn run(&self) -> Result<CheckResult, Error> {
        let response = crate::native::check(&self.to_json())?;
        CheckResult::from_json(&response)
    }
}
