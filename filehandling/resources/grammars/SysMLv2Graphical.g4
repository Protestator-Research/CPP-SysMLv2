/**
 * Grammar of the diagram description format `.sysmlg`, which makes the graphical notation of SysML v2 parsable.
 * @author Moritz Herzog
 *
 * Purpose and relation to the standard:
 * The parser rules mirror the "graphical BNF" of clause 8.2.3 of the SysML v2 standard (SysML-graphical-bnf.kgbnf).
 * The standard only defines what a diagram looks like; it defines no file format for diagrams. `.sysmlg` is therefore a
 * project-specific carrier format and NOT part of the standard. Containment is written by nesting in `{ }`, connectedness
 * by edges that name the identifiers of nodes. The text inside nodes and compartments is the SysML v2 textual notation,
 * parsed by the rules imported from SysMLv2.g4 and KerML.g4.
 *
 * Scope (stage 1, General View): clauses 8.2.3.2 to 8.2.3.8, 8.2.3.10 and 8.2.3.11 (without the interconnection view).
 *
 * Naming rules:
 *  - Rule names are the production names of the kgbnf, with `-` replaced by `_`.
 *  - A production whose name is already a rule of the textual grammar (with another meaning), or a reserved word of ANTLR,
 *    gets the suffix `_graphical`. The keyword in the file stays unchanged.
 *  - Keywords are spelled exactly like the kgbnf production of the SVG symbol, without any extra character. Hyphenated
 *    keywords are single tokens. Keywords that the textual grammar already has a token for reuse that token.
 *  - Imported rules are overridden only so that the new single-word keywords stay usable as names: `sysml_name` and the
 *    imported rules that read a name as the NAME token instead of `sysml_name` (see the end of the parser rules). The
 *    latter use `name_or_graphical_keyword`, so that they accept nothing more than the new keywords.
 *  - A hyphenated keyword that runs on into letters, digits or `_` (`part-definition`, `annotation-linkCount`,
 *    `general-viewer`) is one erroneous token (GMALFORMED_KEYWORD) and therefore a syntax error. So an expression written
 *    without spaces must not START WITH a hyphenated keyword; `annotation - linkCount` is the subtraction.
 *  - Deliberate deviations from the kgbnf are listed, with their reasons, in SysMLv2Graphical.deviations.json and are
 *    checked by filehandling/tools/check_graphical_grammar.py.
 *
 * The generated graphical parser contains a copy of all imported rules: it has to be regenerated whenever
 * SysMLv2.g4 or KerML.g4 change.
 **/

grammar SysMLv2Graphical;

@header {
    #include <sysmlv2/sysmlv2file_global.h>
}

import SysMLv2;

// ---------------------------------------------------------------------------------------------------------------------
// Carrier format (not part of the kgbnf)
// ---------------------------------------------------------------------------------------------------------------------

diagram_file: diagram+ EOF;

diagram: GKEYWORD_DIAGRAM element_id? GKEYWORD_GENERAL_VIEW
         SYMBOL_CURLY_BRACKET_OPEN general_view SYMBOL_CURLY_BRACKET_CLOSE;

// Identifier of a node or an edge; edges refer to nodes by it.
element_id: sysml_name;

// Position and size of a node: layout (x, y, width, height). Stage 1 only reads it.
layout_info: GKEYWORD_LAYOUT SYMBOL_ROUND_BRACKET_OPEN
             layout_value SYMBOL_COMMA layout_value SYMBOL_COMMA layout_value SYMBOL_COMMA layout_value
             SYMBOL_ROUND_BRACKET_CLOSE;
layout_value: SYMBOL_MINUS? (literal_integer | literal_real);

// The two ends of an edge `(a -> b)`. THE ORDER IS SIGNIFICANT: `b` is the end at which the head of the symbol (arrowhead,
// triangle, diamond, circle) is drawn, `a` is the plain end. Required kind of element at each end (from the `&…` labels of
// the symbols of the standard; checked by the structural validation of the diagram graph, not by this grammar):
//
//   subclassification                        a: definition node (specific)      b: definition node (general)
//   definition                               a: usage node                      b: definition node
//   subsetting, reference-subsetting,
//   redefinition                             a: usage node                      b: usage node (subsetted etc.)
//   composite-/noncomposite-feature-membership  a: usage node (owned feature)   b: definition or usage node (owner)
//   owned-membership, unowned-membership     a: element node (member)           b: namespace node
//   import, top-level-import,
//   recursive-import                         a: namespace node (importing)      b: namespace node (imported)
//   binary-dependency                        a: element node (client)           b: element node (supplier)
//   n-ary-dependency-client-link (no head)   a: element node (client)           b: n-ary-association-dot
//   n-ary-dependency-supplier-link           a: n-ary-association-dot           b: element node (supplier)
//   annotation-link (no head)                a: annotation node                 b: any node or edge (not itself)
edge_ends: SYMBOL_ROUND_BRACKET_OPEN edge_end SYMBOL_ARROW edge_end SYMBOL_ROUND_BRACKET_CLOSE;
edge_end: element_id;

// ---------------------------------------------------------------------------------------------------------------------
// Clause 8.2.3.2 Elements and Relationships Graphical Notation
// ---------------------------------------------------------------------------------------------------------------------

element_graphical: dependencies_and_annotations_element | general_element;

// (the alternatives added by 8.2.3.5 to 8.2.3.11 are merged here; general_compartment is reached through package_compartment)
compartment: package_compartment
           | features_compartment
           | variants_compartment
           | variant_elementusages_compartment
           | attributes_compartment
           | enums_compartment
           | items_compartment
           | parts_compartment
           | directed_features_compartment
           ;

general_compartment: GKEYWORD_GENERAL_COMPARTMENT SYMBOL_CURLY_BRACKET_OPEN general_view SYMBOL_CURLY_BRACKET_CLOSE;

// (nodes, relationships, dependencies and annotations may be written in any order: a diagram has no order)
general_view: (general_element | dependencies_and_annotations_element)* ellipsis_at_lower_left_corner?;

ellipsis_at_lower_left_corner: GELLIPSIS;

general_element: general_node | general_relationship;

// (not used by other rules: it is the kind of node an edge end has to denote, `&element-node`)
element_node: usage_node | definition_node | annotation_node | namespace_node;

// Identification | QualifiedName; a simple name is read as Identification, so the second alternative needs a `::`.
rel_name: identification | sysml_name (SYMBOL_NAMESPACE_SUBSET sysml_name)+;

// ---------------------------------------------------------------------------------------------------------------------
// Clause 8.2.3.3 Dependencies Graphical Notation
// ---------------------------------------------------------------------------------------------------------------------

// (8.2.3.3 and 8.2.3.4 merged)
dependencies_and_annotations_element: dependencies_element | annotation_node | annotation_link;

dependencies_element: binary_dependency | n_ary_dependency;

binary_dependency: GKEYWORD_BINARY_DEPENDENCY element_id? edge_ends
                   (SYMBOL_CURLY_BRACKET_OPEN rel_name? SYMBOL_CURLY_BRACKET_CLOSE)?;

// An n-ary dependency is written as its parts: the dot is a node, the client and supplier links are edges.
n_ary_dependency: n_ary_association_dot | n_ary_dependency_client_or_supplier_link;

n_ary_dependency_client_or_supplier_link: n_ary_dependency_client_link | n_ary_dependency_supplier_link;

// (the identifier is required: no link can be connected to a dot without one, and with an optional one
// `n-ary-association-dot definition definition (a -> b)` would be ambiguous)
n_ary_association_dot: GKEYWORD_N_ARY_ASSOCIATION_DOT element_id layout_info?
                       (SYMBOL_CURLY_BRACKET_OPEN rel_name? SYMBOL_CURLY_BRACKET_CLOSE)?;

n_ary_dependency_client_link: GKEYWORD_N_ARY_DEPENDENCY_CLIENT_LINK element_id? edge_ends;

n_ary_dependency_supplier_link: GKEYWORD_N_ARY_DEPENDENCY_SUPPLIER_LINK element_id? edge_ends;

// ---------------------------------------------------------------------------------------------------------------------
// Clause 8.2.3.4 Annotations Graphical Notation
// ---------------------------------------------------------------------------------------------------------------------

annotation_node: comment_node | documentation_node | textual_representation_node;

// (LINE_TEXT)* is written as one comment block, as in the textual notation
text_block: REGULAR_COMMENT;

comment_node: comment_without_keyword | comment_with_keyword;

comment_without_keyword: GKEYWORD_COMMENT_WITHOUT_KEYWORD element_id? layout_info?
                         SYMBOL_CURLY_BRACKET_OPEN text_block SYMBOL_CURLY_BRACKET_CLOSE;

// (the standard's Identification may be empty, the rule `identification` of the textual grammar may not)
comment_with_keyword: GKEYWORD_COMMENT_WITH_KEYWORD element_id? layout_info?
                      SYMBOL_CURLY_BRACKET_OPEN
                      GUILLEMET_OPEN KEYWORD_COMMENT GUILLEMET_CLOSE identification?
                      (KEYWORD_LOCALE STRING_VALUE)? text_block
                      SYMBOL_CURLY_BRACKET_CLOSE;

documentation_node: GKEYWORD_DOCUMENTATION_NODE element_id? layout_info?
                    SYMBOL_CURLY_BRACKET_OPEN
                    GUILLEMET_OPEN KEYWORD_DOC GUILLEMET_CLOSE identification?
                    (KEYWORD_LOCALE STRING_VALUE)? text_block
                    SYMBOL_CURLY_BRACKET_CLOSE;

documentation_compartment: GKEYWORD_DOCUMENTATION_COMPARTMENT
                           SYMBOL_CURLY_BRACKET_OPEN identification? text_block SYMBOL_CURLY_BRACKET_CLOSE;

textual_representation_node: GKEYWORD_TEXTUAL_REPRESENTATION_NODE element_id? layout_info?
                             SYMBOL_CURLY_BRACKET_OPEN
                             GUILLEMET_OPEN KEYWORD_REP GUILLEMET_CLOSE identification?
                             language_string text_block
                             SYMBOL_CURLY_BRACKET_CLOSE;

language_string: KEYWORD_LANGUAGE STRING_VALUE;

annotation_link: GKEYWORD_ANNOTATION_LINK element_id? edge_ends
                 (SYMBOL_CURLY_BRACKET_OPEN rel_name? SYMBOL_CURLY_BRACKET_CLOSE)?;

// (not used by other rules: it is the kind of element an annotation link may end at)
annotated_element: element_graphical;

// ---------------------------------------------------------------------------------------------------------------------
// Clause 8.2.3.5 Namespaces and Packages Graphical Notation
// ---------------------------------------------------------------------------------------------------------------------

// (8.2.3.6 adds type_node and, again, usage_node and definition_node; all of them are namespace nodes already)
general_node: namespace_node;

// (8.2.3.5 and 8.2.3.6 merged)
namespace_node: package_node | type_node;

package_node: package_with_name_inside
            | package_with_name_in_tab
            | imported_package_with_name_inside
            | imported_package_with_name_in_tab
            ;

package_with_name_inside: GKEYWORD_PACKAGE_WITH_NAME_INSIDE element_id? layout_info?
                          SYMBOL_CURLY_BRACKET_OPEN identification? SYMBOL_CURLY_BRACKET_CLOSE;

// Contents in this order: name, general view, package compartments.
package_with_name_in_tab: GKEYWORD_PACKAGE_WITH_NAME_IN_TAB element_id? layout_info?
                          SYMBOL_CURLY_BRACKET_OPEN
                          identification?
                          (GKEYWORD_GENERAL_VIEW SYMBOL_CURLY_BRACKET_OPEN general_view SYMBOL_CURLY_BRACKET_CLOSE)?
                          package_compartment*
                          SYMBOL_CURLY_BRACKET_CLOSE;

imported_package_with_name_inside: GKEYWORD_IMPORTED_PACKAGE_WITH_NAME_INSIDE element_id? layout_info?
                                   SYMBOL_CURLY_BRACKET_OPEN identification? SYMBOL_CURLY_BRACKET_CLOSE;

imported_package_with_name_in_tab: GKEYWORD_IMPORTED_PACKAGE_WITH_NAME_IN_TAB element_id? layout_info?
                                   SYMBOL_CURLY_BRACKET_OPEN
                                   identification?
                                   (GKEYWORD_GENERAL_VIEW SYMBOL_CURLY_BRACKET_OPEN general_view SYMBOL_CURLY_BRACKET_CLOSE)?
                                   package_compartment*
                                   SYMBOL_CURLY_BRACKET_CLOSE;

package_compartment: general_compartment
                   | documentation_compartment
                   | packages_compartment
                   | members_compartment
                   | relationships_compartment
                   ;

packages_compartment: GKEYWORD_PACKAGES_COMPARTMENT
                      SYMBOL_CURLY_BRACKET_OPEN packages_compartment_contents SYMBOL_CURLY_BRACKET_CLOSE;

packages_compartment_contents: (packages_compartment_element SYMBOL_STATEMENT_DELIMITER)* GELLIPSIS?;

packages_compartment_element: el_prefix? identification;

members_compartment: GKEYWORD_MEMBERS_COMPARTMENT
                     SYMBOL_CURLY_BRACKET_OPEN members_compartment_contents SYMBOL_CURLY_BRACKET_CLOSE;

// (no additional `;`: a definition or usage element of the textual notation ends with its own `;` or body)
members_compartment_contents: members_compartment_element* GELLIPSIS?;

// The order of the alternatives is significant: an input such as `:>> h = 4;` is both. As in `package_member` of the
// textual grammar the usage wins; the other way round it would be read as a KerML redefinition relationship.
members_compartment_element: el_prefix? (usage_element | definition_element);

relationships_compartment: GKEYWORD_RELATIONSHIPS_COMPARTMENT
                           SYMBOL_CURLY_BRACKET_OPEN relationships_compartment_contents SYMBOL_CURLY_BRACKET_CLOSE;

relationships_compartment_contents: (relationships_compartment_element SYMBOL_STATEMENT_DELIMITER)* GELLIPSIS?;

relationships_compartment_element: el_prefix? relationship_name qualified_name;

relationship_name: GKEYWORD_DEFINES
                 | KEYWORD_DEFINED KEYWORD_BY
                 | KEYWORD_SPECIALIZES
                 | GKEYWORD_SPECIALIZED KEYWORD_BY
                 | KEYWORD_CONNECT KEYWORD_TO
                 | KEYWORD_SUBSETS
                 | GKEYWORD_SUBSETTED KEYWORD_BY
                 | GKEYWORD_PERFORMS
                 | GKEYWORD_PERFORMED KEYWORD_BY
                 | GKEYWORD_ALLOCATED KEYWORD_TO?
                 | KEYWORD_SATISFY
                 | GKEYWORD_SATISFIED KEYWORD_BY
                 ;

// (8.2.3.5 and 8.2.3.6 merged)
general_relationship: import_graphical
                    | top_level_import
                    | recursive_import
                    | owned_membership
                    | unowned_membership
                    | type_relationship
                    ;

import_graphical: KEYWORD_IMPORT element_id? edge_ends
                  SYMBOL_CURLY_BRACKET_OPEN
                  GUILLEMET_OPEN visibility_indicator? KEYWORD_IMPORT GUILLEMET_CLOSE
                  SYMBOL_CURLY_BRACKET_CLOSE;

top_level_import: GKEYWORD_TOP_LEVEL_IMPORT element_id? edge_ends
                  SYMBOL_CURLY_BRACKET_OPEN
                  GUILLEMET_OPEN visibility_indicator? KEYWORD_IMPORT GUILLEMET_CLOSE SYMBOL_STAR
                  SYMBOL_CURLY_BRACKET_CLOSE;

recursive_import: GKEYWORD_RECURSIVE_IMPORT element_id? edge_ends
                  SYMBOL_CURLY_BRACKET_OPEN
                  GUILLEMET_OPEN visibility_indicator? KEYWORD_IMPORT GUILLEMET_CLOSE SYMBOL_DOUBLE_STAR
                  SYMBOL_CURLY_BRACKET_CLOSE;

owned_membership: GKEYWORD_OWNED_MEMBERSHIP element_id? edge_ends;

unowned_membership: GKEYWORD_UNOWNED_MEMBERSHIP element_id? edge_ends;

// ---------------------------------------------------------------------------------------------------------------------
// Clause 8.2.3.6 Definition and Usage Graphical Notation
// ---------------------------------------------------------------------------------------------------------------------

type_node: definition_node | usage_node;

// DefinitionDeclaration. It may be empty in the standard; `definition_declaration` needs a name, so the specialization
// without a name is listed on its own.
definition_name_with_alias: (definition_declaration | subsclassification_part)?
                            (GUILLEMET_OPEN KEYWORD_ALIAS GUILLEMET_CLOSE
                             qualified_name (SYMBOL_COMMA qualified_name)*)?;

// UsageDeclaration
usage_name_with_alias: SYMBOL_UPPER? usage_declaration?
                       (GUILLEMET_OPEN KEYWORD_ALIAS GUILLEMET_CLOSE
                        qualified_name (SYMBOL_COMMA qualified_name)*)?;

compartment_stack: compartment*;

features_compartment: GKEYWORD_FEATURES_COMPARTMENT
                      SYMBOL_CURLY_BRACKET_OPEN features_compartment_contents SYMBOL_CURLY_BRACKET_CLOSE;

features_compartment_contents: (features_compartment_element SYMBOL_STATEMENT_DELIMITER)* GELLIPSIS?;

// UsagePrefix
features_compartment_element: el_prefix? usage_prefix usage_cp;

variants_compartment: GKEYWORD_VARIANTS_COMPARTMENT
                      SYMBOL_CURLY_BRACKET_OPEN variants_compartment_contents SYMBOL_CURLY_BRACKET_CLOSE;

variants_compartment_contents: members_compartment_contents;

variant_elementusages_compartment: GKEYWORD_VARIANT_ELEMENTUSAGES_COMPARTMENT
                                   SYMBOL_CURLY_BRACKET_OPEN variants_compartment_contents SYMBOL_CURLY_BRACKET_CLOSE;

type_relationship: subclassification_graphical
                 | subsetting_graphical
                 | reference_subsetting
                 | definition_graphical
                 | redefinition_graphical
                 | composite_feature_membership
                 | noncomposite_feature_membership
                 ;

subclassification_graphical: GKEYWORD_SUBCLASSIFICATION element_id? edge_ends;

definition_graphical: GKEYWORD_DEFINITION element_id? edge_ends;

subsetting_graphical: GKEYWORD_SUBSETTING element_id? edge_ends;

reference_subsetting: GKEYWORD_REFERENCE_SUBSETTING element_id? edge_ends;

redefinition_graphical: KEYWORD_REDEFINITION element_id? edge_ends;

composite_feature_membership: GKEYWORD_COMPOSITE_FEATURE_MEMBERSHIP element_id? edge_ends;

noncomposite_feature_membership: GKEYWORD_NONCOMPOSITE_FEATURE_MEMBERSHIP element_id? edge_ends;

el_prefix: SYMBOL_UPPER | SYMBOL_SLASH;

// UsageDeclaration ValuePart? (the declaration may be empty, but an entry that is empty altogether is not accepted)
usage_cp: usage_declaration value_part? | value_part;

extended_def: GKEYWORD_EXTENDED_DEF element_id? layout_info?
              SYMBOL_CURLY_BRACKET_OPEN extended_def_name_compartment compartment_stack SYMBOL_CURLY_BRACKET_CLOSE;

// BasicDefinitionPrefix, DefinitionExtensionKeyword
extended_def_name_compartment: GUILLEMET_OPEN basic_definition_prefix? definition_extension_keyword+ KEYWORD_DEF
                               GUILLEMET_CLOSE definition_name_with_alias;

// (8.2.3.6 to 8.2.3.11 merged)
definition_node: extended_def | attribute_def | enumeration_def | item_def | part_def;

extended_usage_graphical: GKEYWORD_EXTENDED_USAGE element_id? layout_info?
                          SYMBOL_CURLY_BRACKET_OPEN extended_usage_name_compartment compartment_stack
                          SYMBOL_CURLY_BRACKET_CLOSE;

// BasicUsagePrefix (may be empty by itself), UsageExtensionKeyword (the textual rule is spelled usage_extention_keyword)
extended_usage_name_compartment: GUILLEMET_OPEN basic_usage_prefix usage_extention_keyword+ GUILLEMET_CLOSE
                                 usage_name_with_alias;

// (8.2.3.6 to 8.2.3.11 merged; item_ref and part_ref are added, see the deviations file)
usage_node: extended_usage_graphical | attribute | enumeration | item | item_ref | part | part_ref;

// ---------------------------------------------------------------------------------------------------------------------
// Clause 8.2.3.7 Attributes Graphical Notation
// ---------------------------------------------------------------------------------------------------------------------

attribute_def: GKEYWORD_ATTRIBUTE_DEF element_id? layout_info?
               SYMBOL_CURLY_BRACKET_OPEN attribute_def_name_compartment compartment_stack SYMBOL_CURLY_BRACKET_CLOSE;

// DefinitionPrefix
attribute_def_name_compartment: GUILLEMET_OPEN definition_prefix KEYWORD_ATTRIBUTE KEYWORD_DEF GUILLEMET_CLOSE
                                definition_name_with_alias;

attribute: KEYWORD_ATTRIBUTE element_id? layout_info?
           SYMBOL_CURLY_BRACKET_OPEN attribute_name_compartment compartment_stack SYMBOL_CURLY_BRACKET_CLOSE;

// UsagePrefix
attribute_name_compartment: GUILLEMET_OPEN usage_prefix KEYWORD_ATTRIBUTE GUILLEMET_CLOSE usage_name_with_alias;

attributes_compartment: GKEYWORD_ATTRIBUTES_COMPARTMENT
                        SYMBOL_CURLY_BRACKET_OPEN attributes_compartment_contents SYMBOL_CURLY_BRACKET_CLOSE;

attributes_compartment_contents: (attributes_compartment_element SYMBOL_STATEMENT_DELIMITER)* GELLIPSIS?;

attributes_compartment_element: el_prefix? usage_prefix usage_cp;

// ---------------------------------------------------------------------------------------------------------------------
// Clause 8.2.3.8 Enumerations Graphical Notation
// ---------------------------------------------------------------------------------------------------------------------

enumeration_def: GKEYWORD_ENUMERATION_DEF element_id? layout_info?
                 SYMBOL_CURLY_BRACKET_OPEN enumeration_def_name_compartment compartment_stack SYMBOL_CURLY_BRACKET_CLOSE;

enumeration_def_name_compartment: GUILLEMET_OPEN definition_prefix KEYWORD_ENUM KEYWORD_DEF GUILLEMET_CLOSE
                                  definition_name_with_alias;

enumeration: GKEYWORD_ENUMERATION element_id? layout_info?
             SYMBOL_CURLY_BRACKET_OPEN enumeration_name_compartment compartment_stack SYMBOL_CURLY_BRACKET_CLOSE;

enumeration_name_compartment: GUILLEMET_OPEN usage_prefix KEYWORD_ENUM GUILLEMET_CLOSE usage_name_with_alias;

enums_compartment: GKEYWORD_ENUMS_COMPARTMENT
                   SYMBOL_CURLY_BRACKET_OPEN enums_compartment_contents SYMBOL_CURLY_BRACKET_CLOSE;

enums_compartment_contents: (enums_compartment_element SYMBOL_STATEMENT_DELIMITER)* GELLIPSIS?;

enums_compartment_element: el_prefix? usage_prefix usage_cp;

// ---------------------------------------------------------------------------------------------------------------------
// Clause 8.2.3.10 Items Graphical Notation
// ---------------------------------------------------------------------------------------------------------------------

item_def: GKEYWORD_ITEM_DEF element_id? layout_info?
          SYMBOL_CURLY_BRACKET_OPEN item_def_name_compartment compartment_stack SYMBOL_CURLY_BRACKET_CLOSE;

item_def_name_compartment: GUILLEMET_OPEN definition_prefix KEYWORD_ITEM KEYWORD_DEF GUILLEMET_CLOSE
                           definition_name_with_alias;

item: KEYWORD_ITEM element_id? layout_info?
      SYMBOL_CURLY_BRACKET_OPEN item_name_compartment compartment_stack SYMBOL_CURLY_BRACKET_CLOSE;

// OccurrenceUsagePrefix
item_name_compartment: GUILLEMET_OPEN occurrence_usage_prefix KEYWORD_ITEM GUILLEMET_CLOSE usage_name_with_alias;

item_ref: GKEYWORD_ITEM_REF element_id? layout_info?
          SYMBOL_CURLY_BRACKET_OPEN item_name_compartment compartment_stack SYMBOL_CURLY_BRACKET_CLOSE;

items_compartment: GKEYWORD_ITEMS_COMPARTMENT
                   SYMBOL_CURLY_BRACKET_OPEN items_compartment_contents SYMBOL_CURLY_BRACKET_CLOSE;

items_compartment_contents: (items_compartment_element SYMBOL_STATEMENT_DELIMITER)* GELLIPSIS?;

items_compartment_element: el_prefix? occurrence_usage_prefix usage_cp;

// ---------------------------------------------------------------------------------------------------------------------
// Clause 8.2.3.11 Parts Graphical Notation (ports and the interconnection view are not part of stage 1)
// ---------------------------------------------------------------------------------------------------------------------

part_def: GKEYWORD_PART_DEF element_id? layout_info?
          SYMBOL_CURLY_BRACKET_OPEN part_def_name_compartment compartment_stack SYMBOL_CURLY_BRACKET_CLOSE;

part_def_name_compartment: GUILLEMET_OPEN definition_prefix KEYWORD_PART KEYWORD_DEF GUILLEMET_CLOSE
                           definition_name_with_alias;

part: KEYWORD_PART element_id? layout_info?
      SYMBOL_CURLY_BRACKET_OPEN part_name_compartment compartment_stack SYMBOL_CURLY_BRACKET_CLOSE;

part_name_compartment: GUILLEMET_OPEN occurrence_usage_prefix KEYWORD_PART GUILLEMET_CLOSE usage_name_with_alias;

part_ref: GKEYWORD_PART_REF element_id? layout_info?
          SYMBOL_CURLY_BRACKET_OPEN part_name_compartment compartment_stack SYMBOL_CURLY_BRACKET_CLOSE;

parts_compartment: GKEYWORD_PARTS_COMPARTMENT
                   SYMBOL_CURLY_BRACKET_OPEN parts_compartment_contents SYMBOL_CURLY_BRACKET_CLOSE;

parts_compartment_contents: (parts_compartment_element SYMBOL_STATEMENT_DELIMITER)* GELLIPSIS?;

parts_compartment_element: el_prefix? occurrence_usage_prefix usage_cp;

directed_features_compartment: GKEYWORD_DIRECTED_FEATURES_COMPARTMENT
                               SYMBOL_CURLY_BRACKET_OPEN directed_features_compartment_contents
                               SYMBOL_CURLY_BRACKET_CLOSE;

// (no additional `;`: a definition body item ends with its own `;` or body)
directed_features_compartment_contents: directed_features_compartment_element* GELLIPSIS?;

// FeatureDirection DefinitionBodyItem
directed_features_compartment_element: el_prefix? feature_direction definition_body_item;

// ---------------------------------------------------------------------------------------------------------------------
// Overrides of imported rules. All of them are listed in SysMLv2Graphical.deviations.json and checked by the script.
// ---------------------------------------------------------------------------------------------------------------------

// A combined grammar has no lexer modes, so every new single-word keyword is a keyword in the SysML text of a diagram too.
// Intended override of `sysml_name` of SysMLv2.g4: it repeats all alternatives of the original and adds the new
// single-word keywords, which stay usable as names that way. Hyphenated keywords can never be names and are not added.
sysml_name: NAME | KEYWORD_VAR | KEYWORD_CONST | KEYWORD_ASSOC | KEYWORD_BEHAVIOR | KEYWORD_BOOL | KEYWORD_CHAINS |
            KEYWORD_CLASS | KEYWORD_CLASSIFIER | KEYWORD_COMPOSITE | KEYWORD_CONJUGATE | KEYWORD_CONJUGATES |
            KEYWORD_CONJUGATION | KEYWORD_CONNECTOR | KEYWORD_DATATYPE | KEYWORD_DIFFERENCES | KEYWORD_DISJOINING |
            KEYWORD_DISJOINT | KEYWORD_EXPR | KEYWORD_FEATURE | KEYWORD_FEATURED | KEYWORD_FEATURING |
            KEYWORD_FUNCTION | KEYWORD_INTERACTION | KEYWORD_INTERSECTS | KEYWORD_INV | KEYWORD_INVERSE |
            KEYWORD_INVERTING | KEYWORD_MEMBER | KEYWORD_METACLASS | KEYWORD_MULTIPLICITY | KEYWORD_NAMESPACE |
            KEYWORD_PORTION | KEYWORD_PREDICATE | KEYWORD_REDEFINITION | KEYWORD_SPECIALIZATION | KEYWORD_STEP |
            KEYWORD_STRUCT | KEYWORD_SUBCLASSIFIER | KEYWORD_SUBSET | KEYWORD_SUBTYPE | KEYWORD_TYPE |
            KEYWORD_TYPED | KEYWORD_TYPING | KEYWORD_UNIONS |
            GKEYWORD_DIAGRAM | GKEYWORD_LAYOUT | GKEYWORD_DEFINITION | GKEYWORD_SUBCLASSIFICATION |
            GKEYWORD_SUBSETTING | GKEYWORD_ENUMERATION | GKEYWORD_DEFINES | GKEYWORD_SPECIALIZED |
            GKEYWORD_SUBSETTED | GKEYWORD_PERFORMS | GKEYWORD_PERFORMED | GKEYWORD_ALLOCATED | GKEYWORD_SATISFIED;

// The following rules of the textual grammars read a name as NAME, which would exclude the new keywords. Each override
// is the original rule with NAME replaced by name_or_graphical_keyword, and nothing else. (sysml_name would not do: it
// also contains KerML keywords such as `type`, which these rules of the textual grammar do not accept as a name.)

// NAME or one of the new single-word keywords of this grammar.
name_or_graphical_keyword: NAME |
            GKEYWORD_DIAGRAM | GKEYWORD_LAYOUT | GKEYWORD_DEFINITION | GKEYWORD_SUBCLASSIFICATION |
            GKEYWORD_SUBSETTING | GKEYWORD_ENUMERATION | GKEYWORD_DEFINES | GKEYWORD_SPECIALIZED |
            GKEYWORD_SUBSETTED | GKEYWORD_PERFORMS | GKEYWORD_PERFORMED | GKEYWORD_ALLOCATED | GKEYWORD_SATISFIED;

// Intended override of KerML.g4.
connector_end: owned_cross_multiplicity_member? (name_or_graphical_keyword references_operator)? owned_reference_subsetting;

// Intended override of SysMLv2.g4.
interface_end: owned_cross_multiplicity_member? (declared_name=name_or_graphical_keyword references_operator)? owned_reference_subsetting;

// Intended override of KerML.g4.
feature_identification: SYMBOL_SMALLER name_or_graphical_keyword SYMBOL_GREATER (name_or_graphical_keyword)? | name_or_graphical_keyword;

// Intended override of KerML.g4.
metaclass: type_prefix? KEYWORD_METACLASS (identification | classifier_declaration) name_or_graphical_keyword? (specializes_operator name_or_graphical_keyword)? type_body;

// ---------------------------------------------------------------------------------------------------------------------
// Lexer. The rules of this grammar precede the imported ones, so these keywords take precedence over NAME.
// ---------------------------------------------------------------------------------------------------------------------

// Single-word keywords (usable as names, see sysml_name)
GKEYWORD_DIAGRAM: 'diagram';
GKEYWORD_LAYOUT: 'layout';
GKEYWORD_DEFINITION: 'definition';
GKEYWORD_SUBCLASSIFICATION: 'subclassification';
GKEYWORD_SUBSETTING: 'subsetting';
GKEYWORD_ENUMERATION: 'enumeration';
// words of `relationship-name`
GKEYWORD_DEFINES: 'defines';
GKEYWORD_SPECIALIZED: 'specialized';
GKEYWORD_SUBSETTED: 'subsetted';
GKEYWORD_PERFORMS: 'performs';
GKEYWORD_PERFORMED: 'performed';
GKEYWORD_ALLOCATED: 'allocated';
GKEYWORD_SATISFIED: 'satisfied';

// Hyphenated keywords
GKEYWORD_GENERAL_VIEW: 'general-view';
GKEYWORD_GENERAL_COMPARTMENT: 'general-compartment';
GKEYWORD_BINARY_DEPENDENCY: 'binary-dependency';
GKEYWORD_N_ARY_ASSOCIATION_DOT: 'n-ary-association-dot';
GKEYWORD_N_ARY_DEPENDENCY_CLIENT_LINK: 'n-ary-dependency-client-link';
GKEYWORD_N_ARY_DEPENDENCY_SUPPLIER_LINK: 'n-ary-dependency-supplier-link';
GKEYWORD_COMMENT_WITHOUT_KEYWORD: 'comment-without-keyword';
GKEYWORD_COMMENT_WITH_KEYWORD: 'comment-with-keyword';
GKEYWORD_DOCUMENTATION_NODE: 'documentation-node';
GKEYWORD_DOCUMENTATION_COMPARTMENT: 'documentation-compartment';
GKEYWORD_TEXTUAL_REPRESENTATION_NODE: 'textual-representation-node';
GKEYWORD_ANNOTATION_LINK: 'annotation-link';
GKEYWORD_PACKAGE_WITH_NAME_INSIDE: 'package-with-name-inside';
GKEYWORD_PACKAGE_WITH_NAME_IN_TAB: 'package-with-name-in-tab';
GKEYWORD_IMPORTED_PACKAGE_WITH_NAME_INSIDE: 'imported-package-with-name-inside';
GKEYWORD_IMPORTED_PACKAGE_WITH_NAME_IN_TAB: 'imported-package-with-name-in-tab';
GKEYWORD_PACKAGES_COMPARTMENT: 'packages-compartment';
GKEYWORD_MEMBERS_COMPARTMENT: 'members-compartment';
GKEYWORD_RELATIONSHIPS_COMPARTMENT: 'relationships-compartment';
GKEYWORD_TOP_LEVEL_IMPORT: 'top-level-import';
GKEYWORD_RECURSIVE_IMPORT: 'recursive-import';
GKEYWORD_OWNED_MEMBERSHIP: 'owned-membership';
GKEYWORD_UNOWNED_MEMBERSHIP: 'unowned-membership';
GKEYWORD_FEATURES_COMPARTMENT: 'features-compartment';
GKEYWORD_VARIANTS_COMPARTMENT: 'variants-compartment';
GKEYWORD_VARIANT_ELEMENTUSAGES_COMPARTMENT: 'variant-elementusages-compartment';
GKEYWORD_REFERENCE_SUBSETTING: 'reference-subsetting';
GKEYWORD_COMPOSITE_FEATURE_MEMBERSHIP: 'composite-feature-membership';
GKEYWORD_NONCOMPOSITE_FEATURE_MEMBERSHIP: 'noncomposite-feature-membership';
GKEYWORD_EXTENDED_DEF: 'extended-def';
GKEYWORD_EXTENDED_USAGE: 'extended-usage';
GKEYWORD_ATTRIBUTE_DEF: 'attribute-def';
GKEYWORD_ATTRIBUTES_COMPARTMENT: 'attributes-compartment';
GKEYWORD_ENUMERATION_DEF: 'enumeration-def';
GKEYWORD_ENUMS_COMPARTMENT: 'enums-compartment';
GKEYWORD_ITEM_DEF: 'item-def';
GKEYWORD_ITEM_REF: 'item-ref';
GKEYWORD_ITEMS_COMPARTMENT: 'items-compartment';
GKEYWORD_PART_DEF: 'part-def';
GKEYWORD_PART_REF: 'part-ref';
GKEYWORD_PARTS_COMPARTMENT: 'parts-compartment';
GKEYWORD_DIRECTED_FEATURES_COMPARTMENT: 'directed-features-compartment';

// Guard: a hyphenated keyword that runs on into a longer word would otherwise be split into the keyword and a NAME
// (`part-definition` = `part-def` + `inition`). This token is longer, so it wins, and no parser rule accepts it.
// It has to list every hyphenated keyword. Its position among the lexer rules does not matter, because a match of it is
// always longer than the keyword.
GMALFORMED_KEYWORD:
    ( 'general-view'
    | 'general-compartment'
    | 'binary-dependency'
    | 'n-ary-association-dot'
    | 'n-ary-dependency-client-link'
    | 'n-ary-dependency-supplier-link'
    | 'comment-without-keyword'
    | 'comment-with-keyword'
    | 'documentation-node'
    | 'documentation-compartment'
    | 'textual-representation-node'
    | 'annotation-link'
    | 'package-with-name-inside'
    | 'package-with-name-in-tab'
    | 'imported-package-with-name-inside'
    | 'imported-package-with-name-in-tab'
    | 'packages-compartment'
    | 'members-compartment'
    | 'relationships-compartment'
    | 'top-level-import'
    | 'recursive-import'
    | 'owned-membership'
    | 'unowned-membership'
    | 'features-compartment'
    | 'variants-compartment'
    | 'variant-elementusages-compartment'
    | 'reference-subsetting'
    | 'composite-feature-membership'
    | 'noncomposite-feature-membership'
    | 'extended-def'
    | 'extended-usage'
    | 'attribute-def'
    | 'attributes-compartment'
    | 'enumeration-def'
    | 'enums-compartment'
    | 'item-def'
    | 'item-ref'
    | 'items-compartment'
    | 'part-def'
    | 'part-ref'
    | 'parts-compartment'
    | 'directed-features-compartment'
    ) [a-zA-Z0-9_]+;

// Symbols of the graphical notation
GUILLEMET_OPEN: '\u00AB';
GUILLEMET_CLOSE: '\u00BB';
GELLIPSIS: '\u2026' | '...';
