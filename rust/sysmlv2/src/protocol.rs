//! Translation between the Rust API and the JSON protocol of the native library.
//!
//! This is the only module that knows the German JSON keys. It does not call native code.

use serde_json::{Map, Value};

use crate::error::Error;
use crate::model::{Element, Model};
use crate::request::CheckRequest;
use crate::types::{Category, CheckResult, Diagnostic, ElementInfo, ErrorKind, Source};
use crate::Limits;

/// Builds the request JSON for `sysml_pruefe`.
pub(crate) fn build_request(request: &CheckRequest<'_>) -> String {
    let mut map = Map::new();
    map.insert("quelltext".into(), Value::String(request.text.to_owned()));
    if let Some(given) = request.given_text {
        map.insert("vorgabe".into(), Value::String(given.to_owned()));
    }
    if let Some(required) = &request.required_elements {
        let items = required
            .iter()
            .map(|r| {
                let mut item = Map::new();
                item.insert("metaklasse".into(), Value::String(r.metaclass.clone()));
                item.insert("name".into(), Value::String(r.name.clone()));
                Value::Object(item)
            })
            .collect();
        map.insert("pflichtelemente".into(), Value::Array(items));
    }
    if request.model {
        map.insert("modell".into(), Value::Bool(true));
    }
    if let Some(id) = &request.request_id {
        if !id.is_null() {
            map.insert("id".into(), id.clone());
        }
    }
    Value::Object(map).to_string()
}

/// The configuration object for `sysml_konfigurieren`; unset limits are left out.
pub(crate) fn build_config(limits: &Limits) -> Result<Map<String, Value>, Error> {
    // (JSON key, Rust field name, value); same mapping as CONFIG_KEYS of the Python package.
    let entries: [(&str, &str, Option<u64>); 9] = [
        ("maxBytes", "max_bytes", limits.max_bytes),
        ("maxTiefe", "max_depth", limits.max_depth),
        ("maxTokens", "max_tokens", limits.max_tokens),
        ("maxKette", "max_chain_length", limits.max_chain_length),
        ("maxOperatoren", "max_operators", limits.max_operators),
        ("maxMs", "max_parse_ms", limits.max_parse_ms),
        ("maxLadeMs", "max_load_ms", limits.max_load_ms),
        ("maxDiagnosen", "max_diagnostics", limits.max_diagnostics),
        ("maxModellElemente", "max_model_elements", limits.max_model_elements),
    ];
    let mut config = Map::new();
    for (key, field, value) in entries {
        if let Some(value) = value {
            if value >= 1u64 << 63 {
                return Err(Error::InvalidInput(format!("{field} must be in [0, 2**63), got {value}")));
            }
            config.insert(key.into(), Value::from(value));
        }
    }
    Ok(config)
}

fn category(raw: Option<&Value>) -> Category {
    match raw.and_then(Value::as_str) {
        Some("GRAMMATIK") => Category::Grammar,
        Some("LOGIK") => Category::Logic,
        Some("WARNUNG") => Category::Warning,
        _ => Category::Unknown,
    }
}

fn source(raw: Option<&Value>) -> Source {
    match raw.and_then(Value::as_str) {
        Some("SYNTAX") => Source::Syntax,
        Some("UNRESOLVED") => Source::Unresolved,
        Some("STRUKTUR") => Source::Structure,
        Some("PFLICHT") => Source::Required,
        Some("VORGABE") => Source::GivenText,
        _ => Source::Unknown,
    }
}

fn error_kind(code: &str) -> ErrorKind {
    match code {
        "zuGross" => ErrorKind::TooLarge,
        "zuTief" => ErrorKind::TooDeep,
        "zuLang" => ErrorKind::TooLong,
        "zeitueberschreitung" => ErrorKind::Timeout,
        other if other.to_lowercase().starts_with("internal error") => ErrorKind::Internal,
        _ => ErrorKind::InvalidRequest,
    }
}

/// An integer member; booleans, floats and strings count as missing.
fn opt_int(value: Option<&Value>) -> Option<i64> {
    value.and_then(Value::as_i64)
}

fn count(value: Option<&Value>) -> u64 {
    value.and_then(Value::as_u64).unwrap_or(0)
}

fn opt_str(value: Option<&Value>) -> Option<String> {
    value.and_then(Value::as_str).map(str::to_owned)
}

/// Like Python's `str(raw.get(key, ""))`: strings as they are, a missing member as "", others as JSON.
fn text_member(value: Option<&Value>) -> String {
    match value {
        None => String::new(),
        Some(Value::String(s)) => s.clone(),
        Some(other) => other.to_string(),
    }
}

fn objects(value: Option<&Value>) -> impl Iterator<Item = &Map<String, Value>> {
    value.and_then(Value::as_array).into_iter().flatten().filter_map(Value::as_object)
}

fn parse_diagnostic(raw: &Map<String, Value>) -> Diagnostic {
    Diagnostic {
        category: category(raw.get("kategorie")),
        source: source(raw.get("quelle")),
        message: text_member(raw.get("meldung")),
        line: opt_int(raw.get("zeile")),
        column: opt_int(raw.get("spalte")),
        name: opt_str(raw.get("name")),
        element: opt_str(raw.get("element")),
        property_name: opt_str(raw.get("eigenschaft")),
        raw: Value::Object(raw.clone()),
    }
}

/// Builds a [`CheckResult`] from a decoded response. Unknown members and values are tolerated.
pub(crate) fn parse_result(mut raw: Value) -> CheckResult {
    // The model can be large: its elements are moved out of the response, not copied (`raw` then has no "modell").
    let model = match raw.as_object_mut() {
        Some(object) if object.get("modell").is_some_and(Value::is_array) => match object.remove("modell") {
            Some(Value::Array(items)) => Some(Model::new(
                items
                    .into_iter()
                    .filter_map(|item| match item {
                        Value::Object(element) => Some(element),
                        _ => None,
                    })
                    .collect::<Vec<Element>>(),
            )),
            _ => None,
        },
        _ => None,
    };
    let empty = Map::new();
    let object = raw.as_object().unwrap_or(&empty);

    let mut error = None;
    let mut error_message = None;
    if let Some(code) = object.get("fehler").and_then(Value::as_str).filter(|c| !c.is_empty()) {
        error = Some(error_kind(code));
        error_message =
            Some(opt_str(object.get("meldung")).filter(|m| !m.is_empty()).unwrap_or_else(|| code.to_owned()));
    }
    CheckResult {
        diagnostics: objects(object.get("diagnosen")).map(parse_diagnostic).collect(),
        given_text_errors: objects(object.get("vorgabeFehler")).map(parse_diagnostic).collect(),
        elements: objects(object.get("elemente"))
            .map(|e| ElementInfo {
                metaclass: text_member(e.get("metaklasse")),
                qualified_name: text_member(e.get("qualifiedName")),
            })
            .collect(),
        model,
        more_diagnostics: count(object.get("weitereDiagnosen")),
        more_given_text_errors: count(object.get("weitereVorgabeFehler")),
        model_errors: count(object.get("modellFehler")),
        model_incomplete: object.get("modellUnvollstaendig") == Some(&Value::Bool(true)),
        error,
        error_message,
        request_id: object.get("id").filter(|v| !v.is_null()).cloned(),
        raw,
    }
}

/// Decodes the response string of the native library and checks the protocol version.
pub(crate) fn decode_response(text: &str) -> Result<CheckResult, Error> {
    let decoded: Value = serde_json::from_str(text).map_err(|e| Error::InvalidResponse(e.to_string()))?;
    let object = decoded
        .as_object()
        .ok_or_else(|| Error::InvalidResponse("response of the native library is not a JSON object".into()))?;
    let version = match object.get("version") {
        None => "1".to_owned(),
        Some(Value::String(s)) => s.clone(),
        Some(other) => other.to_string(),
    };
    if version.split('.').next() != Some("1") {
        return Err(Error::UnsupportedProtocol(format!(
            "version {version:?} of the native library (this crate speaks 1)"
        )));
    }
    Ok(parse_result(decoded))
}
