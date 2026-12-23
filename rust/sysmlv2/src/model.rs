//! A thin helper around the SysML v2 API JSON elements of a parsed model.

use std::collections::{HashMap, HashSet};

use serde_json::Value;

/// One element of the model: a SysML v2 API JSON object.
pub type Element = serde_json::Map<String, Value>;

/// The model the parser created for a text: SysML v2 API JSON objects, one per element.
///
/// The first element is the root namespace of the text. Elements refer to each other by
/// `{"@id": "..."}` references; [`resolve_one`](Model::resolve_one) and
/// [`resolve_many`](Model::resolve_many) follow them. Elements of the standard library and other
/// targets outside the text are *not* part of the model: references to them cannot be resolved.
/// The `@id` values are random UUIDs, new for every request. Implied relationships (an implicit
/// specialization of a `part def` to `Parts::Part`, ...) are not materialized by the parser and
/// therefore missing.
///
/// For duplicate `@id` or `qualifiedName` values the first element wins.
#[derive(Debug, Clone, PartialEq)]
pub struct Model {
    elements: Vec<Element>,
    by_id: HashMap<String, usize>,
    by_qualified_name: HashMap<String, usize>,
}

impl Model {
    /// Builds a model (and its indexes) from the elements in parser order.
    pub fn new<I: IntoIterator<Item = Element>>(elements: I) -> Model {
        let elements: Vec<Element> = elements.into_iter().collect();
        let mut by_id = HashMap::new();
        let mut by_qualified_name = HashMap::new();
        for (index, element) in elements.iter().enumerate() {
            if let Some(Value::String(id)) = element.get("@id") {
                by_id.entry(id.clone()).or_insert(index);
            }
            if let Some(Value::String(name)) = element.get("qualifiedName") {
                by_qualified_name.entry(name.clone()).or_insert(index);
            }
        }
        Model { elements, by_id, by_qualified_name }
    }

    /// All elements in the order of the parser (the root namespace first).
    pub fn elements(&self) -> &[Element] {
        &self.elements
    }

    /// The root namespace of the text (first element), `None` for an empty model.
    pub fn root(&self) -> Option<&Element> {
        self.elements.first()
    }

    /// The number of elements.
    pub fn len(&self) -> usize {
        self.elements.len()
    }

    /// Whether the model has no elements.
    pub fn is_empty(&self) -> bool {
        self.elements.is_empty()
    }

    /// Iterates over all elements in parser order.
    pub fn iter(&self) -> std::slice::Iter<'_, Element> {
        self.elements.iter()
    }

    /// The element with this `@id`, or `None`.
    pub fn by_id(&self, id: &str) -> Option<&Element> {
        self.by_id.get(id).map(|&i| &self.elements[i])
    }

    /// Follows one reference `{"@id": ...}`. Anything else (null, no string `@id`, an id outside
    /// the model) gives `None`.
    pub fn resolve_one(&self, reference: &Value) -> Option<&Element> {
        match reference {
            Value::Object(map) => match map.get("@id") {
                Some(Value::String(id)) => self.by_id(id),
                _ => None,
            },
            _ => None,
        }
    }

    /// Follows a list of references; references to elements outside the model are dropped.
    ///
    /// A single reference object is treated as a one-element list, `null` and other values as an
    /// empty list. (Python's `resolve` raises for such values; this is the only difference.)
    pub fn resolve_many(&self, references: &Value) -> Vec<&Element> {
        match references {
            Value::Array(items) => items.iter().filter_map(|r| self.resolve_one(r)).collect(),
            Value::Object(_) => self.resolve_one(references).into_iter().collect(),
            _ => Vec::new(),
        }
    }

    /// The elements whose `@type` is exactly `type_name` (no subtype matching), e.g. `"PartDefinition"`.
    pub fn of_type(&self, type_name: &str) -> Vec<&Element> {
        self.elements
            .iter()
            .filter(|e| matches!(e.get("@type"), Some(Value::String(t)) if t == type_name))
            .collect()
    }

    /// The element with this qualified name (without quotes, e.g. `"P::A"`), or `None`.
    pub fn find(&self, qualified_name: &str) -> Option<&Element> {
        self.by_qualified_name.get(qualified_name).map(|&i| &self.elements[i])
    }

    /// The relationships owned by `element` (`ownedRelationship`), e.g. its memberships.
    pub fn owned_relationships(&self, element: &Element) -> Vec<&Element> {
        element.get("ownedRelationship").map_or_else(Vec::new, |refs| self.resolve_many(refs))
    }

    /// The elements owned by `element` through its relationships.
    ///
    /// Follows `ownedRelationship` and then `ownedRelatedElement` of each relationship, so for a
    /// package the members it declares (the relationships themselves are not included, see
    /// [`owned_relationships`](Model::owned_relationships)). Each element appears once. The
    /// `ownedElement` member of the JSON is not used: it mixes relationships and their contents.
    pub fn owned_elements(&self, element: &Element) -> Vec<&Element> {
        let mut seen: HashSet<&str> = HashSet::new();
        let mut result = Vec::new();
        for relationship in self.owned_relationships(element) {
            let Some(related) = relationship.get("ownedRelatedElement") else { continue };
            for child in self.resolve_many(related) {
                // Resolved elements always have a string "@id".
                if let Some(Value::String(id)) = child.get("@id") {
                    if seen.insert(id.as_str()) {
                        result.push(child);
                    }
                }
            }
        }
        result
    }
}

impl<'a> IntoIterator for &'a Model {
    type Item = &'a Element;
    type IntoIter = std::slice::Iter<'a, Element>;

    fn into_iter(self) -> Self::IntoIter {
        self.elements.iter()
    }
}
