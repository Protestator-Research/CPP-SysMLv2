//
// Mapping of the graphical notation, as stored in a DiagramGraph, to the textual notation of SysML v2.
//
// This header is data and lookup only: it says into what each element of a diagram is lowered, the translation itself is not
// done here. The rules that are not expressible as one row (order of members, qualified names, ...) are described in
// conformance-test/testdata/graphical/lowering/README.md, together with the examples that specify them.
//
#pragma once

#include <optional>
#include <string_view>
#include <vector>

#include <sysmlv2/graphical/DiagramGraph.h>
#include <sysmlv2/sysmlv2file_global.h>

namespace SysMLv2::Files::Graphical {

    /**
     * Properties and combinations that are not a symbol of their own but need their own rule. The row key of a value is
     * `construct:<name>`, see mappingOf().
     */
    enum class Construct {
        // supported
        DefinitionSpecializationAppend,
        UsageSpecializationAppend,
        RepeatedRelationship,
        OwnershipEdgeOverridesNesting,
        QualifiedEndName,
        QualifiedAlias,
        UnqualifiedAlias,
        InheritedEntry,
        DerivedEntry,
        Ellipsis,
        Layout,
        InheritedNode,
        VariantByOwnership,
        RefAlreadyWritten,
        UnnamedWithTextualForm,
        AnnotationOnRelationship,
        DirectedVisibility,
        FeaturesEndReference,
        AnnotationEffectiveOwner,
        SeveralDiagrams,
        OwnedUsageBecomesFeature,
        SpecializationDeclaredAndDrawn,
        SubsettingShorthandReference,
        MembersEndReference,
        // unsupported in stage 1
        UnnamedWithoutTextualForm,
        UnnamedEdgeEnd,
        UnnamedNamespaceReference,
        ShadowedQualifiedName,
        EnumDefAbstractOrVariation,
        EnumDefOtherMember,
        EnumValuePrefix,
        EnumValueWithoutName,
        VariantRedefinitionShorthand,
        VariantEnum,
        VariantExtensionKeyword,
        VariantDefinition,
        VariantNonUsage,
        VariantOutsideVariation,
        VariationCompartmentUsage,
        FeatureMembershipIntoVariation,
        KermlMemberInTypeNode,
        DirectedTwoDirections,
        DirectedVariant,
        DirectedNonUsage,
        EndCrossFeatureUnnamed,
        RefOrDerivedOnEnd,
        DerivedNotPossible,
        RelationshipWrongOwner,
        RootAlias,
        AliasUnknownNamespace,
        EdgeAtInheritedNode,
        EdgeAtImportedPackage,
        ImportedPackageContents,
        ImportedPackageUnnamed,
        CompositeMembershipOnReferentialUsage,
        AnnotationOnOtherEdge,
        SeveralAnnotationsOnRelationship,
        AnnotationOnAnnotation,
        UnnamedCommentSeveralLinks,
        AnnotationOwnedElsewhere,
        DependencyQualifiedName,
        AnnotationLinkLabel,
        DirectedEndOrSuccession,
        CommentOnRelationshipAmongSeveral,
        InheritedNodeContents,
        AliasOfUnnamed,
        DuplicateDeclaration,
        ReferenceToRelationshipAnnotation,
        VariantWithoutElementKeyword
    };

    enum class MappingCategory { Node, Compartment, Relationship, Annotation, Edge, Construct };

    /// The distinct forms of lowering.
    enum class LoweringForm {
        /// `package <identification>` with a body or `;`.
        PackageDeclaration,
        /// `import <name>::*;` for the package an imported package node names.
        NamespaceImportOfNode,
        /// Keyword and declaration of the name compartment of a definition, followed by a body or `;`.
        Definition,
        /// Keyword and declaration of the name compartment of a usage, followed by a body or `;`.
        Usage,
        /// Like Usage, with `ref` inserted into the prefix.
        ReferenceUsage,
        /// A comment, with or without the keyword `comment`.
        Comment,
        /// `doc`.
        Documentation,
        /// `(rep <identification>)? language "..."`.
        TextualRepresentation,
        /// `dependency (<name> from)? <clients> to <suppliers>`.
        Dependency,
        /// Adds a name to the clients of the dependency of a dot.
        DependencyClient,
        /// Adds a name to the suppliers of the dependency of a dot.
        DependencySupplier,
        /// Connects an annotation to the annotated element (`about` or placement in its body).
        AnnotationLink,
        /// `<visibility> import <name><suffix>;`.
        Import,
        /// The member is written in the body of its owner.
        Nesting,
        /// Like Nesting, with `ref` inserted into the member.
        ReferenceNesting,
        /// `<operator> <name>` appended to a declaration.
        SpecializationClause,
        /// The nested elements are members of the node.
        NestedElements,
        /// One usage per entry, the keyword of the compartment inserted after the usage prefix.
        KeywordedEntry,
        /// One usage per entry without a keyword.
        PlainEntry,
        /// The entry is a textual element and is copied.
        CopiedElement,
        /// `variant ` followed by the entry.
        VariantElement,
        /// `<visibility> <direction> <element>`.
        DirectedElement,
        /// `package <identification>;` per entry.
        PackageEntry,
        /// `alias <name> for <element>;`.
        Alias,
        /// Contributes no element of its own; it changes how another form is written.
        Rule,
        /// Contributes nothing.
        Ignored,
        /// No textual form in stage 1.
        None
    };

    /// Where the produced text is written.
    enum class Placement {
        /// Body of the effective owner of the element (see the README), the root namespace if it has none.
        OwnerBody,
        /// Body of the node that has the compartment.
        NodeBody,
        /// Merged into the declaration of an element (the tail of an edge or the node that has the compartment).
        Declaration,
        /// Body of the tail of an import edge.
        ImportingNamespaceBody,
        /// Namespace of the node in which the edge or dot is written, else the root namespace.
        EnclosingNamespace,
        /// Body of the annotated element.
        AnnotatedElementBody,
        /// Relationship body of the annotated dependency or import.
        RelationshipBody,
        /// The namespace named by the qualifier of an alias name.
        QualifierNamespace,
        /// Wherever the referring text is.
        WhereReferenced,
        /// Decided by name and links of the comment: commentRule().
        ByCommentRule,
        /// An annotation link produces no text of its own: the row of the annotation it starts at decides.
        ByAnnotation,
        /// Where the first statement of a repeated relationship puts it.
        FirstOccurrence,
        Nowhere
    };

    enum class SupportStatus { Supported, UnsupportedInStage1 };

    /// Whose limitation makes a row unsupported.
    enum class Limit {
        /// The row is supported.
        None,
        /// The `.sysmlg` format, which follows the graphical BNF.
        CarrierFormat,
        /// The SysML language (the standard).
        Language,
        /// The textual parser or resolver of the project, which is stricter or weaker than the standard here.
        TextualParser,
        /// The diagram graph does not expose what the lowering would need.
        DiagramGraph,
        /// Left out of stage 1.
        StageScope
    };

    /// What MappingRow::text is.
    enum class TextRole {
        /// No fixed text.
        None,
        /// A keyword the lowering writes.
        Keyword,
        /// A keyword written only if the dependency has a name.
        NamedOnlyKeyword,
        /// An operator in front of a name.
        Operator,
        /// Appended to a name.
        Suffix,
        /// Written between the items of a list or the segments of a name.
        Separator
    };

    /// How far a row is backed by the representative notation tables of clause 7.
    enum class Confirmation {
        /// Not shown there: a decision of this project.
        Proposal,
        /// Stated by a note of a table row, without a drawn pair of graphical and textual notation.
        TableNote,
        /// A table row shows the pair of graphical and textual notation.
        TablePair
    };

    /// The declarations a specialization form applies to.
    enum class DeclarationKinds { NotApplicable, Definitions, Usages, DefinitionsAndUsages };

    /// One row of the mapping.
    struct MappingRow {
        /// Unique name, `node:<keyword>`, `compartment:<keyword>`, `relationship:<name>`, `annotation:<kind>`, `edge:<keyword>`
        /// or `construct:<name>`. The example files of the specification name rows by it.
        std::string_view key;
        MappingCategory category = MappingCategory::Construct;
        LoweringForm form = LoweringForm::None;
        /// Fixed text the row contributes; empty if everything is taken from the diagram.
        std::string_view text;
        TextRole textRole = TextRole::None;
        Placement placement = Placement::Nowhere;
        SupportStatus status = SupportStatus::Supported;
        /// Why the row is unsupported; empty for supported rows.
        std::string_view reason;
        /// Limit::None exactly for supported rows.
        Limit limit = Limit::None;
        /// Clause of the standard (graphical BNF 8.2.3.x) and table row of clause 7 the row was read from.
        std::string_view reference;
        Confirmation confirmation = Confirmation::Proposal;
        /// Relationship names only: the edge symbol that states the same relationship.
        std::optional<EdgeSymbol> equivalentEdge;
        /// Specialization forms only.
        DeclarationKinds appliesTo = DeclarationKinds::NotApplicable;
        /**
         * Unsupported rows only (else 0): one diagnostic is reported per offending construct (node, compartment entry, edge or
         * alias name); if several rows apply to it, the one with the smallest number. Every unsupported row has its own number.
         */
        int precedence = 0;
    };

    /// Number of different annotated elements of a comment (two links to one element count once).
    enum class LinkCount { None, One, Several };

    /// The text in front of the locale and body of a comment.
    enum class CommentText {
        /// Nothing: `/* */`.
        Bare,
        /// `comment <identification>`.
        Keyword,
        /// `comment <identification> about <names>`.
        KeywordAbout
    };

    /// One case of the lowering of a comment node.
    struct CommentRule {
        /// The comment has a name or short name.
        bool identified = false;
        LinkCount links = LinkCount::None;
        /// At least one annotated element is a relationship (dependency, n-ary dot or import).
        bool onRelationship = false;
        CommentText text = CommentText::Bare;
        /// Placement::Nowhere if unsupported.
        Placement placement = Placement::OwnerBody;
        /// The row of the case if it has no textual form.
        std::optional<Construct> unsupported;
    };

    /// All cases: identified or not; without link, with one and with several, with or without a relationship.
    SYSMLV2FILE_EXPORT const std::vector<CommentRule>& allCommentRules();
    /// @p onRelationship is ignored for LinkCount::None.
    SYSMLV2FILE_EXPORT const CommentRule& commentRule(bool identified, LinkCount links, bool onRelationship);

    SYSMLV2FILE_EXPORT const std::vector<RelationshipName>& allRelationshipNames();
    SYSMLV2FILE_EXPORT const std::vector<AnnotationKind>& allAnnotationKinds();
    SYSMLV2FILE_EXPORT const std::vector<Construct>& allConstructs();

    /// The relationship name as written, words separated by one space.
    SYSMLV2FILE_EXPORT std::string_view toKeyword(RelationshipName name);
    /// Reverse of toKeyword(); any run of white space between the words is allowed (the grammar allows no comments there).
    SYSMLV2FILE_EXPORT std::optional<RelationshipName> relationshipNameFromText(std::string_view text);

    /// Row of a value; std::out_of_range for a value that is not an enumerator.
    SYSMLV2FILE_EXPORT const MappingRow& mappingOf(NodeSymbol symbol);
    SYSMLV2FILE_EXPORT const MappingRow& mappingOf(CompartmentKind kind);
    SYSMLV2FILE_EXPORT const MappingRow& mappingOf(RelationshipName name);
    SYSMLV2FILE_EXPORT const MappingRow& mappingOf(AnnotationKind kind);
    SYSMLV2FILE_EXPORT const MappingRow& mappingOf(EdgeSymbol symbol);
    SYSMLV2FILE_EXPORT const MappingRow& mappingOf(Construct construct);

    /// Every row once: nodes, compartments, relationship names, annotations, edges, constructs, each in the order of the enum.
    SYSMLV2FILE_EXPORT const std::vector<MappingRow>& allMappingRows();
}
