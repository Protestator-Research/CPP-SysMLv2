//
// Parser independent representation of the diagrams of a `.sysmlg` file.
//
// This header deliberately does not use any type of the parser generator: other front ends may fill the same graph.
//
#pragma once

#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <sysmlv2/sysmlv2file_global.h>

namespace SysMLv2::Files::Graphical {

    /// Position in the source: 1-based line and 0-based column (counted in code points).
    struct SourcePosition {
        size_t line = 0;
        size_t column = 0;
    };

    /// Source text taken verbatim (including spacing, line breaks and comments between its tokens), as UTF-8.
    struct TextPiece {
        std::string text;
        /// Position of the first character of the text.
        SourcePosition position;
    };

    /// One name as written and as it is compared.
    struct Name {
        /// The name as written (quotes included).
        TextPiece written;
        /// normalizeIdentifier() of the written name.
        std::string normalized;
    };

    /// Names that an element declares itself; names that only follow from a redefinition or reference are none.
    struct DeclaredNames {
        std::optional<Name> declaredName;
        /// Written without `<` and `>`.
        std::optional<Name> shortName;
    };

    /// A qualified name: the verbatim text and its segments (a quoted segment may contain `::`).
    struct QualifiedName : TextPiece {
        /// At least one; all but the last one name the namespace.
        std::vector<Name> segments;
    };

    /// Symbols of the nodes, spelled in the file like the productions of the graphical BNF of the standard.
    enum class NodeSymbol {
        PackageWithNameInside,
        PackageWithNameInTab,
        ImportedPackageWithNameInside,
        ImportedPackageWithNameInTab,
        ExtendedDef,
        AttributeDef,
        EnumerationDef,
        ItemDef,
        PartDef,
        ExtendedUsage,
        Attribute,
        Enumeration,
        Item,
        ItemRef,
        Part,
        PartRef,
        CommentWithoutKeyword,
        CommentWithKeyword,
        DocumentationNode,
        TextualRepresentationNode,
        NAryAssociationDot
    };

    /// Symbols of the edges, spelled in the file like the productions of the graphical BNF of the standard.
    enum class EdgeSymbol {
        BinaryDependency,
        NAryDependencyClientLink,
        NAryDependencySupplierLink,
        AnnotationLink,
        Import,
        TopLevelImport,
        RecursiveImport,
        OwnedMembership,
        UnownedMembership,
        Subclassification,
        Subsetting,
        ReferenceSubsetting,
        Definition,
        Redefinition,
        CompositeFeatureMembership,
        NoncompositeFeatureMembership
    };

    /// Kinds of compartments.
    enum class CompartmentKind {
        General,
        Documentation,
        Packages,
        Members,
        Relationships,
        Features,
        Variants,
        VariantElementusages,
        Attributes,
        Enums,
        Items,
        Parts,
        DirectedFeatures
    };

    /// Relationship names of the relationships compartment (`relationship-name` of the graphical BNF).
    enum class RelationshipName {
        Defines,
        DefinedBy,
        Specializes,
        SpecializedBy,
        ConnectTo,
        Subsets,
        SubsettedBy,
        Performs,
        PerformedBy,
        Allocated,
        AllocatedTo,
        Satisfy,
        SatisfiedBy
    };

    /// All symbols and compartment kinds, in the order of the enumerations.
    SYSMLV2FILE_EXPORT const std::vector<NodeSymbol>& allNodeSymbols();
    SYSMLV2FILE_EXPORT const std::vector<EdgeSymbol>& allEdgeSymbols();
    SYSMLV2FILE_EXPORT const std::vector<CompartmentKind>& allCompartmentKinds();

    /// Keyword of a symbol or compartment kind as written in a `.sysmlg` file.
    SYSMLV2FILE_EXPORT std::string_view toKeyword(NodeSymbol symbol);
    SYSMLV2FILE_EXPORT std::string_view toKeyword(EdgeSymbol symbol);
    SYSMLV2FILE_EXPORT std::string_view toKeyword(CompartmentKind kind);

    /// Reverse of toKeyword(); empty for any other text.
    SYSMLV2FILE_EXPORT std::optional<NodeSymbol> nodeSymbolFromKeyword(std::string_view keyword);
    SYSMLV2FILE_EXPORT std::optional<EdgeSymbol> edgeSymbolFromKeyword(std::string_view keyword);
    SYSMLV2FILE_EXPORT std::optional<CompartmentKind> compartmentKindFromKeyword(std::string_view keyword);

    /// Node categories of the standard.
    SYSMLV2FILE_EXPORT bool isDefinitionNode(NodeSymbol symbol);
    SYSMLV2FILE_EXPORT bool isUsageNode(NodeSymbol symbol);
    SYSMLV2FILE_EXPORT bool isPackageNode(NodeSymbol symbol);
    SYSMLV2FILE_EXPORT bool isAnnotationNode(NodeSymbol symbol);
    SYSMLV2FILE_EXPORT bool isDotNode(NodeSymbol symbol);
    /// Definition or usage node.
    SYSMLV2FILE_EXPORT bool isTypeNode(NodeSymbol symbol);
    /// Package or type node.
    SYSMLV2FILE_EXPORT bool isNamespaceNode(NodeSymbol symbol);
    /// Usage, definition, annotation or namespace node (every node except the dot).
    SYSMLV2FILE_EXPORT bool isElementNode(NodeSymbol symbol);

    /// True for the edges that determine the owner of their tail node.
    SYSMLV2FILE_EXPORT bool isOwnershipEdge(EdgeSymbol symbol);

    /// `layout (x, y, width, height)`.
    struct Layout {
        double x = 0.0;
        double y = 0.0;
        double width = 0.0;
        double height = 0.0;
        /// Position of the keyword `layout`.
        SourcePosition position;
    };

    /// A declaration (of a definition or usage) or identification (of a package or annotation).
    struct Declaration {
        /// The whole declaration.
        TextPiece text;
        /// Name as written (quotes included).
        std::optional<TextPiece> declaredName;
        /// Short name as written, without `<` and `>`.
        std::optional<TextPiece> shortName;
        /**
         * The declaration contains the specialization part of the grammar: a subclassification part for definitions, a
         * feature specialization part for usages (which may consist of a multiplicity only, e.g. `[2]`).
         */
        bool hasSpecializationPart = false;
        /**
         * Usages without name and short name: the name they get from the first redefinition written in the declaration (the
         * last segment of its target); a reference subsetting gives none. It declares nothing.
         */
        std::optional<Name> effectiveName;
        /**
         * Usages without name and short name: the last segment of the first reference subsetting written in the declaration
         * (`::> x`, `references x`). Some usages, such as variants, are known by it. It declares nothing.
         */
        std::optional<Name> referencedName;
    };

    /// `ref-prefix 'ref'?`, split into its words; every part is absent if it is not written.
    struct RefPrefix {
        /// `in`, `out` or `inout`.
        std::optional<TextPiece> direction;
        std::optional<TextPiece> derived;
        /// `abstract` or `variation`.
        std::optional<TextPiece> abstractOrVariation;
        std::optional<TextPiece> constant;
        std::optional<TextPiece> ref;
    };

    /// The cross feature of an `end` prefix: a ref prefix followed by a usage declaration.
    struct CrossFeature : RefPrefix {
        /// Name and/or specializations and multiplicity, e.g. `n : X` or `[2]`.
        TextPiece declaration;
        /// The declaration has a name or short name (it is not only a specialization or multiplicity).
        bool hasIdentification = false;
    };

    /**
     * The prefix of a usage (`ref-prefix 'ref'? …` or `end cross-feature? …`), split at the places where the textual notation
     * allows words to be inserted. Written one after the other, the parts give the prefix apart from whitespace (and comments
     * between the parts): the RefPrefix members, `end`, the cross feature (its RefPrefix members and declaration), `remainder`.
     * To add `derived`, write it between `direction` and `abstractOrVariation`; to add `ref`, between `constant` and `remainder`.
     * Neither word can be added to an `end` prefix; the RefPrefix members of the usage itself are absent there.
     *
     * Quirk of the textual grammar: the declaration after `end` is read as a cross feature as far as possible. In `end n : X`
     * the name `n` belongs to the cross feature and the usage is `: X`, without a name (`end a b : X` is the usage `b` with the
     * cross feature `a`). Inserting an element keyword after such a prefix gives valid text with an unnamed usage; see
     * unnamedWithCrossFeature.
     */
    struct UsagePrefix : RefPrefix {
        /// The keyword `end`.
        std::optional<TextPiece> end;
        std::optional<CrossFeature> crossFeature;
        /// `individual`, portion kind and `#` extension keywords.
        std::optional<TextPiece> remainder;
        /**
         * There is a cross feature and the usage has no name or short name of its own: the author most likely meant the name of
         * the cross feature as the name of the usage.
         */
        bool unnamedWithCrossFeature = false;
    };

    /// The prefix of a definition.
    struct DefinitionPrefix {
        /// `abstract` or `variation`.
        std::optional<TextPiece> abstractOrVariation;
        /// `#` extension keywords.
        std::optional<TextPiece> extensionKeywords;
    };

    /// Name compartment of a definition or usage node.
    struct NameCompartment {
        /// Text between the guillemets. It consists of the prefix and the element keyword (apart from whitespace and comments).
        TextPiece keyword;
        /// Usage nodes only.
        std::optional<UsagePrefix> usagePrefix;
        /// Definition nodes only.
        std::optional<DefinitionPrefix> definitionPrefix;
        /// `part`, `part def`, `enum def`, `def` (extended definitions) …; absent for extended usages.
        std::optional<TextPiece> elementKeyword;
        std::optional<Declaration> declaration;
        /// Position of the `^` of an inherited usage.
        std::optional<SourcePosition> inheritedMarker;
        /// Names after `«alias»`.
        std::vector<QualifiedName> aliases;
    };

    /// A `rel-name` is either an identification (`<s> n`, `n`) or a qualified name with at least one `::`.
    enum class RelNameKind { Identification, QualifiedName };

    struct RelName {
        TextPiece text;
        RelNameKind kind = RelNameKind::Identification;
        /// Identification only: short name as written, without `<` and `>`.
        std::optional<TextPiece> shortName;
        /// Identification only: name as written.
        std::optional<TextPiece> name;
        /// Qualified names only: the segments, at least two.
        std::vector<Name> segments;
    };

    enum class AnnotationKind { Comment, Documentation, TextualRepresentation };

    /// Contents of an annotation node or of a documentation compartment.
    struct Annotation {
        AnnotationKind kind = AnnotationKind::Comment;
        std::optional<Declaration> identification;
        /// String literal after `locale`, quotes included.
        std::optional<TextPiece> locale;
        /// String literal after `language`, quotes included.
        std::optional<TextPiece> language;
        /// The comment block of the body, including its delimiters.
        TextPiece body;
    };

    enum class ElementType { Node, Edge };

    /// Reference to an element of a DiagramGraph: index into DiagramGraph::nodes or DiagramGraph::edges.
    struct ElementRef {
        ElementType type = ElementType::Node;
        size_t index = 0;
    };

    enum class EntryPrefix {
        None,
        /// `^`
        Inherited,
        /// `/`
        Derived
    };

    /// Kind of a complete textual element inside a compartment.
    enum class ItemKind {
        Usage,
        Definition,
        Alias,
        Import,
        /// Comment, documentation, textual representation or metadata.
        Annotation,
        /// Any other element of the textual notation (package, dependency, KerML type …).
        Other
    };

    /**
     * What ItemKind does not tell about a complete textual element. The kind that goes with each value is given in
     * brackets.
     */
    enum class ElementDetail {
        None,
        /// `enum x : E;` [Usage]
        EnumerationUsage,
        /// A usage whose element keyword consists of `#` keywords only, e.g. `#m x;` or `ref #m x;` [Usage]
        ExtendedUsage,
        /// `:>> h …` or `redefines h …` without element keyword [Usage]
        RedefinitionShorthand,
        /// The KerML feature written with the keyword `feature` [Usage]
        KerMLFeature,
        /**
         * Any other element that only KerML has: `step x;`, `class C;`, a specialization relationship, or a feature
         * without element keyword but with a KerML prefix word such as `composite` or `var` [Usage or Other]
         */
        KerMLElement,
        /// [Other]
        Dependency,
        /// A package or library package [Other]
        Package
    };

    /// What is known about an entry of the members, variants, variant elementusages and directed features compartments.
    struct TextualElement {
        ItemKind kind = ItemKind::Other;
        ElementDetail detail = ElementDetail::None;
        /**
         * Usages only (false for every other kind): the element names its kind, by a keyword such as `part`, `attribute`,
         * `ref`, `individual`, `snapshot` or `enum`, or by a `#` keyword. False e.g. for `x : T;`, `in d;`, `end e : T;`,
         * `:>> h;` and the variant reference of `in variant x;`.
         */
        bool hasElementKeyword = false;
        /**
         * The entry is nothing but one name and `;` (without `^` or `/`), e.g. `part1;`. After `variant` this is a reference to an existing
         * element and not a declaration, although CompartmentEntry::names reports the name as the grammar read it.
         */
        bool isBareName = false;
        /// A `perform`, `exhibit` or `include` usage: without a name of its own it is known by what it references.
        bool isPerformed = false;
        /// The usage is an `end` feature.
        bool isEnd = false;
        /// The element starts with `then` (directed features compartment only).
        bool isThen = false;
        /// The element is written with `variant` (directed features compartment only).
        bool isVariant = false;
        /// `in`, `out` or `inout`.
        std::optional<TextPiece> direction;
        /// Visibility written on the element (directed features compartment only can have one).
        std::optional<TextPiece> visibility;
        /**
         * Directed features compartment only: a direction written inside the element in addition to `direction`
         * (`in out x;`). The textual notation cannot express it.
         */
        std::optional<TextPiece> secondDirection;
        /**
         * Directed features compartment only: the entry's text after `direction` and visibility, e.g. `part w;` of
         * `in private part w;`, so that the two can be written in the order of the textual notation (`private in part w;`).
         * It is the end of the entry's `text`, so `derivedOffset` less the difference of their lengths is the offset into it.
         */
        std::optional<TextPiece> body;
        /// The element is already marked `derived`.
        bool derived = false;
        /**
         * Byte offset into the entry's `text.text` at which `derived ` has to be inserted to mark the element as derived. Absent if
         * it is already derived or if it cannot be (not a usage, `end`, `then` or a KerML feature).
         */
        std::optional<size_t> derivedOffset;
        /// EnumerationUsage only: a word such as `ref`, `end`, `derived` or `#m` is written before `enum`.
        bool prefixedEnumeration = false;
    };

    /// One entry of a textual compartment.
    struct CompartmentEntry {
        EntryPrefix prefix = EntryPrefix::None;
        /// Position of the entry (of its prefix, if it has one).
        SourcePosition position;
        /**
         * The entry without its prefix and without the `;` added by the carrier format. Entries of the members, variants,
         * variant elementusages and directed features compartments are complete textual elements and keep their `;` or body.
         */
        TextPiece text;
        /**
         * Names of the element that the entry declares; empty if it declares none (and in the relationships compartment).
         * See TextualElement::isBareName for entries of variants compartments.
         */
        DeclaredNames names;
        /// Entries without declared names: see Declaration::effectiveName.
        std::optional<Name> effectiveName;
        /**
         * Textual entries (members, variants, variant elementusages, directed features) without declared names: the last segment
         * of the reference subsetting of the element (`perform x;`, `include use case ::> x;`, `part ::> x;`), see
         * Declaration::referencedName and TextualElement::isPerformed.
         */
        std::optional<Name> referencedName;
        /**
         * Members and features compartments only: byte offset into `text.text` at which `ref ` has to be inserted so that the
         * textual notation reads the entry as the reference usage it is. Set for two forms without element keyword: an `end`
         * usage of the members compartment (without `ref` it is a KerML feature, or a syntax error in a definition or usage
         * body), and a name with exactly one subsetting and nothing else, such as `x :> a` (which a definition or usage body
         * reads as a KerML subsetting relationship; this form needs `ref` only there).
         */
        std::optional<size_t> referenceOffset;
        /**
         * Features, attributes, enums, items and parts compartments: `text` split into the usage prefix and the rest
         * (declaration and value). The parts of the prefix followed by `rest` give `text` apart from whitespace and comments.
         */
        std::optional<UsagePrefix> usagePrefix;
        std::optional<TextPiece> rest;
        /// Same compartments: `rest` has a declaration and is not only a value (`= 3`).
        bool hasDeclaration = false;
        /// Members, variants, variant elementusages and directed features compartments.
        std::optional<TextualElement> element;
        /// Relationships compartment only: the relationship name (e.g. `defined by`) and the qualified name after it.
        std::optional<TextPiece> relationshipName;
        std::optional<QualifiedName> relationshipTarget;
        /// Relationships compartment only: the value of `relationshipName`.
        std::optional<RelationshipName> relationship;
    };

    struct Compartment {
        CompartmentKind kind = CompartmentKind::General;
        SourcePosition position;
        std::vector<CompartmentEntry> entries;
        /// General compartment only: the elements nested in it, in source order.
        std::vector<ElementRef> elements;
        /// Documentation compartment only.
        std::optional<Annotation> documentation;
        /// The compartment ends with an ellipsis.
        bool ellipsis = false;
    };

    struct Node {
        NodeSymbol symbol = NodeSymbol::PartDef;
        /// Position of the symbol keyword.
        SourcePosition position;
        std::optional<std::string> identifier;
        std::optional<Layout> layout;
        /// Definition and usage nodes.
        std::optional<NameCompartment> nameCompartment;
        /// Package nodes.
        std::optional<Declaration> identification;
        /// Annotation nodes.
        std::optional<Annotation> annotation;
        /// The `rel-name` of an n-ary association dot.
        std::optional<RelName> label;
        std::vector<Compartment> compartments;
        /// All elements nested in this node (general view and general compartments), in source order.
        std::vector<ElementRef> children;
        /// The general view of a package ends with an ellipsis.
        bool viewEllipsis = false;
        /// Index of the node this node is nested in.
        std::optional<size_t> parent;
        /// Index of the diagram containing the node.
        size_t diagram = 0;
    };

    struct EdgeEnd {
        std::string identifier;
        SourcePosition position;
    };

    /// `symbol id? (tail -> head)`.
    struct Edge {
        EdgeSymbol symbol = EdgeSymbol::Definition;
        /// Position of the symbol keyword.
        SourcePosition position;
        std::optional<std::string> identifier;
        /// The plain end (written first).
        EdgeEnd tail;
        /// The end at which the head of the symbol is drawn (written second).
        EdgeEnd head;
        /// `rel-name` of dependencies and annotation links.
        std::optional<RelName> label;
        /// Visibility of the import edges.
        std::optional<TextPiece> visibility;
        /// Index of the node this edge is nested in.
        std::optional<size_t> parent;
        size_t diagram = 0;
    };

    struct Diagram {
        std::optional<std::string> identifier;
        SourcePosition position;
        /// Top level elements in source order.
        std::vector<ElementRef> elements;
        bool ellipsis = false;
    };

    /**
     * The name that an identifier stands for, used for all comparisons: an unrestricted name loses its quotes and has its escape
     * sequences resolved (`'u'` and `u` are the same identifier). Apply it once, to an identifier as written.
     */
    SYSMLV2FILE_EXPORT std::string normalizeIdentifier(std::string_view written);

    /// The diagrams of one file. Nodes and edges are stored flat, each in source order.
    struct SYSMLV2FILE_EXPORT DiagramGraph {
        using IdentifierIndex = std::map<std::string, ElementRef, std::less<>>;

        std::vector<Diagram> diagrams;
        std::vector<Node> nodes;
        std::vector<Edge> edges;

        /**
         * Nodes and edges by normalized identifier (see normalizeIdentifier()); for duplicates the element that comes first in
         * the source.
         */
        IdentifierIndex identifierIndex() const;

        /// Node or edge with the identifier, given as it may be written. Linear: use identifierIndex() for many lookups.
        std::optional<ElementRef> find(std::string_view identifier) const;

        /**
         * Owner of every node: the head of the first ownership edge (owned, composite or noncomposite membership) whose tail
         * is the node, else the node it is nested in, else none (root). Only edges that validate() accepts count: both ends
         * denote one node each (no duplicate identifier) of the required kind.
         * The result is only free of cycles if the graph passes validate().
         * The call is linear in the size of the graph: call it once and index the result.
         */
        std::vector<std::optional<size_t>> owners() const;
    };
}
