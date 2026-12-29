
    #include <sysmlv2/sysmlv2file_global.h>


    #include <sysmlv2/sysmlv2file_global.h>


    #include <sysmlv2/sysmlv2file_global.h>


// Generated from filehandling/resources/grammars/SysMLv2Graphical.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"
#include <sysmlv2/graphical/parser/SysMLv2GraphicalVisitor.h>


/**
 * This class provides an empty implementation of SysMLv2GraphicalVisitor, which can be
 * extended to create a visitor which only needs to handle a subset of the available methods.
 */
class SYSMLV2FILE_EXPORT SysMLv2GraphicalBaseVisitor : public SysMLv2GraphicalVisitor {
public:

  virtual std::any visitDiagram_file(SysMLv2GraphicalParser::Diagram_fileContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDiagram(SysMLv2GraphicalParser::DiagramContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitElement_id(SysMLv2GraphicalParser::Element_idContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitLayout_info(SysMLv2GraphicalParser::Layout_infoContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitLayout_value(SysMLv2GraphicalParser::Layout_valueContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEdge_ends(SysMLv2GraphicalParser::Edge_endsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEdge_end(SysMLv2GraphicalParser::Edge_endContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitElement_graphical(SysMLv2GraphicalParser::Element_graphicalContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCompartment(SysMLv2GraphicalParser::CompartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitGeneral_compartment(SysMLv2GraphicalParser::General_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitGeneral_view(SysMLv2GraphicalParser::General_viewContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEllipsis_at_lower_left_corner(SysMLv2GraphicalParser::Ellipsis_at_lower_left_cornerContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitGeneral_element(SysMLv2GraphicalParser::General_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitElement_node(SysMLv2GraphicalParser::Element_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRel_name(SysMLv2GraphicalParser::Rel_nameContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDependencies_and_annotations_element(SysMLv2GraphicalParser::Dependencies_and_annotations_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDependencies_element(SysMLv2GraphicalParser::Dependencies_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBinary_dependency(SysMLv2GraphicalParser::Binary_dependencyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitN_ary_dependency(SysMLv2GraphicalParser::N_ary_dependencyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitN_ary_dependency_client_or_supplier_link(SysMLv2GraphicalParser::N_ary_dependency_client_or_supplier_linkContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitN_ary_association_dot(SysMLv2GraphicalParser::N_ary_association_dotContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitN_ary_dependency_client_link(SysMLv2GraphicalParser::N_ary_dependency_client_linkContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitN_ary_dependency_supplier_link(SysMLv2GraphicalParser::N_ary_dependency_supplier_linkContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAnnotation_node(SysMLv2GraphicalParser::Annotation_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitText_block(SysMLv2GraphicalParser::Text_blockContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitComment_node(SysMLv2GraphicalParser::Comment_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitComment_without_keyword(SysMLv2GraphicalParser::Comment_without_keywordContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitComment_with_keyword(SysMLv2GraphicalParser::Comment_with_keywordContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDocumentation_node(SysMLv2GraphicalParser::Documentation_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDocumentation_compartment(SysMLv2GraphicalParser::Documentation_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTextual_representation_node(SysMLv2GraphicalParser::Textual_representation_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitLanguage_string(SysMLv2GraphicalParser::Language_stringContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAnnotation_link(SysMLv2GraphicalParser::Annotation_linkContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAnnotated_element(SysMLv2GraphicalParser::Annotated_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitGeneral_node(SysMLv2GraphicalParser::General_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNamespace_node(SysMLv2GraphicalParser::Namespace_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPackage_node(SysMLv2GraphicalParser::Package_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPackage_with_name_inside(SysMLv2GraphicalParser::Package_with_name_insideContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPackage_with_name_in_tab(SysMLv2GraphicalParser::Package_with_name_in_tabContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitImported_package_with_name_inside(SysMLv2GraphicalParser::Imported_package_with_name_insideContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitImported_package_with_name_in_tab(SysMLv2GraphicalParser::Imported_package_with_name_in_tabContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPackage_compartment(SysMLv2GraphicalParser::Package_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPackages_compartment(SysMLv2GraphicalParser::Packages_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPackages_compartment_contents(SysMLv2GraphicalParser::Packages_compartment_contentsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPackages_compartment_element(SysMLv2GraphicalParser::Packages_compartment_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMembers_compartment(SysMLv2GraphicalParser::Members_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMembers_compartment_contents(SysMLv2GraphicalParser::Members_compartment_contentsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMembers_compartment_element(SysMLv2GraphicalParser::Members_compartment_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRelationships_compartment(SysMLv2GraphicalParser::Relationships_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRelationships_compartment_contents(SysMLv2GraphicalParser::Relationships_compartment_contentsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRelationships_compartment_element(SysMLv2GraphicalParser::Relationships_compartment_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRelationship_name(SysMLv2GraphicalParser::Relationship_nameContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitGeneral_relationship(SysMLv2GraphicalParser::General_relationshipContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitImport_graphical(SysMLv2GraphicalParser::Import_graphicalContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTop_level_import(SysMLv2GraphicalParser::Top_level_importContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRecursive_import(SysMLv2GraphicalParser::Recursive_importContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_membership(SysMLv2GraphicalParser::Owned_membershipContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUnowned_membership(SysMLv2GraphicalParser::Unowned_membershipContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitType_node(SysMLv2GraphicalParser::Type_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDefinition_name_with_alias(SysMLv2GraphicalParser::Definition_name_with_aliasContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUsage_name_with_alias(SysMLv2GraphicalParser::Usage_name_with_aliasContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCompartment_stack(SysMLv2GraphicalParser::Compartment_stackContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeatures_compartment(SysMLv2GraphicalParser::Features_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeatures_compartment_contents(SysMLv2GraphicalParser::Features_compartment_contentsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeatures_compartment_element(SysMLv2GraphicalParser::Features_compartment_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitVariants_compartment(SysMLv2GraphicalParser::Variants_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitVariants_compartment_contents(SysMLv2GraphicalParser::Variants_compartment_contentsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitVariant_elementusages_compartment(SysMLv2GraphicalParser::Variant_elementusages_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitType_relationship(SysMLv2GraphicalParser::Type_relationshipContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSubclassification_graphical(SysMLv2GraphicalParser::Subclassification_graphicalContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDefinition_graphical(SysMLv2GraphicalParser::Definition_graphicalContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSubsetting_graphical(SysMLv2GraphicalParser::Subsetting_graphicalContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitReference_subsetting(SysMLv2GraphicalParser::Reference_subsettingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRedefinition_graphical(SysMLv2GraphicalParser::Redefinition_graphicalContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitComposite_feature_membership(SysMLv2GraphicalParser::Composite_feature_membershipContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNoncomposite_feature_membership(SysMLv2GraphicalParser::Noncomposite_feature_membershipContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEl_prefix(SysMLv2GraphicalParser::El_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUsage_cp(SysMLv2GraphicalParser::Usage_cpContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitExtended_def(SysMLv2GraphicalParser::Extended_defContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitExtended_def_name_compartment(SysMLv2GraphicalParser::Extended_def_name_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDefinition_node(SysMLv2GraphicalParser::Definition_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitExtended_usage_graphical(SysMLv2GraphicalParser::Extended_usage_graphicalContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitExtended_usage_name_compartment(SysMLv2GraphicalParser::Extended_usage_name_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUsage_node(SysMLv2GraphicalParser::Usage_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAttribute_def(SysMLv2GraphicalParser::Attribute_defContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAttribute_def_name_compartment(SysMLv2GraphicalParser::Attribute_def_name_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAttribute(SysMLv2GraphicalParser::AttributeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAttribute_name_compartment(SysMLv2GraphicalParser::Attribute_name_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAttributes_compartment(SysMLv2GraphicalParser::Attributes_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAttributes_compartment_contents(SysMLv2GraphicalParser::Attributes_compartment_contentsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAttributes_compartment_element(SysMLv2GraphicalParser::Attributes_compartment_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEnumeration_def(SysMLv2GraphicalParser::Enumeration_defContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEnumeration_def_name_compartment(SysMLv2GraphicalParser::Enumeration_def_name_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEnumeration(SysMLv2GraphicalParser::EnumerationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEnumeration_name_compartment(SysMLv2GraphicalParser::Enumeration_name_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEnums_compartment(SysMLv2GraphicalParser::Enums_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEnums_compartment_contents(SysMLv2GraphicalParser::Enums_compartment_contentsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEnums_compartment_element(SysMLv2GraphicalParser::Enums_compartment_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem_def(SysMLv2GraphicalParser::Item_defContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem_def_name_compartment(SysMLv2GraphicalParser::Item_def_name_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem(SysMLv2GraphicalParser::ItemContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem_name_compartment(SysMLv2GraphicalParser::Item_name_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem_ref(SysMLv2GraphicalParser::Item_refContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItems_compartment(SysMLv2GraphicalParser::Items_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItems_compartment_contents(SysMLv2GraphicalParser::Items_compartment_contentsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItems_compartment_element(SysMLv2GraphicalParser::Items_compartment_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPart_def(SysMLv2GraphicalParser::Part_defContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPart_def_name_compartment(SysMLv2GraphicalParser::Part_def_name_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPart(SysMLv2GraphicalParser::PartContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPart_name_compartment(SysMLv2GraphicalParser::Part_name_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPart_ref(SysMLv2GraphicalParser::Part_refContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitParts_compartment(SysMLv2GraphicalParser::Parts_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitParts_compartment_contents(SysMLv2GraphicalParser::Parts_compartment_contentsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitParts_compartment_element(SysMLv2GraphicalParser::Parts_compartment_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDirected_features_compartment(SysMLv2GraphicalParser::Directed_features_compartmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDirected_features_compartment_contents(SysMLv2GraphicalParser::Directed_features_compartment_contentsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDirected_features_compartment_element(SysMLv2GraphicalParser::Directed_features_compartment_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSysml_name(SysMLv2GraphicalParser::Sysml_nameContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitName_or_graphical_keyword(SysMLv2GraphicalParser::Name_or_graphical_keywordContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConnector_end(SysMLv2GraphicalParser::Connector_endContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInterface_end(SysMLv2GraphicalParser::Interface_endContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_identification(SysMLv2GraphicalParser::Feature_identificationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMetaclass(SysMLv2GraphicalParser::MetaclassContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitStart(SysMLv2GraphicalParser::StartContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitIdentification(SysMLv2GraphicalParser::IdentificationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitQualified_name(SysMLv2GraphicalParser::Qualified_nameContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitStart_element(SysMLv2GraphicalParser::Start_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitStartRule(SysMLv2GraphicalParser::StartRuleContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRelationship_body(SysMLv2GraphicalParser::Relationship_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDependency(SysMLv2GraphicalParser::DependencyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDependency_declaration(SysMLv2GraphicalParser::Dependency_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAnnotation(SysMLv2GraphicalParser::AnnotationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_annotation(SysMLv2GraphicalParser::Owned_annotationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAnnotating_member(SysMLv2GraphicalParser::Annotating_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAnnotating_element(SysMLv2GraphicalParser::Annotating_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitComment(SysMLv2GraphicalParser::CommentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDocumentation(SysMLv2GraphicalParser::DocumentationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTextual_representation(SysMLv2GraphicalParser::Textual_representationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRoot_namespace(SysMLv2GraphicalParser::Root_namespaceContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPackage(SysMLv2GraphicalParser::PackageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPackage_body(SysMLv2GraphicalParser::Package_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPackage_body_element(SysMLv2GraphicalParser::Package_body_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPackage_member(SysMLv2GraphicalParser::Package_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAlias_member(SysMLv2GraphicalParser::Alias_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDefinition_element(SysMLv2GraphicalParser::Definition_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUsage_element(SysMLv2GraphicalParser::Usage_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBasic_definition_prefix(SysMLv2GraphicalParser::Basic_definition_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDefinition_extension_keyword(SysMLv2GraphicalParser::Definition_extension_keywordContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDefinition_prefix(SysMLv2GraphicalParser::Definition_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDefinition(SysMLv2GraphicalParser::DefinitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDefinition_declaration(SysMLv2GraphicalParser::Definition_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDefinition_body(SysMLv2GraphicalParser::Definition_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDefinition_body_item(SysMLv2GraphicalParser::Definition_body_itemContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDefinition_member(SysMLv2GraphicalParser::Definition_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitVariant_usage_member(SysMLv2GraphicalParser::Variant_usage_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNon_occurrence_usage_member(SysMLv2GraphicalParser::Non_occurrence_usage_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOccurrence_usage_member(SysMLv2GraphicalParser::Occurrence_usage_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitKerml_feature_member(SysMLv2GraphicalParser::Kerml_feature_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitKerml_explicit_feature(SysMLv2GraphicalParser::Kerml_explicit_featureContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitStructure_usage_member(SysMLv2GraphicalParser::Structure_usage_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBehavior_usage_member(SysMLv2GraphicalParser::Behavior_usage_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_direction(SysMLv2GraphicalParser::Feature_directionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRef_prefix(SysMLv2GraphicalParser::Ref_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBasic_usage_prefix(SysMLv2GraphicalParser::Basic_usage_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEnd_usage_prefix(SysMLv2GraphicalParser::End_usage_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_cross_feature_member(SysMLv2GraphicalParser::Owned_cross_feature_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_cross_feature(SysMLv2GraphicalParser::Owned_cross_featureContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUsage_extention_keyword(SysMLv2GraphicalParser::Usage_extention_keywordContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUnextended_usage_prefix(SysMLv2GraphicalParser::Unextended_usage_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUsage_prefix(SysMLv2GraphicalParser::Usage_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUsage(SysMLv2GraphicalParser::UsageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUsage_declaration(SysMLv2GraphicalParser::Usage_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUsage_completion(SysMLv2GraphicalParser::Usage_completionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUsage_body(SysMLv2GraphicalParser::Usage_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDefault_reference_usage(SysMLv2GraphicalParser::Default_reference_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitReference_usage(SysMLv2GraphicalParser::Reference_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitVariant_reference(SysMLv2GraphicalParser::Variant_referenceContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRedefinition_usage_element(SysMLv2GraphicalParser::Redefinition_usage_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRedefinition_usage(SysMLv2GraphicalParser::Redefinition_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNon_occurrence_usage_element(SysMLv2GraphicalParser::Non_occurrence_usage_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOccurrence_usage_element(SysMLv2GraphicalParser::Occurrence_usage_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitStructure_usage_element(SysMLv2GraphicalParser::Structure_usage_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBehavior_usage_element(SysMLv2GraphicalParser::Behavior_usage_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitVariant_usage_element(SysMLv2GraphicalParser::Variant_usage_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSubsclassification_part(SysMLv2GraphicalParser::Subsclassification_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMultiplicity_part(SysMLv2GraphicalParser::Multiplicity_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_multiplicity(SysMLv2GraphicalParser::Owned_multiplicityContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMultiplicity_range(SysMLv2GraphicalParser::Multiplicity_rangeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAttribute_definition(SysMLv2GraphicalParser::Attribute_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAttribute_usage(SysMLv2GraphicalParser::Attribute_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEnumeration_definition(SysMLv2GraphicalParser::Enumeration_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEnumeration_body(SysMLv2GraphicalParser::Enumeration_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEnumeration_usage_member(SysMLv2GraphicalParser::Enumeration_usage_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEnumerated_value(SysMLv2GraphicalParser::Enumerated_valueContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEnumeration_usage(SysMLv2GraphicalParser::Enumeration_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOccurrence_definition_prefix(SysMLv2GraphicalParser::Occurrence_definition_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOccurrence_definition(SysMLv2GraphicalParser::Occurrence_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitIndividual_definition(SysMLv2GraphicalParser::Individual_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOccurrence_usage_prefix(SysMLv2GraphicalParser::Occurrence_usage_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOccurrence_usage(SysMLv2GraphicalParser::Occurrence_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitIndividual_usage(SysMLv2GraphicalParser::Individual_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPortion_usage(SysMLv2GraphicalParser::Portion_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPortion_kind(SysMLv2GraphicalParser::Portion_kindContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEvent_occurrence_usage(SysMLv2GraphicalParser::Event_occurrence_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSource_succession_member(SysMLv2GraphicalParser::Source_succession_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSource_succession(SysMLv2GraphicalParser::Source_successionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSource_end_member(SysMLv2GraphicalParser::Source_end_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSource_end(SysMLv2GraphicalParser::Source_endContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem_definition(SysMLv2GraphicalParser::Item_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem_usage(SysMLv2GraphicalParser::Item_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPart_definition(SysMLv2GraphicalParser::Part_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPart_usage(SysMLv2GraphicalParser::Part_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPort_definition(SysMLv2GraphicalParser::Port_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPort_usage(SysMLv2GraphicalParser::Port_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConjungated_port_typing(SysMLv2GraphicalParser::Conjungated_port_typingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_typing_target(SysMLv2GraphicalParser::Feature_typing_targetContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTypings(SysMLv2GraphicalParser::TypingsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTyped_by(SysMLv2GraphicalParser::Typed_byContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConnection_definition(SysMLv2GraphicalParser::Connection_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConnection_usage(SysMLv2GraphicalParser::Connection_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConnector_part(SysMLv2GraphicalParser::Connector_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBinary_connector_part(SysMLv2GraphicalParser::Binary_connector_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNary_connector_part(SysMLv2GraphicalParser::Nary_connector_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConnector_end_member(SysMLv2GraphicalParser::Connector_end_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConnecotr_end(SysMLv2GraphicalParser::Connecotr_endContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_cross_multiplicity_member(SysMLv2GraphicalParser::Owned_cross_multiplicity_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_cross_multiplicity(SysMLv2GraphicalParser::Owned_cross_multiplicityContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBinding_connector_as_usage(SysMLv2GraphicalParser::Binding_connector_as_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBinding_end_usage_member(SysMLv2GraphicalParser::Binding_end_usage_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSuccession_as_usage(SysMLv2GraphicalParser::Succession_as_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInterface_definition(SysMLv2GraphicalParser::Interface_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInterface_body(SysMLv2GraphicalParser::Interface_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInterface_body_item(SysMLv2GraphicalParser::Interface_body_itemContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInterface_non_occurrence_usage_member(SysMLv2GraphicalParser::Interface_non_occurrence_usage_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInterface_non_occurrence_usage_element(SysMLv2GraphicalParser::Interface_non_occurrence_usage_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInterface_occurrence_usage_member(SysMLv2GraphicalParser::Interface_occurrence_usage_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInterface_occurrence_usage_element(SysMLv2GraphicalParser::Interface_occurrence_usage_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDefault_interface_end(SysMLv2GraphicalParser::Default_interface_endContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInterface_usage(SysMLv2GraphicalParser::Interface_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInterface_usage_declaration(SysMLv2GraphicalParser::Interface_usage_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInterface_part(SysMLv2GraphicalParser::Interface_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBinary_interface_part(SysMLv2GraphicalParser::Binary_interface_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNary_interface_part(SysMLv2GraphicalParser::Nary_interface_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInterface_end_member(SysMLv2GraphicalParser::Interface_end_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAllocation_definition(SysMLv2GraphicalParser::Allocation_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAllocation_usage(SysMLv2GraphicalParser::Allocation_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAllocation_usage_declaration(SysMLv2GraphicalParser::Allocation_usage_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFlow_definition(SysMLv2GraphicalParser::Flow_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMessage(SysMLv2GraphicalParser::MessageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMessage_declaration(SysMLv2GraphicalParser::Message_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMessage_event_member(SysMLv2GraphicalParser::Message_event_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMessage_event(SysMLv2GraphicalParser::Message_eventContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFlow_usage(SysMLv2GraphicalParser::Flow_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSuccession_flow_usage(SysMLv2GraphicalParser::Succession_flow_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFlow_declaration(SysMLv2GraphicalParser::Flow_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFlow_payload_feature_member(SysMLv2GraphicalParser::Flow_payload_feature_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFlow_payload_feature(SysMLv2GraphicalParser::Flow_payload_featureContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPayload_feature(SysMLv2GraphicalParser::Payload_featureContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPayload_feature_specialization_part(SysMLv2GraphicalParser::Payload_feature_specialization_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFlow_end_member(SysMLv2GraphicalParser::Flow_end_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFlow_end(SysMLv2GraphicalParser::Flow_endContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFlow_end_subsetting(SysMLv2GraphicalParser::Flow_end_subsettingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_chain_prefix(SysMLv2GraphicalParser::Feature_chain_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFlow_feature_member(SysMLv2GraphicalParser::Flow_feature_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFlow_feature(SysMLv2GraphicalParser::Flow_featureContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFlow_feature_redefinition(SysMLv2GraphicalParser::Flow_feature_redefinitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAction_definition(SysMLv2GraphicalParser::Action_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAction_body(SysMLv2GraphicalParser::Action_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAction_body_item(SysMLv2GraphicalParser::Action_body_itemContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNon_behavior_body_item(SysMLv2GraphicalParser::Non_behavior_body_itemContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAction_behavior_member(SysMLv2GraphicalParser::Action_behavior_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInitial_node_member(SysMLv2GraphicalParser::Initial_node_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAction_node_member(SysMLv2GraphicalParser::Action_node_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAction_target_succession_member(SysMLv2GraphicalParser::Action_target_succession_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitGuarded_succession_member(SysMLv2GraphicalParser::Guarded_succession_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAction_usage(SysMLv2GraphicalParser::Action_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAction_usage_declaration(SysMLv2GraphicalParser::Action_usage_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPerform_action_usage(SysMLv2GraphicalParser::Perform_action_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPerform_action_usage_declaration(SysMLv2GraphicalParser::Perform_action_usage_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAction_node(SysMLv2GraphicalParser::Action_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAction_node_usage_declaration(SysMLv2GraphicalParser::Action_node_usage_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAction_node_prefix(SysMLv2GraphicalParser::Action_node_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitControl_node(SysMLv2GraphicalParser::Control_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitControl_node_prefix(SysMLv2GraphicalParser::Control_node_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMerge_node(SysMLv2GraphicalParser::Merge_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDecision_node(SysMLv2GraphicalParser::Decision_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitJoin_node(SysMLv2GraphicalParser::Join_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFork_node(SysMLv2GraphicalParser::Fork_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAccept_node(SysMLv2GraphicalParser::Accept_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAccept_node_declaration(SysMLv2GraphicalParser::Accept_node_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAccept_parameter_part(SysMLv2GraphicalParser::Accept_parameter_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPayload_parameter_member(SysMLv2GraphicalParser::Payload_parameter_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPayload_parameter(SysMLv2GraphicalParser::Payload_parameterContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTrigger_value_part(SysMLv2GraphicalParser::Trigger_value_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTrigger_expression(SysMLv2GraphicalParser::Trigger_expressionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSend_node(SysMLv2GraphicalParser::Send_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSend_node_declaration(SysMLv2GraphicalParser::Send_node_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSender_receiver_part(SysMLv2GraphicalParser::Sender_receiver_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNode_parameter_member(SysMLv2GraphicalParser::Node_parameter_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNode_parameter(SysMLv2GraphicalParser::Node_parameterContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_binding(SysMLv2GraphicalParser::Feature_bindingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAssignment_node(SysMLv2GraphicalParser::Assignment_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAssignment_node_declaration(SysMLv2GraphicalParser::Assignment_node_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAssignment_target_member(SysMLv2GraphicalParser::Assignment_target_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAssignment_target_parameter(SysMLv2GraphicalParser::Assignment_target_parameterContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAssignment_target_binding(SysMLv2GraphicalParser::Assignment_target_bindingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_chain_member(SysMLv2GraphicalParser::Feature_chain_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_feature_chain_member(SysMLv2GraphicalParser::Owned_feature_chain_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitExpression_body(SysMLv2GraphicalParser::Expression_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTerminate_node(SysMLv2GraphicalParser::Terminate_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitIf_node(SysMLv2GraphicalParser::If_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitExpression_parameter_member(SysMLv2GraphicalParser::Expression_parameter_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAction_body_parameter_member(SysMLv2GraphicalParser::Action_body_parameter_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAction_body_parameter(SysMLv2GraphicalParser::Action_body_parameterContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitIf_node_parameter_member(SysMLv2GraphicalParser::If_node_parameter_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitWhile_loop_node(SysMLv2GraphicalParser::While_loop_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFor_loop_node(SysMLv2GraphicalParser::For_loop_nodeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFor_variable_declaration_member(SysMLv2GraphicalParser::For_variable_declaration_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFor_variable_declaration(SysMLv2GraphicalParser::For_variable_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAction_target_succession(SysMLv2GraphicalParser::Action_target_successionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTarget_succession(SysMLv2GraphicalParser::Target_successionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitGuarded_target_succession(SysMLv2GraphicalParser::Guarded_target_successionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDefault_target_succession(SysMLv2GraphicalParser::Default_target_successionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitGuarded_succession(SysMLv2GraphicalParser::Guarded_successionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitState_definition(SysMLv2GraphicalParser::State_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitState_def_body(SysMLv2GraphicalParser::State_def_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitState_body_item(SysMLv2GraphicalParser::State_body_itemContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEntry_action_member(SysMLv2GraphicalParser::Entry_action_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDo_action_member(SysMLv2GraphicalParser::Do_action_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitExit_action_member(SysMLv2GraphicalParser::Exit_action_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEntry_transition_member(SysMLv2GraphicalParser::Entry_transition_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitState_action_usage(SysMLv2GraphicalParser::State_action_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEmpty_action_usage(SysMLv2GraphicalParser::Empty_action_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitState_perform_action_uage(SysMLv2GraphicalParser::State_perform_action_uageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitState_accept_action_usage(SysMLv2GraphicalParser::State_accept_action_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitState_send_action_usage(SysMLv2GraphicalParser::State_send_action_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitState_assignment_action_usage(SysMLv2GraphicalParser::State_assignment_action_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTransition_usage_member(SysMLv2GraphicalParser::Transition_usage_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTarget_transition_usage_member(SysMLv2GraphicalParser::Target_transition_usage_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitState_usage(SysMLv2GraphicalParser::State_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitState_usage_body(SysMLv2GraphicalParser::State_usage_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitExhibit_state_usage(SysMLv2GraphicalParser::Exhibit_state_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTransition_usage(SysMLv2GraphicalParser::Transition_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTarget_transition_usage(SysMLv2GraphicalParser::Target_transition_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTrigger_action_member(SysMLv2GraphicalParser::Trigger_action_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTrigger_action(SysMLv2GraphicalParser::Trigger_actionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitGuard_expression_member(SysMLv2GraphicalParser::Guard_expression_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEffect_behavior_member(SysMLv2GraphicalParser::Effect_behavior_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEffect_behavior_usage(SysMLv2GraphicalParser::Effect_behavior_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTransition_perform_action_usage(SysMLv2GraphicalParser::Transition_perform_action_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTransition_accept_action_usage(SysMLv2GraphicalParser::Transition_accept_action_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTransition_send_action_usage(SysMLv2GraphicalParser::Transition_send_action_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTransition_assignment_action_usage(SysMLv2GraphicalParser::Transition_assignment_action_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTransition_succession_member(SysMLv2GraphicalParser::Transition_succession_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTransition_succession(SysMLv2GraphicalParser::Transition_successionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCalculation_definition(SysMLv2GraphicalParser::Calculation_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCalculation_usage(SysMLv2GraphicalParser::Calculation_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCalculation_body(SysMLv2GraphicalParser::Calculation_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCalculation_body_part(SysMLv2GraphicalParser::Calculation_body_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCalculation_body_item(SysMLv2GraphicalParser::Calculation_body_itemContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitReturn_parameter_member(SysMLv2GraphicalParser::Return_parameter_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitResult_expression_member(SysMLv2GraphicalParser::Result_expression_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConstraint_definition(SysMLv2GraphicalParser::Constraint_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConstraint_usage(SysMLv2GraphicalParser::Constraint_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAssert_constriant_usage(SysMLv2GraphicalParser::Assert_constriant_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConstraint_usage_declaration(SysMLv2GraphicalParser::Constraint_usage_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRequirement_definition(SysMLv2GraphicalParser::Requirement_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRequirement_body(SysMLv2GraphicalParser::Requirement_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRequirement_body_item(SysMLv2GraphicalParser::Requirement_body_itemContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSubject_member(SysMLv2GraphicalParser::Subject_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSubject_usage(SysMLv2GraphicalParser::Subject_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRequirement_constraint_member(SysMLv2GraphicalParser::Requirement_constraint_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRequriement_kind(SysMLv2GraphicalParser::Requriement_kindContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRequirement_constraint_usage(SysMLv2GraphicalParser::Requirement_constraint_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFramed_concern_member(SysMLv2GraphicalParser::Framed_concern_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFramed_concern_usage(SysMLv2GraphicalParser::Framed_concern_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitActor_member(SysMLv2GraphicalParser::Actor_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitActor_usage(SysMLv2GraphicalParser::Actor_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitStakeholder_member(SysMLv2GraphicalParser::Stakeholder_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitStakeholder_usage(SysMLv2GraphicalParser::Stakeholder_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRequirement_usage(SysMLv2GraphicalParser::Requirement_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSatisfy_requirement_usage(SysMLv2GraphicalParser::Satisfy_requirement_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSatisfaction_subject_member(SysMLv2GraphicalParser::Satisfaction_subject_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSatisfaction_parameter(SysMLv2GraphicalParser::Satisfaction_parameterContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSatisfaction_feature_value(SysMLv2GraphicalParser::Satisfaction_feature_valueContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSatisfaction_reference_expression(SysMLv2GraphicalParser::Satisfaction_reference_expressionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConcern_definition(SysMLv2GraphicalParser::Concern_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConcern_usage(SysMLv2GraphicalParser::Concern_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCase_definition(SysMLv2GraphicalParser::Case_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCase_usage(SysMLv2GraphicalParser::Case_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCase_body(SysMLv2GraphicalParser::Case_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCase_body_item(SysMLv2GraphicalParser::Case_body_itemContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitObjective_member(SysMLv2GraphicalParser::Objective_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitObjective_requirement_usage(SysMLv2GraphicalParser::Objective_requirement_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAnalysis_case_definition(SysMLv2GraphicalParser::Analysis_case_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAnalysis_case_usage(SysMLv2GraphicalParser::Analysis_case_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitVerification_case_definition(SysMLv2GraphicalParser::Verification_case_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitVerification_case_usage(SysMLv2GraphicalParser::Verification_case_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRequirement_verification_member(SysMLv2GraphicalParser::Requirement_verification_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRequirement_verification_usage(SysMLv2GraphicalParser::Requirement_verification_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUse_case_definition(SysMLv2GraphicalParser::Use_case_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUse_case_usage(SysMLv2GraphicalParser::Use_case_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInclude_use_case_usage(SysMLv2GraphicalParser::Include_use_case_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitView_definition(SysMLv2GraphicalParser::View_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitView_definition_body(SysMLv2GraphicalParser::View_definition_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitView_definition_body_item(SysMLv2GraphicalParser::View_definition_body_itemContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitView_rendering_member(SysMLv2GraphicalParser::View_rendering_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitView_rendering_usage(SysMLv2GraphicalParser::View_rendering_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitView_usage(SysMLv2GraphicalParser::View_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitView_body(SysMLv2GraphicalParser::View_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitView_body_item(SysMLv2GraphicalParser::View_body_itemContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitExpose(SysMLv2GraphicalParser::ExposeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMembership_expose(SysMLv2GraphicalParser::Membership_exposeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNamespace_expose(SysMLv2GraphicalParser::Namespace_exposeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitViewpoint_definition(SysMLv2GraphicalParser::Viewpoint_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitViewpoint_usage(SysMLv2GraphicalParser::Viewpoint_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRendering_definition(SysMLv2GraphicalParser::Rendering_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRendering_usage(SysMLv2GraphicalParser::Rendering_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMetadata_definition(SysMLv2GraphicalParser::Metadata_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPrefix_metadata_annotation(SysMLv2GraphicalParser::Prefix_metadata_annotationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPrefix_metadata_member(SysMLv2GraphicalParser::Prefix_metadata_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPrefix_metadata_usage(SysMLv2GraphicalParser::Prefix_metadata_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMetadata_usage(SysMLv2GraphicalParser::Metadata_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMetadata_usage_declaration(SysMLv2GraphicalParser::Metadata_usage_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMetadata_body(SysMLv2GraphicalParser::Metadata_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMetadata_body_usage_member(SysMLv2GraphicalParser::Metadata_body_usage_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMetadata_body_usage(SysMLv2GraphicalParser::Metadata_body_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitExtended_definition(SysMLv2GraphicalParser::Extended_definitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitExtended_usage(SysMLv2GraphicalParser::Extended_usageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDefined_by(SysMLv2GraphicalParser::Defined_byContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitElements(SysMLv2GraphicalParser::ElementsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRelationship_owned_elements(SysMLv2GraphicalParser::Relationship_owned_elementsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRelationship_owned_element(SysMLv2GraphicalParser::Relationship_owned_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_related_element(SysMLv2GraphicalParser::Owned_related_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNamespace(SysMLv2GraphicalParser::NamespaceContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNamespace_declaration(SysMLv2GraphicalParser::Namespace_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNamespace_body(SysMLv2GraphicalParser::Namespace_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNamespace_body_elements(SysMLv2GraphicalParser::Namespace_body_elementsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNamespace_body_element(SysMLv2GraphicalParser::Namespace_body_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMember_prefix(SysMLv2GraphicalParser::Member_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitVisibility_indicator(SysMLv2GraphicalParser::Visibility_indicatorContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNamespace_member(SysMLv2GraphicalParser::Namespace_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNon_feature_member(SysMLv2GraphicalParser::Non_feature_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNamespace_feature_member(SysMLv2GraphicalParser::Namespace_feature_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNamespace_import(SysMLv2GraphicalParser::Namespace_importContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitImport_declaration(SysMLv2GraphicalParser::Import_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMembership_import(SysMLv2GraphicalParser::Membership_importContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFilter_package(SysMLv2GraphicalParser::Filter_packageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFilter_package_member(SysMLv2GraphicalParser::Filter_package_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitElement(SysMLv2GraphicalParser::ElementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNon_feature_element(SysMLv2GraphicalParser::Non_feature_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_element(SysMLv2GraphicalParser::Feature_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAdditional_options(SysMLv2GraphicalParser::Additional_optionsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitType(SysMLv2GraphicalParser::TypeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitType_prefix(SysMLv2GraphicalParser::Type_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitType_declaration(SysMLv2GraphicalParser::Type_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSpecialization_part(SysMLv2GraphicalParser::Specialization_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConjugation_part(SysMLv2GraphicalParser::Conjugation_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitType_relationship_part(SysMLv2GraphicalParser::Type_relationship_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDisjoining_part(SysMLv2GraphicalParser::Disjoining_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUnioning_part(SysMLv2GraphicalParser::Unioning_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitIntersecting_part(SysMLv2GraphicalParser::Intersecting_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDifferencing_part(SysMLv2GraphicalParser::Differencing_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitType_body(SysMLv2GraphicalParser::Type_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitType_body_elements(SysMLv2GraphicalParser::Type_body_elementsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitType_body_element(SysMLv2GraphicalParser::Type_body_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSpecialization(SysMLv2GraphicalParser::SpecializationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_specialization(SysMLv2GraphicalParser::Owned_specializationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSpecific_type(SysMLv2GraphicalParser::Specific_typeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitGeneral_type(SysMLv2GraphicalParser::General_typeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConjunction(SysMLv2GraphicalParser::ConjunctionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_conjugation(SysMLv2GraphicalParser::Owned_conjugationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDisjoining(SysMLv2GraphicalParser::DisjoiningContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_disjoining(SysMLv2GraphicalParser::Owned_disjoiningContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUnioning(SysMLv2GraphicalParser::UnioningContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitIntersecting(SysMLv2GraphicalParser::IntersectingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDifferencing(SysMLv2GraphicalParser::DifferencingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_member(SysMLv2GraphicalParser::Feature_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitType_feature_member(SysMLv2GraphicalParser::Type_feature_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_feature_member(SysMLv2GraphicalParser::Owned_feature_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitClassifier(SysMLv2GraphicalParser::ClassifierContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitClassifier_declaration(SysMLv2GraphicalParser::Classifier_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSuperclassing_part(SysMLv2GraphicalParser::Superclassing_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSubclassification(SysMLv2GraphicalParser::SubclassificationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_subclassification(SysMLv2GraphicalParser::Owned_subclassificationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature(SysMLv2GraphicalParser::FeatureContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAnonymous_feature(SysMLv2GraphicalParser::Anonymous_featureContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_prefix(SysMLv2GraphicalParser::Feature_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEnd_feature_prefix(SysMLv2GraphicalParser::End_feature_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBasic_feature_prefix(SysMLv2GraphicalParser::Basic_feature_prefixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_declaration(SysMLv2GraphicalParser::Feature_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_relationship_part(SysMLv2GraphicalParser::Feature_relationship_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitChaining_part(SysMLv2GraphicalParser::Chaining_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInverting_part(SysMLv2GraphicalParser::Inverting_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitType_featuring_part(SysMLv2GraphicalParser::Type_featuring_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_specialization_part(SysMLv2GraphicalParser::Feature_specialization_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMultiplicity_modifier(SysMLv2GraphicalParser::Multiplicity_modifierContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_specialization(SysMLv2GraphicalParser::Feature_specializationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSubsettings(SysMLv2GraphicalParser::SubsettingsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSubsets(SysMLv2GraphicalParser::SubsetsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitReferences(SysMLv2GraphicalParser::ReferencesContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCrosses(SysMLv2GraphicalParser::CrossesContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRedefinitions(SysMLv2GraphicalParser::RedefinitionsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRedefines(SysMLv2GraphicalParser::RedefinesContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_typing(SysMLv2GraphicalParser::Feature_typingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_feature_typing(SysMLv2GraphicalParser::Owned_feature_typingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSubsetting(SysMLv2GraphicalParser::SubsettingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_subsetting(SysMLv2GraphicalParser::Owned_subsettingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_reference_subsetting(SysMLv2GraphicalParser::Owned_reference_subsettingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_cross_subsetting(SysMLv2GraphicalParser::Owned_cross_subsettingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRedefinition(SysMLv2GraphicalParser::RedefinitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_redefinition(SysMLv2GraphicalParser::Owned_redefinitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_feature_chain(SysMLv2GraphicalParser::Owned_feature_chainContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_chain(SysMLv2GraphicalParser::Feature_chainContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_feature_chaining(SysMLv2GraphicalParser::Owned_feature_chainingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_inverting(SysMLv2GraphicalParser::Feature_invertingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_feature_inverting(SysMLv2GraphicalParser::Owned_feature_invertingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitType_featuring(SysMLv2GraphicalParser::Type_featuringContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_type_featuring(SysMLv2GraphicalParser::Owned_type_featuringContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitData_type(SysMLv2GraphicalParser::Data_typeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitClass(SysMLv2GraphicalParser::ClassContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitStructure(SysMLv2GraphicalParser::StructureContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAssociation(SysMLv2GraphicalParser::AssociationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAssociation_structure(SysMLv2GraphicalParser::Association_structureContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConnector(SysMLv2GraphicalParser::ConnectorContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConnector_declaration(SysMLv2GraphicalParser::Connector_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBinary_connector_declaration(SysMLv2GraphicalParser::Binary_connector_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNary_connector_declaration(SysMLv2GraphicalParser::Nary_connector_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBinding_connector(SysMLv2GraphicalParser::Binding_connectorContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBinding_connector_declaration(SysMLv2GraphicalParser::Binding_connector_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSuccession(SysMLv2GraphicalParser::SuccessionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSuccession_declaration(SysMLv2GraphicalParser::Succession_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBehavior(SysMLv2GraphicalParser::BehaviorContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitStep(SysMLv2GraphicalParser::StepContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFunction(SysMLv2GraphicalParser::FunctionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFunction_body(SysMLv2GraphicalParser::Function_bodyContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFunction_body_part(SysMLv2GraphicalParser::Function_body_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitReturn_feature_member(SysMLv2GraphicalParser::Return_feature_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitExpression(SysMLv2GraphicalParser::ExpressionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPredicate(SysMLv2GraphicalParser::PredicateContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBoolean_expression(SysMLv2GraphicalParser::Boolean_expressionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInvariant(SysMLv2GraphicalParser::InvariantContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_expression_reference_member(SysMLv2GraphicalParser::Owned_expression_reference_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_expression_reference(SysMLv2GraphicalParser::Owned_expression_referenceContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_expression_member(SysMLv2GraphicalParser::Owned_expression_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSelectExpr(SysMLv2GraphicalParser::SelectExprContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCollectExpr(SysMLv2GraphicalParser::CollectExprContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBinaryExpr(SysMLv2GraphicalParser::BinaryExprContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitExtentExpr(SysMLv2GraphicalParser::ExtentExprContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConditionalExpr(SysMLv2GraphicalParser::ConditionalExprContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUnaryExpr(SysMLv2GraphicalParser::UnaryExprContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitIndexExpr(SysMLv2GraphicalParser::IndexExprContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBaseExpr(SysMLv2GraphicalParser::BaseExprContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeatureChainExpr(SysMLv2GraphicalParser::FeatureChainExprContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBracketExpr(SysMLv2GraphicalParser::BracketExprContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMetaclassificationExpr(SysMLv2GraphicalParser::MetaclassificationExprContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitClassificationExpr(SysMLv2GraphicalParser::ClassificationExprContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSequenceExpr(SysMLv2GraphicalParser::SequenceExprContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFunctionOperationExpr(SysMLv2GraphicalParser::FunctionOperationExprContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFunction_operation_arguments(SysMLv2GraphicalParser::Function_operation_argumentsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitType_reference_member(SysMLv2GraphicalParser::Type_reference_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitType_result_member(SysMLv2GraphicalParser::Type_result_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitType_reference(SysMLv2GraphicalParser::Type_referenceContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitReference_typing(SysMLv2GraphicalParser::Reference_typingContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSequence_expression(SysMLv2GraphicalParser::Sequence_expressionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSequence_expression_list(SysMLv2GraphicalParser::Sequence_expression_listContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSequence_expression_list_member(SysMLv2GraphicalParser::Sequence_expression_list_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFunction_reference(SysMLv2GraphicalParser::Function_referenceContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBase_expression(SysMLv2GraphicalParser::Base_expressionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNull_expression(SysMLv2GraphicalParser::Null_expressionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_reference_expression(SysMLv2GraphicalParser::Feature_reference_expressionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_reference_member(SysMLv2GraphicalParser::Feature_reference_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_reference(SysMLv2GraphicalParser::Feature_referenceContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMetadata_access_expression(SysMLv2GraphicalParser::Metadata_access_expressionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInvocation_expression(SysMLv2GraphicalParser::Invocation_expressionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInternal_invocation_expression(SysMLv2GraphicalParser::Internal_invocation_expressionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConstructor_expression(SysMLv2GraphicalParser::Constructor_expressionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitArgument_list(SysMLv2GraphicalParser::Argument_listContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPositional_argument_list(SysMLv2GraphicalParser::Positional_argument_listContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNamed_argument_list(SysMLv2GraphicalParser::Named_argument_listContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNamed_argument_member(SysMLv2GraphicalParser::Named_argument_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNamed_argument(SysMLv2GraphicalParser::Named_argumentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitParameter_redefinition(SysMLv2GraphicalParser::Parameter_redefinitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBody_expression(SysMLv2GraphicalParser::Body_expressionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitExpression_body_member(SysMLv2GraphicalParser::Expression_body_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitLiteral_expression(SysMLv2GraphicalParser::Literal_expressionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitLiteral_boolean(SysMLv2GraphicalParser::Literal_booleanContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBoolean_value(SysMLv2GraphicalParser::Boolean_valueContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitLiteral_string(SysMLv2GraphicalParser::Literal_stringContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitLiteral_integer(SysMLv2GraphicalParser::Literal_integerContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitLiteral_real(SysMLv2GraphicalParser::Literal_realContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitReal_value(SysMLv2GraphicalParser::Real_valueContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitLiteral_infinity(SysMLv2GraphicalParser::Literal_infinityContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInteraction(SysMLv2GraphicalParser::InteractionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem_flow(SysMLv2GraphicalParser::Item_flowContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSuccession_item_flow(SysMLv2GraphicalParser::Succession_item_flowContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem_flow_declaration(SysMLv2GraphicalParser::Item_flow_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem_feature_member(SysMLv2GraphicalParser::Item_feature_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem_feature(SysMLv2GraphicalParser::Item_featureContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem_feature_specialization_part(SysMLv2GraphicalParser::Item_feature_specialization_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem_flow_end_member(SysMLv2GraphicalParser::Item_flow_end_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem_flow_end(SysMLv2GraphicalParser::Item_flow_endContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem_flow_feature_member(SysMLv2GraphicalParser::Item_flow_feature_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem_flow_feature(SysMLv2GraphicalParser::Item_flow_featureContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitItem_flow_redefinition(SysMLv2GraphicalParser::Item_flow_redefinitionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitValue_part(SysMLv2GraphicalParser::Value_partContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_value(SysMLv2GraphicalParser::Feature_valueContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFeature_assignment(SysMLv2GraphicalParser::Feature_assignmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMultiplicity(SysMLv2GraphicalParser::MultiplicityContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMultiplicity_subset(SysMLv2GraphicalParser::Multiplicity_subsetContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOwned_multiplicity_range(SysMLv2GraphicalParser::Owned_multiplicity_rangeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMultiplicity_bounds(SysMLv2GraphicalParser::Multiplicity_boundsContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMultiplicity_expression_member(SysMLv2GraphicalParser::Multiplicity_expression_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInternal_multiplicity_expression_member(SysMLv2GraphicalParser::Internal_multiplicity_expression_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPrefix_metadata_feature(SysMLv2GraphicalParser::Prefix_metadata_featureContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMetadata_feature(SysMLv2GraphicalParser::Metadata_featureContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMetadata_feature_declaration(SysMLv2GraphicalParser::Metadata_feature_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMetadata_body_element(SysMLv2GraphicalParser::Metadata_body_elementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMetadata_body_feature_member(SysMLv2GraphicalParser::Metadata_body_feature_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMetadata_body_feature(SysMLv2GraphicalParser::Metadata_body_featureContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitLibrary_package(SysMLv2GraphicalParser::Library_packageContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPackage_declaration(SysMLv2GraphicalParser::Package_declarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitElement_filter_member(SysMLv2GraphicalParser::Element_filter_memberContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMeta_assignment(SysMLv2GraphicalParser::Meta_assignmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTyped_by_operator(SysMLv2GraphicalParser::Typed_by_operatorContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSpecializes_operator(SysMLv2GraphicalParser::Specializes_operatorContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSubsets_operator(SysMLv2GraphicalParser::Subsets_operatorContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitReferences_operator(SysMLv2GraphicalParser::References_operatorContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRedefines_operator(SysMLv2GraphicalParser::Redefines_operatorContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConjugates_operator(SysMLv2GraphicalParser::Conjugates_operatorContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCrosses_operator(SysMLv2GraphicalParser::Crosses_operatorContext *ctx) override {
    return visitChildren(ctx);
  }


};

