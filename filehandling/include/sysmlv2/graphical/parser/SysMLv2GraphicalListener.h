
    #include <sysmlv2/sysmlv2file_global.h>


    #include <sysmlv2/sysmlv2file_global.h>


    #include <sysmlv2/sysmlv2file_global.h>


// Generated from filehandling/resources/grammars/SysMLv2Graphical.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"
#include <sysmlv2/graphical/parser/SysMLv2GraphicalParser.h>


/**
 * This interface defines an abstract listener for a parse tree produced by SysMLv2GraphicalParser.
 */
class SYSMLV2FILE_EXPORT SysMLv2GraphicalListener : public antlr4::tree::ParseTreeListener {
public:

  virtual void enterDiagram_file(SysMLv2GraphicalParser::Diagram_fileContext *ctx) = 0;
  virtual void exitDiagram_file(SysMLv2GraphicalParser::Diagram_fileContext *ctx) = 0;

  virtual void enterDiagram(SysMLv2GraphicalParser::DiagramContext *ctx) = 0;
  virtual void exitDiagram(SysMLv2GraphicalParser::DiagramContext *ctx) = 0;

  virtual void enterElement_id(SysMLv2GraphicalParser::Element_idContext *ctx) = 0;
  virtual void exitElement_id(SysMLv2GraphicalParser::Element_idContext *ctx) = 0;

  virtual void enterLayout_info(SysMLv2GraphicalParser::Layout_infoContext *ctx) = 0;
  virtual void exitLayout_info(SysMLv2GraphicalParser::Layout_infoContext *ctx) = 0;

  virtual void enterLayout_value(SysMLv2GraphicalParser::Layout_valueContext *ctx) = 0;
  virtual void exitLayout_value(SysMLv2GraphicalParser::Layout_valueContext *ctx) = 0;

  virtual void enterEdge_ends(SysMLv2GraphicalParser::Edge_endsContext *ctx) = 0;
  virtual void exitEdge_ends(SysMLv2GraphicalParser::Edge_endsContext *ctx) = 0;

  virtual void enterEdge_end(SysMLv2GraphicalParser::Edge_endContext *ctx) = 0;
  virtual void exitEdge_end(SysMLv2GraphicalParser::Edge_endContext *ctx) = 0;

  virtual void enterElement_graphical(SysMLv2GraphicalParser::Element_graphicalContext *ctx) = 0;
  virtual void exitElement_graphical(SysMLv2GraphicalParser::Element_graphicalContext *ctx) = 0;

  virtual void enterCompartment(SysMLv2GraphicalParser::CompartmentContext *ctx) = 0;
  virtual void exitCompartment(SysMLv2GraphicalParser::CompartmentContext *ctx) = 0;

  virtual void enterGeneral_compartment(SysMLv2GraphicalParser::General_compartmentContext *ctx) = 0;
  virtual void exitGeneral_compartment(SysMLv2GraphicalParser::General_compartmentContext *ctx) = 0;

  virtual void enterGeneral_view(SysMLv2GraphicalParser::General_viewContext *ctx) = 0;
  virtual void exitGeneral_view(SysMLv2GraphicalParser::General_viewContext *ctx) = 0;

  virtual void enterEllipsis_at_lower_left_corner(SysMLv2GraphicalParser::Ellipsis_at_lower_left_cornerContext *ctx) = 0;
  virtual void exitEllipsis_at_lower_left_corner(SysMLv2GraphicalParser::Ellipsis_at_lower_left_cornerContext *ctx) = 0;

  virtual void enterGeneral_element(SysMLv2GraphicalParser::General_elementContext *ctx) = 0;
  virtual void exitGeneral_element(SysMLv2GraphicalParser::General_elementContext *ctx) = 0;

  virtual void enterElement_node(SysMLv2GraphicalParser::Element_nodeContext *ctx) = 0;
  virtual void exitElement_node(SysMLv2GraphicalParser::Element_nodeContext *ctx) = 0;

  virtual void enterRel_name(SysMLv2GraphicalParser::Rel_nameContext *ctx) = 0;
  virtual void exitRel_name(SysMLv2GraphicalParser::Rel_nameContext *ctx) = 0;

  virtual void enterDependencies_and_annotations_element(SysMLv2GraphicalParser::Dependencies_and_annotations_elementContext *ctx) = 0;
  virtual void exitDependencies_and_annotations_element(SysMLv2GraphicalParser::Dependencies_and_annotations_elementContext *ctx) = 0;

  virtual void enterDependencies_element(SysMLv2GraphicalParser::Dependencies_elementContext *ctx) = 0;
  virtual void exitDependencies_element(SysMLv2GraphicalParser::Dependencies_elementContext *ctx) = 0;

  virtual void enterBinary_dependency(SysMLv2GraphicalParser::Binary_dependencyContext *ctx) = 0;
  virtual void exitBinary_dependency(SysMLv2GraphicalParser::Binary_dependencyContext *ctx) = 0;

  virtual void enterN_ary_dependency(SysMLv2GraphicalParser::N_ary_dependencyContext *ctx) = 0;
  virtual void exitN_ary_dependency(SysMLv2GraphicalParser::N_ary_dependencyContext *ctx) = 0;

  virtual void enterN_ary_dependency_client_or_supplier_link(SysMLv2GraphicalParser::N_ary_dependency_client_or_supplier_linkContext *ctx) = 0;
  virtual void exitN_ary_dependency_client_or_supplier_link(SysMLv2GraphicalParser::N_ary_dependency_client_or_supplier_linkContext *ctx) = 0;

  virtual void enterN_ary_association_dot(SysMLv2GraphicalParser::N_ary_association_dotContext *ctx) = 0;
  virtual void exitN_ary_association_dot(SysMLv2GraphicalParser::N_ary_association_dotContext *ctx) = 0;

  virtual void enterN_ary_dependency_client_link(SysMLv2GraphicalParser::N_ary_dependency_client_linkContext *ctx) = 0;
  virtual void exitN_ary_dependency_client_link(SysMLv2GraphicalParser::N_ary_dependency_client_linkContext *ctx) = 0;

  virtual void enterN_ary_dependency_supplier_link(SysMLv2GraphicalParser::N_ary_dependency_supplier_linkContext *ctx) = 0;
  virtual void exitN_ary_dependency_supplier_link(SysMLv2GraphicalParser::N_ary_dependency_supplier_linkContext *ctx) = 0;

  virtual void enterAnnotation_node(SysMLv2GraphicalParser::Annotation_nodeContext *ctx) = 0;
  virtual void exitAnnotation_node(SysMLv2GraphicalParser::Annotation_nodeContext *ctx) = 0;

  virtual void enterText_block(SysMLv2GraphicalParser::Text_blockContext *ctx) = 0;
  virtual void exitText_block(SysMLv2GraphicalParser::Text_blockContext *ctx) = 0;

  virtual void enterComment_node(SysMLv2GraphicalParser::Comment_nodeContext *ctx) = 0;
  virtual void exitComment_node(SysMLv2GraphicalParser::Comment_nodeContext *ctx) = 0;

  virtual void enterComment_without_keyword(SysMLv2GraphicalParser::Comment_without_keywordContext *ctx) = 0;
  virtual void exitComment_without_keyword(SysMLv2GraphicalParser::Comment_without_keywordContext *ctx) = 0;

  virtual void enterComment_with_keyword(SysMLv2GraphicalParser::Comment_with_keywordContext *ctx) = 0;
  virtual void exitComment_with_keyword(SysMLv2GraphicalParser::Comment_with_keywordContext *ctx) = 0;

  virtual void enterDocumentation_node(SysMLv2GraphicalParser::Documentation_nodeContext *ctx) = 0;
  virtual void exitDocumentation_node(SysMLv2GraphicalParser::Documentation_nodeContext *ctx) = 0;

  virtual void enterDocumentation_compartment(SysMLv2GraphicalParser::Documentation_compartmentContext *ctx) = 0;
  virtual void exitDocumentation_compartment(SysMLv2GraphicalParser::Documentation_compartmentContext *ctx) = 0;

  virtual void enterTextual_representation_node(SysMLv2GraphicalParser::Textual_representation_nodeContext *ctx) = 0;
  virtual void exitTextual_representation_node(SysMLv2GraphicalParser::Textual_representation_nodeContext *ctx) = 0;

  virtual void enterLanguage_string(SysMLv2GraphicalParser::Language_stringContext *ctx) = 0;
  virtual void exitLanguage_string(SysMLv2GraphicalParser::Language_stringContext *ctx) = 0;

  virtual void enterAnnotation_link(SysMLv2GraphicalParser::Annotation_linkContext *ctx) = 0;
  virtual void exitAnnotation_link(SysMLv2GraphicalParser::Annotation_linkContext *ctx) = 0;

  virtual void enterAnnotated_element(SysMLv2GraphicalParser::Annotated_elementContext *ctx) = 0;
  virtual void exitAnnotated_element(SysMLv2GraphicalParser::Annotated_elementContext *ctx) = 0;

  virtual void enterGeneral_node(SysMLv2GraphicalParser::General_nodeContext *ctx) = 0;
  virtual void exitGeneral_node(SysMLv2GraphicalParser::General_nodeContext *ctx) = 0;

  virtual void enterNamespace_node(SysMLv2GraphicalParser::Namespace_nodeContext *ctx) = 0;
  virtual void exitNamespace_node(SysMLv2GraphicalParser::Namespace_nodeContext *ctx) = 0;

  virtual void enterPackage_node(SysMLv2GraphicalParser::Package_nodeContext *ctx) = 0;
  virtual void exitPackage_node(SysMLv2GraphicalParser::Package_nodeContext *ctx) = 0;

  virtual void enterPackage_with_name_inside(SysMLv2GraphicalParser::Package_with_name_insideContext *ctx) = 0;
  virtual void exitPackage_with_name_inside(SysMLv2GraphicalParser::Package_with_name_insideContext *ctx) = 0;

  virtual void enterPackage_with_name_in_tab(SysMLv2GraphicalParser::Package_with_name_in_tabContext *ctx) = 0;
  virtual void exitPackage_with_name_in_tab(SysMLv2GraphicalParser::Package_with_name_in_tabContext *ctx) = 0;

  virtual void enterImported_package_with_name_inside(SysMLv2GraphicalParser::Imported_package_with_name_insideContext *ctx) = 0;
  virtual void exitImported_package_with_name_inside(SysMLv2GraphicalParser::Imported_package_with_name_insideContext *ctx) = 0;

  virtual void enterImported_package_with_name_in_tab(SysMLv2GraphicalParser::Imported_package_with_name_in_tabContext *ctx) = 0;
  virtual void exitImported_package_with_name_in_tab(SysMLv2GraphicalParser::Imported_package_with_name_in_tabContext *ctx) = 0;

  virtual void enterPackage_compartment(SysMLv2GraphicalParser::Package_compartmentContext *ctx) = 0;
  virtual void exitPackage_compartment(SysMLv2GraphicalParser::Package_compartmentContext *ctx) = 0;

  virtual void enterPackages_compartment(SysMLv2GraphicalParser::Packages_compartmentContext *ctx) = 0;
  virtual void exitPackages_compartment(SysMLv2GraphicalParser::Packages_compartmentContext *ctx) = 0;

  virtual void enterPackages_compartment_contents(SysMLv2GraphicalParser::Packages_compartment_contentsContext *ctx) = 0;
  virtual void exitPackages_compartment_contents(SysMLv2GraphicalParser::Packages_compartment_contentsContext *ctx) = 0;

  virtual void enterPackages_compartment_element(SysMLv2GraphicalParser::Packages_compartment_elementContext *ctx) = 0;
  virtual void exitPackages_compartment_element(SysMLv2GraphicalParser::Packages_compartment_elementContext *ctx) = 0;

  virtual void enterMembers_compartment(SysMLv2GraphicalParser::Members_compartmentContext *ctx) = 0;
  virtual void exitMembers_compartment(SysMLv2GraphicalParser::Members_compartmentContext *ctx) = 0;

  virtual void enterMembers_compartment_contents(SysMLv2GraphicalParser::Members_compartment_contentsContext *ctx) = 0;
  virtual void exitMembers_compartment_contents(SysMLv2GraphicalParser::Members_compartment_contentsContext *ctx) = 0;

  virtual void enterMembers_compartment_element(SysMLv2GraphicalParser::Members_compartment_elementContext *ctx) = 0;
  virtual void exitMembers_compartment_element(SysMLv2GraphicalParser::Members_compartment_elementContext *ctx) = 0;

  virtual void enterRelationships_compartment(SysMLv2GraphicalParser::Relationships_compartmentContext *ctx) = 0;
  virtual void exitRelationships_compartment(SysMLv2GraphicalParser::Relationships_compartmentContext *ctx) = 0;

  virtual void enterRelationships_compartment_contents(SysMLv2GraphicalParser::Relationships_compartment_contentsContext *ctx) = 0;
  virtual void exitRelationships_compartment_contents(SysMLv2GraphicalParser::Relationships_compartment_contentsContext *ctx) = 0;

  virtual void enterRelationships_compartment_element(SysMLv2GraphicalParser::Relationships_compartment_elementContext *ctx) = 0;
  virtual void exitRelationships_compartment_element(SysMLv2GraphicalParser::Relationships_compartment_elementContext *ctx) = 0;

  virtual void enterRelationship_name(SysMLv2GraphicalParser::Relationship_nameContext *ctx) = 0;
  virtual void exitRelationship_name(SysMLv2GraphicalParser::Relationship_nameContext *ctx) = 0;

  virtual void enterGeneral_relationship(SysMLv2GraphicalParser::General_relationshipContext *ctx) = 0;
  virtual void exitGeneral_relationship(SysMLv2GraphicalParser::General_relationshipContext *ctx) = 0;

  virtual void enterImport_graphical(SysMLv2GraphicalParser::Import_graphicalContext *ctx) = 0;
  virtual void exitImport_graphical(SysMLv2GraphicalParser::Import_graphicalContext *ctx) = 0;

  virtual void enterTop_level_import(SysMLv2GraphicalParser::Top_level_importContext *ctx) = 0;
  virtual void exitTop_level_import(SysMLv2GraphicalParser::Top_level_importContext *ctx) = 0;

  virtual void enterRecursive_import(SysMLv2GraphicalParser::Recursive_importContext *ctx) = 0;
  virtual void exitRecursive_import(SysMLv2GraphicalParser::Recursive_importContext *ctx) = 0;

  virtual void enterOwned_membership(SysMLv2GraphicalParser::Owned_membershipContext *ctx) = 0;
  virtual void exitOwned_membership(SysMLv2GraphicalParser::Owned_membershipContext *ctx) = 0;

  virtual void enterUnowned_membership(SysMLv2GraphicalParser::Unowned_membershipContext *ctx) = 0;
  virtual void exitUnowned_membership(SysMLv2GraphicalParser::Unowned_membershipContext *ctx) = 0;

  virtual void enterType_node(SysMLv2GraphicalParser::Type_nodeContext *ctx) = 0;
  virtual void exitType_node(SysMLv2GraphicalParser::Type_nodeContext *ctx) = 0;

  virtual void enterDefinition_name_with_alias(SysMLv2GraphicalParser::Definition_name_with_aliasContext *ctx) = 0;
  virtual void exitDefinition_name_with_alias(SysMLv2GraphicalParser::Definition_name_with_aliasContext *ctx) = 0;

  virtual void enterUsage_name_with_alias(SysMLv2GraphicalParser::Usage_name_with_aliasContext *ctx) = 0;
  virtual void exitUsage_name_with_alias(SysMLv2GraphicalParser::Usage_name_with_aliasContext *ctx) = 0;

  virtual void enterCompartment_stack(SysMLv2GraphicalParser::Compartment_stackContext *ctx) = 0;
  virtual void exitCompartment_stack(SysMLv2GraphicalParser::Compartment_stackContext *ctx) = 0;

  virtual void enterFeatures_compartment(SysMLv2GraphicalParser::Features_compartmentContext *ctx) = 0;
  virtual void exitFeatures_compartment(SysMLv2GraphicalParser::Features_compartmentContext *ctx) = 0;

  virtual void enterFeatures_compartment_contents(SysMLv2GraphicalParser::Features_compartment_contentsContext *ctx) = 0;
  virtual void exitFeatures_compartment_contents(SysMLv2GraphicalParser::Features_compartment_contentsContext *ctx) = 0;

  virtual void enterFeatures_compartment_element(SysMLv2GraphicalParser::Features_compartment_elementContext *ctx) = 0;
  virtual void exitFeatures_compartment_element(SysMLv2GraphicalParser::Features_compartment_elementContext *ctx) = 0;

  virtual void enterVariants_compartment(SysMLv2GraphicalParser::Variants_compartmentContext *ctx) = 0;
  virtual void exitVariants_compartment(SysMLv2GraphicalParser::Variants_compartmentContext *ctx) = 0;

  virtual void enterVariants_compartment_contents(SysMLv2GraphicalParser::Variants_compartment_contentsContext *ctx) = 0;
  virtual void exitVariants_compartment_contents(SysMLv2GraphicalParser::Variants_compartment_contentsContext *ctx) = 0;

  virtual void enterVariant_elementusages_compartment(SysMLv2GraphicalParser::Variant_elementusages_compartmentContext *ctx) = 0;
  virtual void exitVariant_elementusages_compartment(SysMLv2GraphicalParser::Variant_elementusages_compartmentContext *ctx) = 0;

  virtual void enterType_relationship(SysMLv2GraphicalParser::Type_relationshipContext *ctx) = 0;
  virtual void exitType_relationship(SysMLv2GraphicalParser::Type_relationshipContext *ctx) = 0;

  virtual void enterSubclassification_graphical(SysMLv2GraphicalParser::Subclassification_graphicalContext *ctx) = 0;
  virtual void exitSubclassification_graphical(SysMLv2GraphicalParser::Subclassification_graphicalContext *ctx) = 0;

  virtual void enterDefinition_graphical(SysMLv2GraphicalParser::Definition_graphicalContext *ctx) = 0;
  virtual void exitDefinition_graphical(SysMLv2GraphicalParser::Definition_graphicalContext *ctx) = 0;

  virtual void enterSubsetting_graphical(SysMLv2GraphicalParser::Subsetting_graphicalContext *ctx) = 0;
  virtual void exitSubsetting_graphical(SysMLv2GraphicalParser::Subsetting_graphicalContext *ctx) = 0;

  virtual void enterReference_subsetting(SysMLv2GraphicalParser::Reference_subsettingContext *ctx) = 0;
  virtual void exitReference_subsetting(SysMLv2GraphicalParser::Reference_subsettingContext *ctx) = 0;

  virtual void enterRedefinition_graphical(SysMLv2GraphicalParser::Redefinition_graphicalContext *ctx) = 0;
  virtual void exitRedefinition_graphical(SysMLv2GraphicalParser::Redefinition_graphicalContext *ctx) = 0;

  virtual void enterComposite_feature_membership(SysMLv2GraphicalParser::Composite_feature_membershipContext *ctx) = 0;
  virtual void exitComposite_feature_membership(SysMLv2GraphicalParser::Composite_feature_membershipContext *ctx) = 0;

  virtual void enterNoncomposite_feature_membership(SysMLv2GraphicalParser::Noncomposite_feature_membershipContext *ctx) = 0;
  virtual void exitNoncomposite_feature_membership(SysMLv2GraphicalParser::Noncomposite_feature_membershipContext *ctx) = 0;

  virtual void enterEl_prefix(SysMLv2GraphicalParser::El_prefixContext *ctx) = 0;
  virtual void exitEl_prefix(SysMLv2GraphicalParser::El_prefixContext *ctx) = 0;

  virtual void enterUsage_cp(SysMLv2GraphicalParser::Usage_cpContext *ctx) = 0;
  virtual void exitUsage_cp(SysMLv2GraphicalParser::Usage_cpContext *ctx) = 0;

  virtual void enterExtended_def(SysMLv2GraphicalParser::Extended_defContext *ctx) = 0;
  virtual void exitExtended_def(SysMLv2GraphicalParser::Extended_defContext *ctx) = 0;

  virtual void enterExtended_def_name_compartment(SysMLv2GraphicalParser::Extended_def_name_compartmentContext *ctx) = 0;
  virtual void exitExtended_def_name_compartment(SysMLv2GraphicalParser::Extended_def_name_compartmentContext *ctx) = 0;

  virtual void enterDefinition_node(SysMLv2GraphicalParser::Definition_nodeContext *ctx) = 0;
  virtual void exitDefinition_node(SysMLv2GraphicalParser::Definition_nodeContext *ctx) = 0;

  virtual void enterExtended_usage_graphical(SysMLv2GraphicalParser::Extended_usage_graphicalContext *ctx) = 0;
  virtual void exitExtended_usage_graphical(SysMLv2GraphicalParser::Extended_usage_graphicalContext *ctx) = 0;

  virtual void enterExtended_usage_name_compartment(SysMLv2GraphicalParser::Extended_usage_name_compartmentContext *ctx) = 0;
  virtual void exitExtended_usage_name_compartment(SysMLv2GraphicalParser::Extended_usage_name_compartmentContext *ctx) = 0;

  virtual void enterUsage_node(SysMLv2GraphicalParser::Usage_nodeContext *ctx) = 0;
  virtual void exitUsage_node(SysMLv2GraphicalParser::Usage_nodeContext *ctx) = 0;

  virtual void enterAttribute_def(SysMLv2GraphicalParser::Attribute_defContext *ctx) = 0;
  virtual void exitAttribute_def(SysMLv2GraphicalParser::Attribute_defContext *ctx) = 0;

  virtual void enterAttribute_def_name_compartment(SysMLv2GraphicalParser::Attribute_def_name_compartmentContext *ctx) = 0;
  virtual void exitAttribute_def_name_compartment(SysMLv2GraphicalParser::Attribute_def_name_compartmentContext *ctx) = 0;

  virtual void enterAttribute(SysMLv2GraphicalParser::AttributeContext *ctx) = 0;
  virtual void exitAttribute(SysMLv2GraphicalParser::AttributeContext *ctx) = 0;

  virtual void enterAttribute_name_compartment(SysMLv2GraphicalParser::Attribute_name_compartmentContext *ctx) = 0;
  virtual void exitAttribute_name_compartment(SysMLv2GraphicalParser::Attribute_name_compartmentContext *ctx) = 0;

  virtual void enterAttributes_compartment(SysMLv2GraphicalParser::Attributes_compartmentContext *ctx) = 0;
  virtual void exitAttributes_compartment(SysMLv2GraphicalParser::Attributes_compartmentContext *ctx) = 0;

  virtual void enterAttributes_compartment_contents(SysMLv2GraphicalParser::Attributes_compartment_contentsContext *ctx) = 0;
  virtual void exitAttributes_compartment_contents(SysMLv2GraphicalParser::Attributes_compartment_contentsContext *ctx) = 0;

  virtual void enterAttributes_compartment_element(SysMLv2GraphicalParser::Attributes_compartment_elementContext *ctx) = 0;
  virtual void exitAttributes_compartment_element(SysMLv2GraphicalParser::Attributes_compartment_elementContext *ctx) = 0;

  virtual void enterEnumeration_def(SysMLv2GraphicalParser::Enumeration_defContext *ctx) = 0;
  virtual void exitEnumeration_def(SysMLv2GraphicalParser::Enumeration_defContext *ctx) = 0;

  virtual void enterEnumeration_def_name_compartment(SysMLv2GraphicalParser::Enumeration_def_name_compartmentContext *ctx) = 0;
  virtual void exitEnumeration_def_name_compartment(SysMLv2GraphicalParser::Enumeration_def_name_compartmentContext *ctx) = 0;

  virtual void enterEnumeration(SysMLv2GraphicalParser::EnumerationContext *ctx) = 0;
  virtual void exitEnumeration(SysMLv2GraphicalParser::EnumerationContext *ctx) = 0;

  virtual void enterEnumeration_name_compartment(SysMLv2GraphicalParser::Enumeration_name_compartmentContext *ctx) = 0;
  virtual void exitEnumeration_name_compartment(SysMLv2GraphicalParser::Enumeration_name_compartmentContext *ctx) = 0;

  virtual void enterEnums_compartment(SysMLv2GraphicalParser::Enums_compartmentContext *ctx) = 0;
  virtual void exitEnums_compartment(SysMLv2GraphicalParser::Enums_compartmentContext *ctx) = 0;

  virtual void enterEnums_compartment_contents(SysMLv2GraphicalParser::Enums_compartment_contentsContext *ctx) = 0;
  virtual void exitEnums_compartment_contents(SysMLv2GraphicalParser::Enums_compartment_contentsContext *ctx) = 0;

  virtual void enterEnums_compartment_element(SysMLv2GraphicalParser::Enums_compartment_elementContext *ctx) = 0;
  virtual void exitEnums_compartment_element(SysMLv2GraphicalParser::Enums_compartment_elementContext *ctx) = 0;

  virtual void enterItem_def(SysMLv2GraphicalParser::Item_defContext *ctx) = 0;
  virtual void exitItem_def(SysMLv2GraphicalParser::Item_defContext *ctx) = 0;

  virtual void enterItem_def_name_compartment(SysMLv2GraphicalParser::Item_def_name_compartmentContext *ctx) = 0;
  virtual void exitItem_def_name_compartment(SysMLv2GraphicalParser::Item_def_name_compartmentContext *ctx) = 0;

  virtual void enterItem(SysMLv2GraphicalParser::ItemContext *ctx) = 0;
  virtual void exitItem(SysMLv2GraphicalParser::ItemContext *ctx) = 0;

  virtual void enterItem_name_compartment(SysMLv2GraphicalParser::Item_name_compartmentContext *ctx) = 0;
  virtual void exitItem_name_compartment(SysMLv2GraphicalParser::Item_name_compartmentContext *ctx) = 0;

  virtual void enterItem_ref(SysMLv2GraphicalParser::Item_refContext *ctx) = 0;
  virtual void exitItem_ref(SysMLv2GraphicalParser::Item_refContext *ctx) = 0;

  virtual void enterItems_compartment(SysMLv2GraphicalParser::Items_compartmentContext *ctx) = 0;
  virtual void exitItems_compartment(SysMLv2GraphicalParser::Items_compartmentContext *ctx) = 0;

  virtual void enterItems_compartment_contents(SysMLv2GraphicalParser::Items_compartment_contentsContext *ctx) = 0;
  virtual void exitItems_compartment_contents(SysMLv2GraphicalParser::Items_compartment_contentsContext *ctx) = 0;

  virtual void enterItems_compartment_element(SysMLv2GraphicalParser::Items_compartment_elementContext *ctx) = 0;
  virtual void exitItems_compartment_element(SysMLv2GraphicalParser::Items_compartment_elementContext *ctx) = 0;

  virtual void enterPart_def(SysMLv2GraphicalParser::Part_defContext *ctx) = 0;
  virtual void exitPart_def(SysMLv2GraphicalParser::Part_defContext *ctx) = 0;

  virtual void enterPart_def_name_compartment(SysMLv2GraphicalParser::Part_def_name_compartmentContext *ctx) = 0;
  virtual void exitPart_def_name_compartment(SysMLv2GraphicalParser::Part_def_name_compartmentContext *ctx) = 0;

  virtual void enterPart(SysMLv2GraphicalParser::PartContext *ctx) = 0;
  virtual void exitPart(SysMLv2GraphicalParser::PartContext *ctx) = 0;

  virtual void enterPart_name_compartment(SysMLv2GraphicalParser::Part_name_compartmentContext *ctx) = 0;
  virtual void exitPart_name_compartment(SysMLv2GraphicalParser::Part_name_compartmentContext *ctx) = 0;

  virtual void enterPart_ref(SysMLv2GraphicalParser::Part_refContext *ctx) = 0;
  virtual void exitPart_ref(SysMLv2GraphicalParser::Part_refContext *ctx) = 0;

  virtual void enterParts_compartment(SysMLv2GraphicalParser::Parts_compartmentContext *ctx) = 0;
  virtual void exitParts_compartment(SysMLv2GraphicalParser::Parts_compartmentContext *ctx) = 0;

  virtual void enterParts_compartment_contents(SysMLv2GraphicalParser::Parts_compartment_contentsContext *ctx) = 0;
  virtual void exitParts_compartment_contents(SysMLv2GraphicalParser::Parts_compartment_contentsContext *ctx) = 0;

  virtual void enterParts_compartment_element(SysMLv2GraphicalParser::Parts_compartment_elementContext *ctx) = 0;
  virtual void exitParts_compartment_element(SysMLv2GraphicalParser::Parts_compartment_elementContext *ctx) = 0;

  virtual void enterDirected_features_compartment(SysMLv2GraphicalParser::Directed_features_compartmentContext *ctx) = 0;
  virtual void exitDirected_features_compartment(SysMLv2GraphicalParser::Directed_features_compartmentContext *ctx) = 0;

  virtual void enterDirected_features_compartment_contents(SysMLv2GraphicalParser::Directed_features_compartment_contentsContext *ctx) = 0;
  virtual void exitDirected_features_compartment_contents(SysMLv2GraphicalParser::Directed_features_compartment_contentsContext *ctx) = 0;

  virtual void enterDirected_features_compartment_element(SysMLv2GraphicalParser::Directed_features_compartment_elementContext *ctx) = 0;
  virtual void exitDirected_features_compartment_element(SysMLv2GraphicalParser::Directed_features_compartment_elementContext *ctx) = 0;

  virtual void enterSysml_name(SysMLv2GraphicalParser::Sysml_nameContext *ctx) = 0;
  virtual void exitSysml_name(SysMLv2GraphicalParser::Sysml_nameContext *ctx) = 0;

  virtual void enterName_or_graphical_keyword(SysMLv2GraphicalParser::Name_or_graphical_keywordContext *ctx) = 0;
  virtual void exitName_or_graphical_keyword(SysMLv2GraphicalParser::Name_or_graphical_keywordContext *ctx) = 0;

  virtual void enterConnector_end(SysMLv2GraphicalParser::Connector_endContext *ctx) = 0;
  virtual void exitConnector_end(SysMLv2GraphicalParser::Connector_endContext *ctx) = 0;

  virtual void enterInterface_end(SysMLv2GraphicalParser::Interface_endContext *ctx) = 0;
  virtual void exitInterface_end(SysMLv2GraphicalParser::Interface_endContext *ctx) = 0;

  virtual void enterFeature_identification(SysMLv2GraphicalParser::Feature_identificationContext *ctx) = 0;
  virtual void exitFeature_identification(SysMLv2GraphicalParser::Feature_identificationContext *ctx) = 0;

  virtual void enterMetaclass(SysMLv2GraphicalParser::MetaclassContext *ctx) = 0;
  virtual void exitMetaclass(SysMLv2GraphicalParser::MetaclassContext *ctx) = 0;

  virtual void enterStart(SysMLv2GraphicalParser::StartContext *ctx) = 0;
  virtual void exitStart(SysMLv2GraphicalParser::StartContext *ctx) = 0;

  virtual void enterIdentification(SysMLv2GraphicalParser::IdentificationContext *ctx) = 0;
  virtual void exitIdentification(SysMLv2GraphicalParser::IdentificationContext *ctx) = 0;

  virtual void enterQualified_name(SysMLv2GraphicalParser::Qualified_nameContext *ctx) = 0;
  virtual void exitQualified_name(SysMLv2GraphicalParser::Qualified_nameContext *ctx) = 0;

  virtual void enterStart_element(SysMLv2GraphicalParser::Start_elementContext *ctx) = 0;
  virtual void exitStart_element(SysMLv2GraphicalParser::Start_elementContext *ctx) = 0;

  virtual void enterStartRule(SysMLv2GraphicalParser::StartRuleContext *ctx) = 0;
  virtual void exitStartRule(SysMLv2GraphicalParser::StartRuleContext *ctx) = 0;

  virtual void enterRelationship_body(SysMLv2GraphicalParser::Relationship_bodyContext *ctx) = 0;
  virtual void exitRelationship_body(SysMLv2GraphicalParser::Relationship_bodyContext *ctx) = 0;

  virtual void enterDependency(SysMLv2GraphicalParser::DependencyContext *ctx) = 0;
  virtual void exitDependency(SysMLv2GraphicalParser::DependencyContext *ctx) = 0;

  virtual void enterDependency_declaration(SysMLv2GraphicalParser::Dependency_declarationContext *ctx) = 0;
  virtual void exitDependency_declaration(SysMLv2GraphicalParser::Dependency_declarationContext *ctx) = 0;

  virtual void enterAnnotation(SysMLv2GraphicalParser::AnnotationContext *ctx) = 0;
  virtual void exitAnnotation(SysMLv2GraphicalParser::AnnotationContext *ctx) = 0;

  virtual void enterOwned_annotation(SysMLv2GraphicalParser::Owned_annotationContext *ctx) = 0;
  virtual void exitOwned_annotation(SysMLv2GraphicalParser::Owned_annotationContext *ctx) = 0;

  virtual void enterAnnotating_member(SysMLv2GraphicalParser::Annotating_memberContext *ctx) = 0;
  virtual void exitAnnotating_member(SysMLv2GraphicalParser::Annotating_memberContext *ctx) = 0;

  virtual void enterAnnotating_element(SysMLv2GraphicalParser::Annotating_elementContext *ctx) = 0;
  virtual void exitAnnotating_element(SysMLv2GraphicalParser::Annotating_elementContext *ctx) = 0;

  virtual void enterComment(SysMLv2GraphicalParser::CommentContext *ctx) = 0;
  virtual void exitComment(SysMLv2GraphicalParser::CommentContext *ctx) = 0;

  virtual void enterDocumentation(SysMLv2GraphicalParser::DocumentationContext *ctx) = 0;
  virtual void exitDocumentation(SysMLv2GraphicalParser::DocumentationContext *ctx) = 0;

  virtual void enterTextual_representation(SysMLv2GraphicalParser::Textual_representationContext *ctx) = 0;
  virtual void exitTextual_representation(SysMLv2GraphicalParser::Textual_representationContext *ctx) = 0;

  virtual void enterRoot_namespace(SysMLv2GraphicalParser::Root_namespaceContext *ctx) = 0;
  virtual void exitRoot_namespace(SysMLv2GraphicalParser::Root_namespaceContext *ctx) = 0;

  virtual void enterPackage(SysMLv2GraphicalParser::PackageContext *ctx) = 0;
  virtual void exitPackage(SysMLv2GraphicalParser::PackageContext *ctx) = 0;

  virtual void enterPackage_body(SysMLv2GraphicalParser::Package_bodyContext *ctx) = 0;
  virtual void exitPackage_body(SysMLv2GraphicalParser::Package_bodyContext *ctx) = 0;

  virtual void enterPackage_body_element(SysMLv2GraphicalParser::Package_body_elementContext *ctx) = 0;
  virtual void exitPackage_body_element(SysMLv2GraphicalParser::Package_body_elementContext *ctx) = 0;

  virtual void enterPackage_member(SysMLv2GraphicalParser::Package_memberContext *ctx) = 0;
  virtual void exitPackage_member(SysMLv2GraphicalParser::Package_memberContext *ctx) = 0;

  virtual void enterAlias_member(SysMLv2GraphicalParser::Alias_memberContext *ctx) = 0;
  virtual void exitAlias_member(SysMLv2GraphicalParser::Alias_memberContext *ctx) = 0;

  virtual void enterDefinition_element(SysMLv2GraphicalParser::Definition_elementContext *ctx) = 0;
  virtual void exitDefinition_element(SysMLv2GraphicalParser::Definition_elementContext *ctx) = 0;

  virtual void enterUsage_element(SysMLv2GraphicalParser::Usage_elementContext *ctx) = 0;
  virtual void exitUsage_element(SysMLv2GraphicalParser::Usage_elementContext *ctx) = 0;

  virtual void enterBasic_definition_prefix(SysMLv2GraphicalParser::Basic_definition_prefixContext *ctx) = 0;
  virtual void exitBasic_definition_prefix(SysMLv2GraphicalParser::Basic_definition_prefixContext *ctx) = 0;

  virtual void enterDefinition_extension_keyword(SysMLv2GraphicalParser::Definition_extension_keywordContext *ctx) = 0;
  virtual void exitDefinition_extension_keyword(SysMLv2GraphicalParser::Definition_extension_keywordContext *ctx) = 0;

  virtual void enterDefinition_prefix(SysMLv2GraphicalParser::Definition_prefixContext *ctx) = 0;
  virtual void exitDefinition_prefix(SysMLv2GraphicalParser::Definition_prefixContext *ctx) = 0;

  virtual void enterDefinition(SysMLv2GraphicalParser::DefinitionContext *ctx) = 0;
  virtual void exitDefinition(SysMLv2GraphicalParser::DefinitionContext *ctx) = 0;

  virtual void enterDefinition_declaration(SysMLv2GraphicalParser::Definition_declarationContext *ctx) = 0;
  virtual void exitDefinition_declaration(SysMLv2GraphicalParser::Definition_declarationContext *ctx) = 0;

  virtual void enterDefinition_body(SysMLv2GraphicalParser::Definition_bodyContext *ctx) = 0;
  virtual void exitDefinition_body(SysMLv2GraphicalParser::Definition_bodyContext *ctx) = 0;

  virtual void enterDefinition_body_item(SysMLv2GraphicalParser::Definition_body_itemContext *ctx) = 0;
  virtual void exitDefinition_body_item(SysMLv2GraphicalParser::Definition_body_itemContext *ctx) = 0;

  virtual void enterDefinition_member(SysMLv2GraphicalParser::Definition_memberContext *ctx) = 0;
  virtual void exitDefinition_member(SysMLv2GraphicalParser::Definition_memberContext *ctx) = 0;

  virtual void enterVariant_usage_member(SysMLv2GraphicalParser::Variant_usage_memberContext *ctx) = 0;
  virtual void exitVariant_usage_member(SysMLv2GraphicalParser::Variant_usage_memberContext *ctx) = 0;

  virtual void enterNon_occurrence_usage_member(SysMLv2GraphicalParser::Non_occurrence_usage_memberContext *ctx) = 0;
  virtual void exitNon_occurrence_usage_member(SysMLv2GraphicalParser::Non_occurrence_usage_memberContext *ctx) = 0;

  virtual void enterOccurrence_usage_member(SysMLv2GraphicalParser::Occurrence_usage_memberContext *ctx) = 0;
  virtual void exitOccurrence_usage_member(SysMLv2GraphicalParser::Occurrence_usage_memberContext *ctx) = 0;

  virtual void enterKerml_feature_member(SysMLv2GraphicalParser::Kerml_feature_memberContext *ctx) = 0;
  virtual void exitKerml_feature_member(SysMLv2GraphicalParser::Kerml_feature_memberContext *ctx) = 0;

  virtual void enterKerml_explicit_feature(SysMLv2GraphicalParser::Kerml_explicit_featureContext *ctx) = 0;
  virtual void exitKerml_explicit_feature(SysMLv2GraphicalParser::Kerml_explicit_featureContext *ctx) = 0;

  virtual void enterStructure_usage_member(SysMLv2GraphicalParser::Structure_usage_memberContext *ctx) = 0;
  virtual void exitStructure_usage_member(SysMLv2GraphicalParser::Structure_usage_memberContext *ctx) = 0;

  virtual void enterBehavior_usage_member(SysMLv2GraphicalParser::Behavior_usage_memberContext *ctx) = 0;
  virtual void exitBehavior_usage_member(SysMLv2GraphicalParser::Behavior_usage_memberContext *ctx) = 0;

  virtual void enterFeature_direction(SysMLv2GraphicalParser::Feature_directionContext *ctx) = 0;
  virtual void exitFeature_direction(SysMLv2GraphicalParser::Feature_directionContext *ctx) = 0;

  virtual void enterRef_prefix(SysMLv2GraphicalParser::Ref_prefixContext *ctx) = 0;
  virtual void exitRef_prefix(SysMLv2GraphicalParser::Ref_prefixContext *ctx) = 0;

  virtual void enterBasic_usage_prefix(SysMLv2GraphicalParser::Basic_usage_prefixContext *ctx) = 0;
  virtual void exitBasic_usage_prefix(SysMLv2GraphicalParser::Basic_usage_prefixContext *ctx) = 0;

  virtual void enterEnd_usage_prefix(SysMLv2GraphicalParser::End_usage_prefixContext *ctx) = 0;
  virtual void exitEnd_usage_prefix(SysMLv2GraphicalParser::End_usage_prefixContext *ctx) = 0;

  virtual void enterOwned_cross_feature_member(SysMLv2GraphicalParser::Owned_cross_feature_memberContext *ctx) = 0;
  virtual void exitOwned_cross_feature_member(SysMLv2GraphicalParser::Owned_cross_feature_memberContext *ctx) = 0;

  virtual void enterOwned_cross_feature(SysMLv2GraphicalParser::Owned_cross_featureContext *ctx) = 0;
  virtual void exitOwned_cross_feature(SysMLv2GraphicalParser::Owned_cross_featureContext *ctx) = 0;

  virtual void enterUsage_extention_keyword(SysMLv2GraphicalParser::Usage_extention_keywordContext *ctx) = 0;
  virtual void exitUsage_extention_keyword(SysMLv2GraphicalParser::Usage_extention_keywordContext *ctx) = 0;

  virtual void enterUnextended_usage_prefix(SysMLv2GraphicalParser::Unextended_usage_prefixContext *ctx) = 0;
  virtual void exitUnextended_usage_prefix(SysMLv2GraphicalParser::Unextended_usage_prefixContext *ctx) = 0;

  virtual void enterUsage_prefix(SysMLv2GraphicalParser::Usage_prefixContext *ctx) = 0;
  virtual void exitUsage_prefix(SysMLv2GraphicalParser::Usage_prefixContext *ctx) = 0;

  virtual void enterUsage(SysMLv2GraphicalParser::UsageContext *ctx) = 0;
  virtual void exitUsage(SysMLv2GraphicalParser::UsageContext *ctx) = 0;

  virtual void enterUsage_declaration(SysMLv2GraphicalParser::Usage_declarationContext *ctx) = 0;
  virtual void exitUsage_declaration(SysMLv2GraphicalParser::Usage_declarationContext *ctx) = 0;

  virtual void enterUsage_completion(SysMLv2GraphicalParser::Usage_completionContext *ctx) = 0;
  virtual void exitUsage_completion(SysMLv2GraphicalParser::Usage_completionContext *ctx) = 0;

  virtual void enterUsage_body(SysMLv2GraphicalParser::Usage_bodyContext *ctx) = 0;
  virtual void exitUsage_body(SysMLv2GraphicalParser::Usage_bodyContext *ctx) = 0;

  virtual void enterDefault_reference_usage(SysMLv2GraphicalParser::Default_reference_usageContext *ctx) = 0;
  virtual void exitDefault_reference_usage(SysMLv2GraphicalParser::Default_reference_usageContext *ctx) = 0;

  virtual void enterReference_usage(SysMLv2GraphicalParser::Reference_usageContext *ctx) = 0;
  virtual void exitReference_usage(SysMLv2GraphicalParser::Reference_usageContext *ctx) = 0;

  virtual void enterVariant_reference(SysMLv2GraphicalParser::Variant_referenceContext *ctx) = 0;
  virtual void exitVariant_reference(SysMLv2GraphicalParser::Variant_referenceContext *ctx) = 0;

  virtual void enterRedefinition_usage_element(SysMLv2GraphicalParser::Redefinition_usage_elementContext *ctx) = 0;
  virtual void exitRedefinition_usage_element(SysMLv2GraphicalParser::Redefinition_usage_elementContext *ctx) = 0;

  virtual void enterRedefinition_usage(SysMLv2GraphicalParser::Redefinition_usageContext *ctx) = 0;
  virtual void exitRedefinition_usage(SysMLv2GraphicalParser::Redefinition_usageContext *ctx) = 0;

  virtual void enterNon_occurrence_usage_element(SysMLv2GraphicalParser::Non_occurrence_usage_elementContext *ctx) = 0;
  virtual void exitNon_occurrence_usage_element(SysMLv2GraphicalParser::Non_occurrence_usage_elementContext *ctx) = 0;

  virtual void enterOccurrence_usage_element(SysMLv2GraphicalParser::Occurrence_usage_elementContext *ctx) = 0;
  virtual void exitOccurrence_usage_element(SysMLv2GraphicalParser::Occurrence_usage_elementContext *ctx) = 0;

  virtual void enterStructure_usage_element(SysMLv2GraphicalParser::Structure_usage_elementContext *ctx) = 0;
  virtual void exitStructure_usage_element(SysMLv2GraphicalParser::Structure_usage_elementContext *ctx) = 0;

  virtual void enterBehavior_usage_element(SysMLv2GraphicalParser::Behavior_usage_elementContext *ctx) = 0;
  virtual void exitBehavior_usage_element(SysMLv2GraphicalParser::Behavior_usage_elementContext *ctx) = 0;

  virtual void enterVariant_usage_element(SysMLv2GraphicalParser::Variant_usage_elementContext *ctx) = 0;
  virtual void exitVariant_usage_element(SysMLv2GraphicalParser::Variant_usage_elementContext *ctx) = 0;

  virtual void enterSubsclassification_part(SysMLv2GraphicalParser::Subsclassification_partContext *ctx) = 0;
  virtual void exitSubsclassification_part(SysMLv2GraphicalParser::Subsclassification_partContext *ctx) = 0;

  virtual void enterMultiplicity_part(SysMLv2GraphicalParser::Multiplicity_partContext *ctx) = 0;
  virtual void exitMultiplicity_part(SysMLv2GraphicalParser::Multiplicity_partContext *ctx) = 0;

  virtual void enterOwned_multiplicity(SysMLv2GraphicalParser::Owned_multiplicityContext *ctx) = 0;
  virtual void exitOwned_multiplicity(SysMLv2GraphicalParser::Owned_multiplicityContext *ctx) = 0;

  virtual void enterMultiplicity_range(SysMLv2GraphicalParser::Multiplicity_rangeContext *ctx) = 0;
  virtual void exitMultiplicity_range(SysMLv2GraphicalParser::Multiplicity_rangeContext *ctx) = 0;

  virtual void enterAttribute_definition(SysMLv2GraphicalParser::Attribute_definitionContext *ctx) = 0;
  virtual void exitAttribute_definition(SysMLv2GraphicalParser::Attribute_definitionContext *ctx) = 0;

  virtual void enterAttribute_usage(SysMLv2GraphicalParser::Attribute_usageContext *ctx) = 0;
  virtual void exitAttribute_usage(SysMLv2GraphicalParser::Attribute_usageContext *ctx) = 0;

  virtual void enterEnumeration_definition(SysMLv2GraphicalParser::Enumeration_definitionContext *ctx) = 0;
  virtual void exitEnumeration_definition(SysMLv2GraphicalParser::Enumeration_definitionContext *ctx) = 0;

  virtual void enterEnumeration_body(SysMLv2GraphicalParser::Enumeration_bodyContext *ctx) = 0;
  virtual void exitEnumeration_body(SysMLv2GraphicalParser::Enumeration_bodyContext *ctx) = 0;

  virtual void enterEnumeration_usage_member(SysMLv2GraphicalParser::Enumeration_usage_memberContext *ctx) = 0;
  virtual void exitEnumeration_usage_member(SysMLv2GraphicalParser::Enumeration_usage_memberContext *ctx) = 0;

  virtual void enterEnumerated_value(SysMLv2GraphicalParser::Enumerated_valueContext *ctx) = 0;
  virtual void exitEnumerated_value(SysMLv2GraphicalParser::Enumerated_valueContext *ctx) = 0;

  virtual void enterEnumeration_usage(SysMLv2GraphicalParser::Enumeration_usageContext *ctx) = 0;
  virtual void exitEnumeration_usage(SysMLv2GraphicalParser::Enumeration_usageContext *ctx) = 0;

  virtual void enterOccurrence_definition_prefix(SysMLv2GraphicalParser::Occurrence_definition_prefixContext *ctx) = 0;
  virtual void exitOccurrence_definition_prefix(SysMLv2GraphicalParser::Occurrence_definition_prefixContext *ctx) = 0;

  virtual void enterOccurrence_definition(SysMLv2GraphicalParser::Occurrence_definitionContext *ctx) = 0;
  virtual void exitOccurrence_definition(SysMLv2GraphicalParser::Occurrence_definitionContext *ctx) = 0;

  virtual void enterIndividual_definition(SysMLv2GraphicalParser::Individual_definitionContext *ctx) = 0;
  virtual void exitIndividual_definition(SysMLv2GraphicalParser::Individual_definitionContext *ctx) = 0;

  virtual void enterOccurrence_usage_prefix(SysMLv2GraphicalParser::Occurrence_usage_prefixContext *ctx) = 0;
  virtual void exitOccurrence_usage_prefix(SysMLv2GraphicalParser::Occurrence_usage_prefixContext *ctx) = 0;

  virtual void enterOccurrence_usage(SysMLv2GraphicalParser::Occurrence_usageContext *ctx) = 0;
  virtual void exitOccurrence_usage(SysMLv2GraphicalParser::Occurrence_usageContext *ctx) = 0;

  virtual void enterIndividual_usage(SysMLv2GraphicalParser::Individual_usageContext *ctx) = 0;
  virtual void exitIndividual_usage(SysMLv2GraphicalParser::Individual_usageContext *ctx) = 0;

  virtual void enterPortion_usage(SysMLv2GraphicalParser::Portion_usageContext *ctx) = 0;
  virtual void exitPortion_usage(SysMLv2GraphicalParser::Portion_usageContext *ctx) = 0;

  virtual void enterPortion_kind(SysMLv2GraphicalParser::Portion_kindContext *ctx) = 0;
  virtual void exitPortion_kind(SysMLv2GraphicalParser::Portion_kindContext *ctx) = 0;

  virtual void enterEvent_occurrence_usage(SysMLv2GraphicalParser::Event_occurrence_usageContext *ctx) = 0;
  virtual void exitEvent_occurrence_usage(SysMLv2GraphicalParser::Event_occurrence_usageContext *ctx) = 0;

  virtual void enterSource_succession_member(SysMLv2GraphicalParser::Source_succession_memberContext *ctx) = 0;
  virtual void exitSource_succession_member(SysMLv2GraphicalParser::Source_succession_memberContext *ctx) = 0;

  virtual void enterSource_succession(SysMLv2GraphicalParser::Source_successionContext *ctx) = 0;
  virtual void exitSource_succession(SysMLv2GraphicalParser::Source_successionContext *ctx) = 0;

  virtual void enterSource_end_member(SysMLv2GraphicalParser::Source_end_memberContext *ctx) = 0;
  virtual void exitSource_end_member(SysMLv2GraphicalParser::Source_end_memberContext *ctx) = 0;

  virtual void enterSource_end(SysMLv2GraphicalParser::Source_endContext *ctx) = 0;
  virtual void exitSource_end(SysMLv2GraphicalParser::Source_endContext *ctx) = 0;

  virtual void enterItem_definition(SysMLv2GraphicalParser::Item_definitionContext *ctx) = 0;
  virtual void exitItem_definition(SysMLv2GraphicalParser::Item_definitionContext *ctx) = 0;

  virtual void enterItem_usage(SysMLv2GraphicalParser::Item_usageContext *ctx) = 0;
  virtual void exitItem_usage(SysMLv2GraphicalParser::Item_usageContext *ctx) = 0;

  virtual void enterPart_definition(SysMLv2GraphicalParser::Part_definitionContext *ctx) = 0;
  virtual void exitPart_definition(SysMLv2GraphicalParser::Part_definitionContext *ctx) = 0;

  virtual void enterPart_usage(SysMLv2GraphicalParser::Part_usageContext *ctx) = 0;
  virtual void exitPart_usage(SysMLv2GraphicalParser::Part_usageContext *ctx) = 0;

  virtual void enterPort_definition(SysMLv2GraphicalParser::Port_definitionContext *ctx) = 0;
  virtual void exitPort_definition(SysMLv2GraphicalParser::Port_definitionContext *ctx) = 0;

  virtual void enterPort_usage(SysMLv2GraphicalParser::Port_usageContext *ctx) = 0;
  virtual void exitPort_usage(SysMLv2GraphicalParser::Port_usageContext *ctx) = 0;

  virtual void enterConjungated_port_typing(SysMLv2GraphicalParser::Conjungated_port_typingContext *ctx) = 0;
  virtual void exitConjungated_port_typing(SysMLv2GraphicalParser::Conjungated_port_typingContext *ctx) = 0;

  virtual void enterFeature_typing_target(SysMLv2GraphicalParser::Feature_typing_targetContext *ctx) = 0;
  virtual void exitFeature_typing_target(SysMLv2GraphicalParser::Feature_typing_targetContext *ctx) = 0;

  virtual void enterTypings(SysMLv2GraphicalParser::TypingsContext *ctx) = 0;
  virtual void exitTypings(SysMLv2GraphicalParser::TypingsContext *ctx) = 0;

  virtual void enterTyped_by(SysMLv2GraphicalParser::Typed_byContext *ctx) = 0;
  virtual void exitTyped_by(SysMLv2GraphicalParser::Typed_byContext *ctx) = 0;

  virtual void enterConnection_definition(SysMLv2GraphicalParser::Connection_definitionContext *ctx) = 0;
  virtual void exitConnection_definition(SysMLv2GraphicalParser::Connection_definitionContext *ctx) = 0;

  virtual void enterConnection_usage(SysMLv2GraphicalParser::Connection_usageContext *ctx) = 0;
  virtual void exitConnection_usage(SysMLv2GraphicalParser::Connection_usageContext *ctx) = 0;

  virtual void enterConnector_part(SysMLv2GraphicalParser::Connector_partContext *ctx) = 0;
  virtual void exitConnector_part(SysMLv2GraphicalParser::Connector_partContext *ctx) = 0;

  virtual void enterBinary_connector_part(SysMLv2GraphicalParser::Binary_connector_partContext *ctx) = 0;
  virtual void exitBinary_connector_part(SysMLv2GraphicalParser::Binary_connector_partContext *ctx) = 0;

  virtual void enterNary_connector_part(SysMLv2GraphicalParser::Nary_connector_partContext *ctx) = 0;
  virtual void exitNary_connector_part(SysMLv2GraphicalParser::Nary_connector_partContext *ctx) = 0;

  virtual void enterConnector_end_member(SysMLv2GraphicalParser::Connector_end_memberContext *ctx) = 0;
  virtual void exitConnector_end_member(SysMLv2GraphicalParser::Connector_end_memberContext *ctx) = 0;

  virtual void enterConnecotr_end(SysMLv2GraphicalParser::Connecotr_endContext *ctx) = 0;
  virtual void exitConnecotr_end(SysMLv2GraphicalParser::Connecotr_endContext *ctx) = 0;

  virtual void enterOwned_cross_multiplicity_member(SysMLv2GraphicalParser::Owned_cross_multiplicity_memberContext *ctx) = 0;
  virtual void exitOwned_cross_multiplicity_member(SysMLv2GraphicalParser::Owned_cross_multiplicity_memberContext *ctx) = 0;

  virtual void enterOwned_cross_multiplicity(SysMLv2GraphicalParser::Owned_cross_multiplicityContext *ctx) = 0;
  virtual void exitOwned_cross_multiplicity(SysMLv2GraphicalParser::Owned_cross_multiplicityContext *ctx) = 0;

  virtual void enterBinding_connector_as_usage(SysMLv2GraphicalParser::Binding_connector_as_usageContext *ctx) = 0;
  virtual void exitBinding_connector_as_usage(SysMLv2GraphicalParser::Binding_connector_as_usageContext *ctx) = 0;

  virtual void enterBinding_end_usage_member(SysMLv2GraphicalParser::Binding_end_usage_memberContext *ctx) = 0;
  virtual void exitBinding_end_usage_member(SysMLv2GraphicalParser::Binding_end_usage_memberContext *ctx) = 0;

  virtual void enterSuccession_as_usage(SysMLv2GraphicalParser::Succession_as_usageContext *ctx) = 0;
  virtual void exitSuccession_as_usage(SysMLv2GraphicalParser::Succession_as_usageContext *ctx) = 0;

  virtual void enterInterface_definition(SysMLv2GraphicalParser::Interface_definitionContext *ctx) = 0;
  virtual void exitInterface_definition(SysMLv2GraphicalParser::Interface_definitionContext *ctx) = 0;

  virtual void enterInterface_body(SysMLv2GraphicalParser::Interface_bodyContext *ctx) = 0;
  virtual void exitInterface_body(SysMLv2GraphicalParser::Interface_bodyContext *ctx) = 0;

  virtual void enterInterface_body_item(SysMLv2GraphicalParser::Interface_body_itemContext *ctx) = 0;
  virtual void exitInterface_body_item(SysMLv2GraphicalParser::Interface_body_itemContext *ctx) = 0;

  virtual void enterInterface_non_occurrence_usage_member(SysMLv2GraphicalParser::Interface_non_occurrence_usage_memberContext *ctx) = 0;
  virtual void exitInterface_non_occurrence_usage_member(SysMLv2GraphicalParser::Interface_non_occurrence_usage_memberContext *ctx) = 0;

  virtual void enterInterface_non_occurrence_usage_element(SysMLv2GraphicalParser::Interface_non_occurrence_usage_elementContext *ctx) = 0;
  virtual void exitInterface_non_occurrence_usage_element(SysMLv2GraphicalParser::Interface_non_occurrence_usage_elementContext *ctx) = 0;

  virtual void enterInterface_occurrence_usage_member(SysMLv2GraphicalParser::Interface_occurrence_usage_memberContext *ctx) = 0;
  virtual void exitInterface_occurrence_usage_member(SysMLv2GraphicalParser::Interface_occurrence_usage_memberContext *ctx) = 0;

  virtual void enterInterface_occurrence_usage_element(SysMLv2GraphicalParser::Interface_occurrence_usage_elementContext *ctx) = 0;
  virtual void exitInterface_occurrence_usage_element(SysMLv2GraphicalParser::Interface_occurrence_usage_elementContext *ctx) = 0;

  virtual void enterDefault_interface_end(SysMLv2GraphicalParser::Default_interface_endContext *ctx) = 0;
  virtual void exitDefault_interface_end(SysMLv2GraphicalParser::Default_interface_endContext *ctx) = 0;

  virtual void enterInterface_usage(SysMLv2GraphicalParser::Interface_usageContext *ctx) = 0;
  virtual void exitInterface_usage(SysMLv2GraphicalParser::Interface_usageContext *ctx) = 0;

  virtual void enterInterface_usage_declaration(SysMLv2GraphicalParser::Interface_usage_declarationContext *ctx) = 0;
  virtual void exitInterface_usage_declaration(SysMLv2GraphicalParser::Interface_usage_declarationContext *ctx) = 0;

  virtual void enterInterface_part(SysMLv2GraphicalParser::Interface_partContext *ctx) = 0;
  virtual void exitInterface_part(SysMLv2GraphicalParser::Interface_partContext *ctx) = 0;

  virtual void enterBinary_interface_part(SysMLv2GraphicalParser::Binary_interface_partContext *ctx) = 0;
  virtual void exitBinary_interface_part(SysMLv2GraphicalParser::Binary_interface_partContext *ctx) = 0;

  virtual void enterNary_interface_part(SysMLv2GraphicalParser::Nary_interface_partContext *ctx) = 0;
  virtual void exitNary_interface_part(SysMLv2GraphicalParser::Nary_interface_partContext *ctx) = 0;

  virtual void enterInterface_end_member(SysMLv2GraphicalParser::Interface_end_memberContext *ctx) = 0;
  virtual void exitInterface_end_member(SysMLv2GraphicalParser::Interface_end_memberContext *ctx) = 0;

  virtual void enterAllocation_definition(SysMLv2GraphicalParser::Allocation_definitionContext *ctx) = 0;
  virtual void exitAllocation_definition(SysMLv2GraphicalParser::Allocation_definitionContext *ctx) = 0;

  virtual void enterAllocation_usage(SysMLv2GraphicalParser::Allocation_usageContext *ctx) = 0;
  virtual void exitAllocation_usage(SysMLv2GraphicalParser::Allocation_usageContext *ctx) = 0;

  virtual void enterAllocation_usage_declaration(SysMLv2GraphicalParser::Allocation_usage_declarationContext *ctx) = 0;
  virtual void exitAllocation_usage_declaration(SysMLv2GraphicalParser::Allocation_usage_declarationContext *ctx) = 0;

  virtual void enterFlow_definition(SysMLv2GraphicalParser::Flow_definitionContext *ctx) = 0;
  virtual void exitFlow_definition(SysMLv2GraphicalParser::Flow_definitionContext *ctx) = 0;

  virtual void enterMessage(SysMLv2GraphicalParser::MessageContext *ctx) = 0;
  virtual void exitMessage(SysMLv2GraphicalParser::MessageContext *ctx) = 0;

  virtual void enterMessage_declaration(SysMLv2GraphicalParser::Message_declarationContext *ctx) = 0;
  virtual void exitMessage_declaration(SysMLv2GraphicalParser::Message_declarationContext *ctx) = 0;

  virtual void enterMessage_event_member(SysMLv2GraphicalParser::Message_event_memberContext *ctx) = 0;
  virtual void exitMessage_event_member(SysMLv2GraphicalParser::Message_event_memberContext *ctx) = 0;

  virtual void enterMessage_event(SysMLv2GraphicalParser::Message_eventContext *ctx) = 0;
  virtual void exitMessage_event(SysMLv2GraphicalParser::Message_eventContext *ctx) = 0;

  virtual void enterFlow_usage(SysMLv2GraphicalParser::Flow_usageContext *ctx) = 0;
  virtual void exitFlow_usage(SysMLv2GraphicalParser::Flow_usageContext *ctx) = 0;

  virtual void enterSuccession_flow_usage(SysMLv2GraphicalParser::Succession_flow_usageContext *ctx) = 0;
  virtual void exitSuccession_flow_usage(SysMLv2GraphicalParser::Succession_flow_usageContext *ctx) = 0;

  virtual void enterFlow_declaration(SysMLv2GraphicalParser::Flow_declarationContext *ctx) = 0;
  virtual void exitFlow_declaration(SysMLv2GraphicalParser::Flow_declarationContext *ctx) = 0;

  virtual void enterFlow_payload_feature_member(SysMLv2GraphicalParser::Flow_payload_feature_memberContext *ctx) = 0;
  virtual void exitFlow_payload_feature_member(SysMLv2GraphicalParser::Flow_payload_feature_memberContext *ctx) = 0;

  virtual void enterFlow_payload_feature(SysMLv2GraphicalParser::Flow_payload_featureContext *ctx) = 0;
  virtual void exitFlow_payload_feature(SysMLv2GraphicalParser::Flow_payload_featureContext *ctx) = 0;

  virtual void enterPayload_feature(SysMLv2GraphicalParser::Payload_featureContext *ctx) = 0;
  virtual void exitPayload_feature(SysMLv2GraphicalParser::Payload_featureContext *ctx) = 0;

  virtual void enterPayload_feature_specialization_part(SysMLv2GraphicalParser::Payload_feature_specialization_partContext *ctx) = 0;
  virtual void exitPayload_feature_specialization_part(SysMLv2GraphicalParser::Payload_feature_specialization_partContext *ctx) = 0;

  virtual void enterFlow_end_member(SysMLv2GraphicalParser::Flow_end_memberContext *ctx) = 0;
  virtual void exitFlow_end_member(SysMLv2GraphicalParser::Flow_end_memberContext *ctx) = 0;

  virtual void enterFlow_end(SysMLv2GraphicalParser::Flow_endContext *ctx) = 0;
  virtual void exitFlow_end(SysMLv2GraphicalParser::Flow_endContext *ctx) = 0;

  virtual void enterFlow_end_subsetting(SysMLv2GraphicalParser::Flow_end_subsettingContext *ctx) = 0;
  virtual void exitFlow_end_subsetting(SysMLv2GraphicalParser::Flow_end_subsettingContext *ctx) = 0;

  virtual void enterFeature_chain_prefix(SysMLv2GraphicalParser::Feature_chain_prefixContext *ctx) = 0;
  virtual void exitFeature_chain_prefix(SysMLv2GraphicalParser::Feature_chain_prefixContext *ctx) = 0;

  virtual void enterFlow_feature_member(SysMLv2GraphicalParser::Flow_feature_memberContext *ctx) = 0;
  virtual void exitFlow_feature_member(SysMLv2GraphicalParser::Flow_feature_memberContext *ctx) = 0;

  virtual void enterFlow_feature(SysMLv2GraphicalParser::Flow_featureContext *ctx) = 0;
  virtual void exitFlow_feature(SysMLv2GraphicalParser::Flow_featureContext *ctx) = 0;

  virtual void enterFlow_feature_redefinition(SysMLv2GraphicalParser::Flow_feature_redefinitionContext *ctx) = 0;
  virtual void exitFlow_feature_redefinition(SysMLv2GraphicalParser::Flow_feature_redefinitionContext *ctx) = 0;

  virtual void enterAction_definition(SysMLv2GraphicalParser::Action_definitionContext *ctx) = 0;
  virtual void exitAction_definition(SysMLv2GraphicalParser::Action_definitionContext *ctx) = 0;

  virtual void enterAction_body(SysMLv2GraphicalParser::Action_bodyContext *ctx) = 0;
  virtual void exitAction_body(SysMLv2GraphicalParser::Action_bodyContext *ctx) = 0;

  virtual void enterAction_body_item(SysMLv2GraphicalParser::Action_body_itemContext *ctx) = 0;
  virtual void exitAction_body_item(SysMLv2GraphicalParser::Action_body_itemContext *ctx) = 0;

  virtual void enterNon_behavior_body_item(SysMLv2GraphicalParser::Non_behavior_body_itemContext *ctx) = 0;
  virtual void exitNon_behavior_body_item(SysMLv2GraphicalParser::Non_behavior_body_itemContext *ctx) = 0;

  virtual void enterAction_behavior_member(SysMLv2GraphicalParser::Action_behavior_memberContext *ctx) = 0;
  virtual void exitAction_behavior_member(SysMLv2GraphicalParser::Action_behavior_memberContext *ctx) = 0;

  virtual void enterInitial_node_member(SysMLv2GraphicalParser::Initial_node_memberContext *ctx) = 0;
  virtual void exitInitial_node_member(SysMLv2GraphicalParser::Initial_node_memberContext *ctx) = 0;

  virtual void enterAction_node_member(SysMLv2GraphicalParser::Action_node_memberContext *ctx) = 0;
  virtual void exitAction_node_member(SysMLv2GraphicalParser::Action_node_memberContext *ctx) = 0;

  virtual void enterAction_target_succession_member(SysMLv2GraphicalParser::Action_target_succession_memberContext *ctx) = 0;
  virtual void exitAction_target_succession_member(SysMLv2GraphicalParser::Action_target_succession_memberContext *ctx) = 0;

  virtual void enterGuarded_succession_member(SysMLv2GraphicalParser::Guarded_succession_memberContext *ctx) = 0;
  virtual void exitGuarded_succession_member(SysMLv2GraphicalParser::Guarded_succession_memberContext *ctx) = 0;

  virtual void enterAction_usage(SysMLv2GraphicalParser::Action_usageContext *ctx) = 0;
  virtual void exitAction_usage(SysMLv2GraphicalParser::Action_usageContext *ctx) = 0;

  virtual void enterAction_usage_declaration(SysMLv2GraphicalParser::Action_usage_declarationContext *ctx) = 0;
  virtual void exitAction_usage_declaration(SysMLv2GraphicalParser::Action_usage_declarationContext *ctx) = 0;

  virtual void enterPerform_action_usage(SysMLv2GraphicalParser::Perform_action_usageContext *ctx) = 0;
  virtual void exitPerform_action_usage(SysMLv2GraphicalParser::Perform_action_usageContext *ctx) = 0;

  virtual void enterPerform_action_usage_declaration(SysMLv2GraphicalParser::Perform_action_usage_declarationContext *ctx) = 0;
  virtual void exitPerform_action_usage_declaration(SysMLv2GraphicalParser::Perform_action_usage_declarationContext *ctx) = 0;

  virtual void enterAction_node(SysMLv2GraphicalParser::Action_nodeContext *ctx) = 0;
  virtual void exitAction_node(SysMLv2GraphicalParser::Action_nodeContext *ctx) = 0;

  virtual void enterAction_node_usage_declaration(SysMLv2GraphicalParser::Action_node_usage_declarationContext *ctx) = 0;
  virtual void exitAction_node_usage_declaration(SysMLv2GraphicalParser::Action_node_usage_declarationContext *ctx) = 0;

  virtual void enterAction_node_prefix(SysMLv2GraphicalParser::Action_node_prefixContext *ctx) = 0;
  virtual void exitAction_node_prefix(SysMLv2GraphicalParser::Action_node_prefixContext *ctx) = 0;

  virtual void enterControl_node(SysMLv2GraphicalParser::Control_nodeContext *ctx) = 0;
  virtual void exitControl_node(SysMLv2GraphicalParser::Control_nodeContext *ctx) = 0;

  virtual void enterControl_node_prefix(SysMLv2GraphicalParser::Control_node_prefixContext *ctx) = 0;
  virtual void exitControl_node_prefix(SysMLv2GraphicalParser::Control_node_prefixContext *ctx) = 0;

  virtual void enterMerge_node(SysMLv2GraphicalParser::Merge_nodeContext *ctx) = 0;
  virtual void exitMerge_node(SysMLv2GraphicalParser::Merge_nodeContext *ctx) = 0;

  virtual void enterDecision_node(SysMLv2GraphicalParser::Decision_nodeContext *ctx) = 0;
  virtual void exitDecision_node(SysMLv2GraphicalParser::Decision_nodeContext *ctx) = 0;

  virtual void enterJoin_node(SysMLv2GraphicalParser::Join_nodeContext *ctx) = 0;
  virtual void exitJoin_node(SysMLv2GraphicalParser::Join_nodeContext *ctx) = 0;

  virtual void enterFork_node(SysMLv2GraphicalParser::Fork_nodeContext *ctx) = 0;
  virtual void exitFork_node(SysMLv2GraphicalParser::Fork_nodeContext *ctx) = 0;

  virtual void enterAccept_node(SysMLv2GraphicalParser::Accept_nodeContext *ctx) = 0;
  virtual void exitAccept_node(SysMLv2GraphicalParser::Accept_nodeContext *ctx) = 0;

  virtual void enterAccept_node_declaration(SysMLv2GraphicalParser::Accept_node_declarationContext *ctx) = 0;
  virtual void exitAccept_node_declaration(SysMLv2GraphicalParser::Accept_node_declarationContext *ctx) = 0;

  virtual void enterAccept_parameter_part(SysMLv2GraphicalParser::Accept_parameter_partContext *ctx) = 0;
  virtual void exitAccept_parameter_part(SysMLv2GraphicalParser::Accept_parameter_partContext *ctx) = 0;

  virtual void enterPayload_parameter_member(SysMLv2GraphicalParser::Payload_parameter_memberContext *ctx) = 0;
  virtual void exitPayload_parameter_member(SysMLv2GraphicalParser::Payload_parameter_memberContext *ctx) = 0;

  virtual void enterPayload_parameter(SysMLv2GraphicalParser::Payload_parameterContext *ctx) = 0;
  virtual void exitPayload_parameter(SysMLv2GraphicalParser::Payload_parameterContext *ctx) = 0;

  virtual void enterTrigger_value_part(SysMLv2GraphicalParser::Trigger_value_partContext *ctx) = 0;
  virtual void exitTrigger_value_part(SysMLv2GraphicalParser::Trigger_value_partContext *ctx) = 0;

  virtual void enterTrigger_expression(SysMLv2GraphicalParser::Trigger_expressionContext *ctx) = 0;
  virtual void exitTrigger_expression(SysMLv2GraphicalParser::Trigger_expressionContext *ctx) = 0;

  virtual void enterSend_node(SysMLv2GraphicalParser::Send_nodeContext *ctx) = 0;
  virtual void exitSend_node(SysMLv2GraphicalParser::Send_nodeContext *ctx) = 0;

  virtual void enterSend_node_declaration(SysMLv2GraphicalParser::Send_node_declarationContext *ctx) = 0;
  virtual void exitSend_node_declaration(SysMLv2GraphicalParser::Send_node_declarationContext *ctx) = 0;

  virtual void enterSender_receiver_part(SysMLv2GraphicalParser::Sender_receiver_partContext *ctx) = 0;
  virtual void exitSender_receiver_part(SysMLv2GraphicalParser::Sender_receiver_partContext *ctx) = 0;

  virtual void enterNode_parameter_member(SysMLv2GraphicalParser::Node_parameter_memberContext *ctx) = 0;
  virtual void exitNode_parameter_member(SysMLv2GraphicalParser::Node_parameter_memberContext *ctx) = 0;

  virtual void enterNode_parameter(SysMLv2GraphicalParser::Node_parameterContext *ctx) = 0;
  virtual void exitNode_parameter(SysMLv2GraphicalParser::Node_parameterContext *ctx) = 0;

  virtual void enterFeature_binding(SysMLv2GraphicalParser::Feature_bindingContext *ctx) = 0;
  virtual void exitFeature_binding(SysMLv2GraphicalParser::Feature_bindingContext *ctx) = 0;

  virtual void enterAssignment_node(SysMLv2GraphicalParser::Assignment_nodeContext *ctx) = 0;
  virtual void exitAssignment_node(SysMLv2GraphicalParser::Assignment_nodeContext *ctx) = 0;

  virtual void enterAssignment_node_declaration(SysMLv2GraphicalParser::Assignment_node_declarationContext *ctx) = 0;
  virtual void exitAssignment_node_declaration(SysMLv2GraphicalParser::Assignment_node_declarationContext *ctx) = 0;

  virtual void enterAssignment_target_member(SysMLv2GraphicalParser::Assignment_target_memberContext *ctx) = 0;
  virtual void exitAssignment_target_member(SysMLv2GraphicalParser::Assignment_target_memberContext *ctx) = 0;

  virtual void enterAssignment_target_parameter(SysMLv2GraphicalParser::Assignment_target_parameterContext *ctx) = 0;
  virtual void exitAssignment_target_parameter(SysMLv2GraphicalParser::Assignment_target_parameterContext *ctx) = 0;

  virtual void enterAssignment_target_binding(SysMLv2GraphicalParser::Assignment_target_bindingContext *ctx) = 0;
  virtual void exitAssignment_target_binding(SysMLv2GraphicalParser::Assignment_target_bindingContext *ctx) = 0;

  virtual void enterFeature_chain_member(SysMLv2GraphicalParser::Feature_chain_memberContext *ctx) = 0;
  virtual void exitFeature_chain_member(SysMLv2GraphicalParser::Feature_chain_memberContext *ctx) = 0;

  virtual void enterOwned_feature_chain_member(SysMLv2GraphicalParser::Owned_feature_chain_memberContext *ctx) = 0;
  virtual void exitOwned_feature_chain_member(SysMLv2GraphicalParser::Owned_feature_chain_memberContext *ctx) = 0;

  virtual void enterExpression_body(SysMLv2GraphicalParser::Expression_bodyContext *ctx) = 0;
  virtual void exitExpression_body(SysMLv2GraphicalParser::Expression_bodyContext *ctx) = 0;

  virtual void enterTerminate_node(SysMLv2GraphicalParser::Terminate_nodeContext *ctx) = 0;
  virtual void exitTerminate_node(SysMLv2GraphicalParser::Terminate_nodeContext *ctx) = 0;

  virtual void enterIf_node(SysMLv2GraphicalParser::If_nodeContext *ctx) = 0;
  virtual void exitIf_node(SysMLv2GraphicalParser::If_nodeContext *ctx) = 0;

  virtual void enterExpression_parameter_member(SysMLv2GraphicalParser::Expression_parameter_memberContext *ctx) = 0;
  virtual void exitExpression_parameter_member(SysMLv2GraphicalParser::Expression_parameter_memberContext *ctx) = 0;

  virtual void enterAction_body_parameter_member(SysMLv2GraphicalParser::Action_body_parameter_memberContext *ctx) = 0;
  virtual void exitAction_body_parameter_member(SysMLv2GraphicalParser::Action_body_parameter_memberContext *ctx) = 0;

  virtual void enterAction_body_parameter(SysMLv2GraphicalParser::Action_body_parameterContext *ctx) = 0;
  virtual void exitAction_body_parameter(SysMLv2GraphicalParser::Action_body_parameterContext *ctx) = 0;

  virtual void enterIf_node_parameter_member(SysMLv2GraphicalParser::If_node_parameter_memberContext *ctx) = 0;
  virtual void exitIf_node_parameter_member(SysMLv2GraphicalParser::If_node_parameter_memberContext *ctx) = 0;

  virtual void enterWhile_loop_node(SysMLv2GraphicalParser::While_loop_nodeContext *ctx) = 0;
  virtual void exitWhile_loop_node(SysMLv2GraphicalParser::While_loop_nodeContext *ctx) = 0;

  virtual void enterFor_loop_node(SysMLv2GraphicalParser::For_loop_nodeContext *ctx) = 0;
  virtual void exitFor_loop_node(SysMLv2GraphicalParser::For_loop_nodeContext *ctx) = 0;

  virtual void enterFor_variable_declaration_member(SysMLv2GraphicalParser::For_variable_declaration_memberContext *ctx) = 0;
  virtual void exitFor_variable_declaration_member(SysMLv2GraphicalParser::For_variable_declaration_memberContext *ctx) = 0;

  virtual void enterFor_variable_declaration(SysMLv2GraphicalParser::For_variable_declarationContext *ctx) = 0;
  virtual void exitFor_variable_declaration(SysMLv2GraphicalParser::For_variable_declarationContext *ctx) = 0;

  virtual void enterAction_target_succession(SysMLv2GraphicalParser::Action_target_successionContext *ctx) = 0;
  virtual void exitAction_target_succession(SysMLv2GraphicalParser::Action_target_successionContext *ctx) = 0;

  virtual void enterTarget_succession(SysMLv2GraphicalParser::Target_successionContext *ctx) = 0;
  virtual void exitTarget_succession(SysMLv2GraphicalParser::Target_successionContext *ctx) = 0;

  virtual void enterGuarded_target_succession(SysMLv2GraphicalParser::Guarded_target_successionContext *ctx) = 0;
  virtual void exitGuarded_target_succession(SysMLv2GraphicalParser::Guarded_target_successionContext *ctx) = 0;

  virtual void enterDefault_target_succession(SysMLv2GraphicalParser::Default_target_successionContext *ctx) = 0;
  virtual void exitDefault_target_succession(SysMLv2GraphicalParser::Default_target_successionContext *ctx) = 0;

  virtual void enterGuarded_succession(SysMLv2GraphicalParser::Guarded_successionContext *ctx) = 0;
  virtual void exitGuarded_succession(SysMLv2GraphicalParser::Guarded_successionContext *ctx) = 0;

  virtual void enterState_definition(SysMLv2GraphicalParser::State_definitionContext *ctx) = 0;
  virtual void exitState_definition(SysMLv2GraphicalParser::State_definitionContext *ctx) = 0;

  virtual void enterState_def_body(SysMLv2GraphicalParser::State_def_bodyContext *ctx) = 0;
  virtual void exitState_def_body(SysMLv2GraphicalParser::State_def_bodyContext *ctx) = 0;

  virtual void enterState_body_item(SysMLv2GraphicalParser::State_body_itemContext *ctx) = 0;
  virtual void exitState_body_item(SysMLv2GraphicalParser::State_body_itemContext *ctx) = 0;

  virtual void enterEntry_action_member(SysMLv2GraphicalParser::Entry_action_memberContext *ctx) = 0;
  virtual void exitEntry_action_member(SysMLv2GraphicalParser::Entry_action_memberContext *ctx) = 0;

  virtual void enterDo_action_member(SysMLv2GraphicalParser::Do_action_memberContext *ctx) = 0;
  virtual void exitDo_action_member(SysMLv2GraphicalParser::Do_action_memberContext *ctx) = 0;

  virtual void enterExit_action_member(SysMLv2GraphicalParser::Exit_action_memberContext *ctx) = 0;
  virtual void exitExit_action_member(SysMLv2GraphicalParser::Exit_action_memberContext *ctx) = 0;

  virtual void enterEntry_transition_member(SysMLv2GraphicalParser::Entry_transition_memberContext *ctx) = 0;
  virtual void exitEntry_transition_member(SysMLv2GraphicalParser::Entry_transition_memberContext *ctx) = 0;

  virtual void enterState_action_usage(SysMLv2GraphicalParser::State_action_usageContext *ctx) = 0;
  virtual void exitState_action_usage(SysMLv2GraphicalParser::State_action_usageContext *ctx) = 0;

  virtual void enterEmpty_action_usage(SysMLv2GraphicalParser::Empty_action_usageContext *ctx) = 0;
  virtual void exitEmpty_action_usage(SysMLv2GraphicalParser::Empty_action_usageContext *ctx) = 0;

  virtual void enterState_perform_action_uage(SysMLv2GraphicalParser::State_perform_action_uageContext *ctx) = 0;
  virtual void exitState_perform_action_uage(SysMLv2GraphicalParser::State_perform_action_uageContext *ctx) = 0;

  virtual void enterState_accept_action_usage(SysMLv2GraphicalParser::State_accept_action_usageContext *ctx) = 0;
  virtual void exitState_accept_action_usage(SysMLv2GraphicalParser::State_accept_action_usageContext *ctx) = 0;

  virtual void enterState_send_action_usage(SysMLv2GraphicalParser::State_send_action_usageContext *ctx) = 0;
  virtual void exitState_send_action_usage(SysMLv2GraphicalParser::State_send_action_usageContext *ctx) = 0;

  virtual void enterState_assignment_action_usage(SysMLv2GraphicalParser::State_assignment_action_usageContext *ctx) = 0;
  virtual void exitState_assignment_action_usage(SysMLv2GraphicalParser::State_assignment_action_usageContext *ctx) = 0;

  virtual void enterTransition_usage_member(SysMLv2GraphicalParser::Transition_usage_memberContext *ctx) = 0;
  virtual void exitTransition_usage_member(SysMLv2GraphicalParser::Transition_usage_memberContext *ctx) = 0;

  virtual void enterTarget_transition_usage_member(SysMLv2GraphicalParser::Target_transition_usage_memberContext *ctx) = 0;
  virtual void exitTarget_transition_usage_member(SysMLv2GraphicalParser::Target_transition_usage_memberContext *ctx) = 0;

  virtual void enterState_usage(SysMLv2GraphicalParser::State_usageContext *ctx) = 0;
  virtual void exitState_usage(SysMLv2GraphicalParser::State_usageContext *ctx) = 0;

  virtual void enterState_usage_body(SysMLv2GraphicalParser::State_usage_bodyContext *ctx) = 0;
  virtual void exitState_usage_body(SysMLv2GraphicalParser::State_usage_bodyContext *ctx) = 0;

  virtual void enterExhibit_state_usage(SysMLv2GraphicalParser::Exhibit_state_usageContext *ctx) = 0;
  virtual void exitExhibit_state_usage(SysMLv2GraphicalParser::Exhibit_state_usageContext *ctx) = 0;

  virtual void enterTransition_usage(SysMLv2GraphicalParser::Transition_usageContext *ctx) = 0;
  virtual void exitTransition_usage(SysMLv2GraphicalParser::Transition_usageContext *ctx) = 0;

  virtual void enterTarget_transition_usage(SysMLv2GraphicalParser::Target_transition_usageContext *ctx) = 0;
  virtual void exitTarget_transition_usage(SysMLv2GraphicalParser::Target_transition_usageContext *ctx) = 0;

  virtual void enterTrigger_action_member(SysMLv2GraphicalParser::Trigger_action_memberContext *ctx) = 0;
  virtual void exitTrigger_action_member(SysMLv2GraphicalParser::Trigger_action_memberContext *ctx) = 0;

  virtual void enterTrigger_action(SysMLv2GraphicalParser::Trigger_actionContext *ctx) = 0;
  virtual void exitTrigger_action(SysMLv2GraphicalParser::Trigger_actionContext *ctx) = 0;

  virtual void enterGuard_expression_member(SysMLv2GraphicalParser::Guard_expression_memberContext *ctx) = 0;
  virtual void exitGuard_expression_member(SysMLv2GraphicalParser::Guard_expression_memberContext *ctx) = 0;

  virtual void enterEffect_behavior_member(SysMLv2GraphicalParser::Effect_behavior_memberContext *ctx) = 0;
  virtual void exitEffect_behavior_member(SysMLv2GraphicalParser::Effect_behavior_memberContext *ctx) = 0;

  virtual void enterEffect_behavior_usage(SysMLv2GraphicalParser::Effect_behavior_usageContext *ctx) = 0;
  virtual void exitEffect_behavior_usage(SysMLv2GraphicalParser::Effect_behavior_usageContext *ctx) = 0;

  virtual void enterTransition_perform_action_usage(SysMLv2GraphicalParser::Transition_perform_action_usageContext *ctx) = 0;
  virtual void exitTransition_perform_action_usage(SysMLv2GraphicalParser::Transition_perform_action_usageContext *ctx) = 0;

  virtual void enterTransition_accept_action_usage(SysMLv2GraphicalParser::Transition_accept_action_usageContext *ctx) = 0;
  virtual void exitTransition_accept_action_usage(SysMLv2GraphicalParser::Transition_accept_action_usageContext *ctx) = 0;

  virtual void enterTransition_send_action_usage(SysMLv2GraphicalParser::Transition_send_action_usageContext *ctx) = 0;
  virtual void exitTransition_send_action_usage(SysMLv2GraphicalParser::Transition_send_action_usageContext *ctx) = 0;

  virtual void enterTransition_assignment_action_usage(SysMLv2GraphicalParser::Transition_assignment_action_usageContext *ctx) = 0;
  virtual void exitTransition_assignment_action_usage(SysMLv2GraphicalParser::Transition_assignment_action_usageContext *ctx) = 0;

  virtual void enterTransition_succession_member(SysMLv2GraphicalParser::Transition_succession_memberContext *ctx) = 0;
  virtual void exitTransition_succession_member(SysMLv2GraphicalParser::Transition_succession_memberContext *ctx) = 0;

  virtual void enterTransition_succession(SysMLv2GraphicalParser::Transition_successionContext *ctx) = 0;
  virtual void exitTransition_succession(SysMLv2GraphicalParser::Transition_successionContext *ctx) = 0;

  virtual void enterCalculation_definition(SysMLv2GraphicalParser::Calculation_definitionContext *ctx) = 0;
  virtual void exitCalculation_definition(SysMLv2GraphicalParser::Calculation_definitionContext *ctx) = 0;

  virtual void enterCalculation_usage(SysMLv2GraphicalParser::Calculation_usageContext *ctx) = 0;
  virtual void exitCalculation_usage(SysMLv2GraphicalParser::Calculation_usageContext *ctx) = 0;

  virtual void enterCalculation_body(SysMLv2GraphicalParser::Calculation_bodyContext *ctx) = 0;
  virtual void exitCalculation_body(SysMLv2GraphicalParser::Calculation_bodyContext *ctx) = 0;

  virtual void enterCalculation_body_part(SysMLv2GraphicalParser::Calculation_body_partContext *ctx) = 0;
  virtual void exitCalculation_body_part(SysMLv2GraphicalParser::Calculation_body_partContext *ctx) = 0;

  virtual void enterCalculation_body_item(SysMLv2GraphicalParser::Calculation_body_itemContext *ctx) = 0;
  virtual void exitCalculation_body_item(SysMLv2GraphicalParser::Calculation_body_itemContext *ctx) = 0;

  virtual void enterReturn_parameter_member(SysMLv2GraphicalParser::Return_parameter_memberContext *ctx) = 0;
  virtual void exitReturn_parameter_member(SysMLv2GraphicalParser::Return_parameter_memberContext *ctx) = 0;

  virtual void enterResult_expression_member(SysMLv2GraphicalParser::Result_expression_memberContext *ctx) = 0;
  virtual void exitResult_expression_member(SysMLv2GraphicalParser::Result_expression_memberContext *ctx) = 0;

  virtual void enterConstraint_definition(SysMLv2GraphicalParser::Constraint_definitionContext *ctx) = 0;
  virtual void exitConstraint_definition(SysMLv2GraphicalParser::Constraint_definitionContext *ctx) = 0;

  virtual void enterConstraint_usage(SysMLv2GraphicalParser::Constraint_usageContext *ctx) = 0;
  virtual void exitConstraint_usage(SysMLv2GraphicalParser::Constraint_usageContext *ctx) = 0;

  virtual void enterAssert_constriant_usage(SysMLv2GraphicalParser::Assert_constriant_usageContext *ctx) = 0;
  virtual void exitAssert_constriant_usage(SysMLv2GraphicalParser::Assert_constriant_usageContext *ctx) = 0;

  virtual void enterConstraint_usage_declaration(SysMLv2GraphicalParser::Constraint_usage_declarationContext *ctx) = 0;
  virtual void exitConstraint_usage_declaration(SysMLv2GraphicalParser::Constraint_usage_declarationContext *ctx) = 0;

  virtual void enterRequirement_definition(SysMLv2GraphicalParser::Requirement_definitionContext *ctx) = 0;
  virtual void exitRequirement_definition(SysMLv2GraphicalParser::Requirement_definitionContext *ctx) = 0;

  virtual void enterRequirement_body(SysMLv2GraphicalParser::Requirement_bodyContext *ctx) = 0;
  virtual void exitRequirement_body(SysMLv2GraphicalParser::Requirement_bodyContext *ctx) = 0;

  virtual void enterRequirement_body_item(SysMLv2GraphicalParser::Requirement_body_itemContext *ctx) = 0;
  virtual void exitRequirement_body_item(SysMLv2GraphicalParser::Requirement_body_itemContext *ctx) = 0;

  virtual void enterSubject_member(SysMLv2GraphicalParser::Subject_memberContext *ctx) = 0;
  virtual void exitSubject_member(SysMLv2GraphicalParser::Subject_memberContext *ctx) = 0;

  virtual void enterSubject_usage(SysMLv2GraphicalParser::Subject_usageContext *ctx) = 0;
  virtual void exitSubject_usage(SysMLv2GraphicalParser::Subject_usageContext *ctx) = 0;

  virtual void enterRequirement_constraint_member(SysMLv2GraphicalParser::Requirement_constraint_memberContext *ctx) = 0;
  virtual void exitRequirement_constraint_member(SysMLv2GraphicalParser::Requirement_constraint_memberContext *ctx) = 0;

  virtual void enterRequriement_kind(SysMLv2GraphicalParser::Requriement_kindContext *ctx) = 0;
  virtual void exitRequriement_kind(SysMLv2GraphicalParser::Requriement_kindContext *ctx) = 0;

  virtual void enterRequirement_constraint_usage(SysMLv2GraphicalParser::Requirement_constraint_usageContext *ctx) = 0;
  virtual void exitRequirement_constraint_usage(SysMLv2GraphicalParser::Requirement_constraint_usageContext *ctx) = 0;

  virtual void enterFramed_concern_member(SysMLv2GraphicalParser::Framed_concern_memberContext *ctx) = 0;
  virtual void exitFramed_concern_member(SysMLv2GraphicalParser::Framed_concern_memberContext *ctx) = 0;

  virtual void enterFramed_concern_usage(SysMLv2GraphicalParser::Framed_concern_usageContext *ctx) = 0;
  virtual void exitFramed_concern_usage(SysMLv2GraphicalParser::Framed_concern_usageContext *ctx) = 0;

  virtual void enterActor_member(SysMLv2GraphicalParser::Actor_memberContext *ctx) = 0;
  virtual void exitActor_member(SysMLv2GraphicalParser::Actor_memberContext *ctx) = 0;

  virtual void enterActor_usage(SysMLv2GraphicalParser::Actor_usageContext *ctx) = 0;
  virtual void exitActor_usage(SysMLv2GraphicalParser::Actor_usageContext *ctx) = 0;

  virtual void enterStakeholder_member(SysMLv2GraphicalParser::Stakeholder_memberContext *ctx) = 0;
  virtual void exitStakeholder_member(SysMLv2GraphicalParser::Stakeholder_memberContext *ctx) = 0;

  virtual void enterStakeholder_usage(SysMLv2GraphicalParser::Stakeholder_usageContext *ctx) = 0;
  virtual void exitStakeholder_usage(SysMLv2GraphicalParser::Stakeholder_usageContext *ctx) = 0;

  virtual void enterRequirement_usage(SysMLv2GraphicalParser::Requirement_usageContext *ctx) = 0;
  virtual void exitRequirement_usage(SysMLv2GraphicalParser::Requirement_usageContext *ctx) = 0;

  virtual void enterSatisfy_requirement_usage(SysMLv2GraphicalParser::Satisfy_requirement_usageContext *ctx) = 0;
  virtual void exitSatisfy_requirement_usage(SysMLv2GraphicalParser::Satisfy_requirement_usageContext *ctx) = 0;

  virtual void enterSatisfaction_subject_member(SysMLv2GraphicalParser::Satisfaction_subject_memberContext *ctx) = 0;
  virtual void exitSatisfaction_subject_member(SysMLv2GraphicalParser::Satisfaction_subject_memberContext *ctx) = 0;

  virtual void enterSatisfaction_parameter(SysMLv2GraphicalParser::Satisfaction_parameterContext *ctx) = 0;
  virtual void exitSatisfaction_parameter(SysMLv2GraphicalParser::Satisfaction_parameterContext *ctx) = 0;

  virtual void enterSatisfaction_feature_value(SysMLv2GraphicalParser::Satisfaction_feature_valueContext *ctx) = 0;
  virtual void exitSatisfaction_feature_value(SysMLv2GraphicalParser::Satisfaction_feature_valueContext *ctx) = 0;

  virtual void enterSatisfaction_reference_expression(SysMLv2GraphicalParser::Satisfaction_reference_expressionContext *ctx) = 0;
  virtual void exitSatisfaction_reference_expression(SysMLv2GraphicalParser::Satisfaction_reference_expressionContext *ctx) = 0;

  virtual void enterConcern_definition(SysMLv2GraphicalParser::Concern_definitionContext *ctx) = 0;
  virtual void exitConcern_definition(SysMLv2GraphicalParser::Concern_definitionContext *ctx) = 0;

  virtual void enterConcern_usage(SysMLv2GraphicalParser::Concern_usageContext *ctx) = 0;
  virtual void exitConcern_usage(SysMLv2GraphicalParser::Concern_usageContext *ctx) = 0;

  virtual void enterCase_definition(SysMLv2GraphicalParser::Case_definitionContext *ctx) = 0;
  virtual void exitCase_definition(SysMLv2GraphicalParser::Case_definitionContext *ctx) = 0;

  virtual void enterCase_usage(SysMLv2GraphicalParser::Case_usageContext *ctx) = 0;
  virtual void exitCase_usage(SysMLv2GraphicalParser::Case_usageContext *ctx) = 0;

  virtual void enterCase_body(SysMLv2GraphicalParser::Case_bodyContext *ctx) = 0;
  virtual void exitCase_body(SysMLv2GraphicalParser::Case_bodyContext *ctx) = 0;

  virtual void enterCase_body_item(SysMLv2GraphicalParser::Case_body_itemContext *ctx) = 0;
  virtual void exitCase_body_item(SysMLv2GraphicalParser::Case_body_itemContext *ctx) = 0;

  virtual void enterObjective_member(SysMLv2GraphicalParser::Objective_memberContext *ctx) = 0;
  virtual void exitObjective_member(SysMLv2GraphicalParser::Objective_memberContext *ctx) = 0;

  virtual void enterObjective_requirement_usage(SysMLv2GraphicalParser::Objective_requirement_usageContext *ctx) = 0;
  virtual void exitObjective_requirement_usage(SysMLv2GraphicalParser::Objective_requirement_usageContext *ctx) = 0;

  virtual void enterAnalysis_case_definition(SysMLv2GraphicalParser::Analysis_case_definitionContext *ctx) = 0;
  virtual void exitAnalysis_case_definition(SysMLv2GraphicalParser::Analysis_case_definitionContext *ctx) = 0;

  virtual void enterAnalysis_case_usage(SysMLv2GraphicalParser::Analysis_case_usageContext *ctx) = 0;
  virtual void exitAnalysis_case_usage(SysMLv2GraphicalParser::Analysis_case_usageContext *ctx) = 0;

  virtual void enterVerification_case_definition(SysMLv2GraphicalParser::Verification_case_definitionContext *ctx) = 0;
  virtual void exitVerification_case_definition(SysMLv2GraphicalParser::Verification_case_definitionContext *ctx) = 0;

  virtual void enterVerification_case_usage(SysMLv2GraphicalParser::Verification_case_usageContext *ctx) = 0;
  virtual void exitVerification_case_usage(SysMLv2GraphicalParser::Verification_case_usageContext *ctx) = 0;

  virtual void enterRequirement_verification_member(SysMLv2GraphicalParser::Requirement_verification_memberContext *ctx) = 0;
  virtual void exitRequirement_verification_member(SysMLv2GraphicalParser::Requirement_verification_memberContext *ctx) = 0;

  virtual void enterRequirement_verification_usage(SysMLv2GraphicalParser::Requirement_verification_usageContext *ctx) = 0;
  virtual void exitRequirement_verification_usage(SysMLv2GraphicalParser::Requirement_verification_usageContext *ctx) = 0;

  virtual void enterUse_case_definition(SysMLv2GraphicalParser::Use_case_definitionContext *ctx) = 0;
  virtual void exitUse_case_definition(SysMLv2GraphicalParser::Use_case_definitionContext *ctx) = 0;

  virtual void enterUse_case_usage(SysMLv2GraphicalParser::Use_case_usageContext *ctx) = 0;
  virtual void exitUse_case_usage(SysMLv2GraphicalParser::Use_case_usageContext *ctx) = 0;

  virtual void enterInclude_use_case_usage(SysMLv2GraphicalParser::Include_use_case_usageContext *ctx) = 0;
  virtual void exitInclude_use_case_usage(SysMLv2GraphicalParser::Include_use_case_usageContext *ctx) = 0;

  virtual void enterView_definition(SysMLv2GraphicalParser::View_definitionContext *ctx) = 0;
  virtual void exitView_definition(SysMLv2GraphicalParser::View_definitionContext *ctx) = 0;

  virtual void enterView_definition_body(SysMLv2GraphicalParser::View_definition_bodyContext *ctx) = 0;
  virtual void exitView_definition_body(SysMLv2GraphicalParser::View_definition_bodyContext *ctx) = 0;

  virtual void enterView_definition_body_item(SysMLv2GraphicalParser::View_definition_body_itemContext *ctx) = 0;
  virtual void exitView_definition_body_item(SysMLv2GraphicalParser::View_definition_body_itemContext *ctx) = 0;

  virtual void enterView_rendering_member(SysMLv2GraphicalParser::View_rendering_memberContext *ctx) = 0;
  virtual void exitView_rendering_member(SysMLv2GraphicalParser::View_rendering_memberContext *ctx) = 0;

  virtual void enterView_rendering_usage(SysMLv2GraphicalParser::View_rendering_usageContext *ctx) = 0;
  virtual void exitView_rendering_usage(SysMLv2GraphicalParser::View_rendering_usageContext *ctx) = 0;

  virtual void enterView_usage(SysMLv2GraphicalParser::View_usageContext *ctx) = 0;
  virtual void exitView_usage(SysMLv2GraphicalParser::View_usageContext *ctx) = 0;

  virtual void enterView_body(SysMLv2GraphicalParser::View_bodyContext *ctx) = 0;
  virtual void exitView_body(SysMLv2GraphicalParser::View_bodyContext *ctx) = 0;

  virtual void enterView_body_item(SysMLv2GraphicalParser::View_body_itemContext *ctx) = 0;
  virtual void exitView_body_item(SysMLv2GraphicalParser::View_body_itemContext *ctx) = 0;

  virtual void enterExpose(SysMLv2GraphicalParser::ExposeContext *ctx) = 0;
  virtual void exitExpose(SysMLv2GraphicalParser::ExposeContext *ctx) = 0;

  virtual void enterMembership_expose(SysMLv2GraphicalParser::Membership_exposeContext *ctx) = 0;
  virtual void exitMembership_expose(SysMLv2GraphicalParser::Membership_exposeContext *ctx) = 0;

  virtual void enterNamespace_expose(SysMLv2GraphicalParser::Namespace_exposeContext *ctx) = 0;
  virtual void exitNamespace_expose(SysMLv2GraphicalParser::Namespace_exposeContext *ctx) = 0;

  virtual void enterViewpoint_definition(SysMLv2GraphicalParser::Viewpoint_definitionContext *ctx) = 0;
  virtual void exitViewpoint_definition(SysMLv2GraphicalParser::Viewpoint_definitionContext *ctx) = 0;

  virtual void enterViewpoint_usage(SysMLv2GraphicalParser::Viewpoint_usageContext *ctx) = 0;
  virtual void exitViewpoint_usage(SysMLv2GraphicalParser::Viewpoint_usageContext *ctx) = 0;

  virtual void enterRendering_definition(SysMLv2GraphicalParser::Rendering_definitionContext *ctx) = 0;
  virtual void exitRendering_definition(SysMLv2GraphicalParser::Rendering_definitionContext *ctx) = 0;

  virtual void enterRendering_usage(SysMLv2GraphicalParser::Rendering_usageContext *ctx) = 0;
  virtual void exitRendering_usage(SysMLv2GraphicalParser::Rendering_usageContext *ctx) = 0;

  virtual void enterMetadata_definition(SysMLv2GraphicalParser::Metadata_definitionContext *ctx) = 0;
  virtual void exitMetadata_definition(SysMLv2GraphicalParser::Metadata_definitionContext *ctx) = 0;

  virtual void enterPrefix_metadata_annotation(SysMLv2GraphicalParser::Prefix_metadata_annotationContext *ctx) = 0;
  virtual void exitPrefix_metadata_annotation(SysMLv2GraphicalParser::Prefix_metadata_annotationContext *ctx) = 0;

  virtual void enterPrefix_metadata_member(SysMLv2GraphicalParser::Prefix_metadata_memberContext *ctx) = 0;
  virtual void exitPrefix_metadata_member(SysMLv2GraphicalParser::Prefix_metadata_memberContext *ctx) = 0;

  virtual void enterPrefix_metadata_usage(SysMLv2GraphicalParser::Prefix_metadata_usageContext *ctx) = 0;
  virtual void exitPrefix_metadata_usage(SysMLv2GraphicalParser::Prefix_metadata_usageContext *ctx) = 0;

  virtual void enterMetadata_usage(SysMLv2GraphicalParser::Metadata_usageContext *ctx) = 0;
  virtual void exitMetadata_usage(SysMLv2GraphicalParser::Metadata_usageContext *ctx) = 0;

  virtual void enterMetadata_usage_declaration(SysMLv2GraphicalParser::Metadata_usage_declarationContext *ctx) = 0;
  virtual void exitMetadata_usage_declaration(SysMLv2GraphicalParser::Metadata_usage_declarationContext *ctx) = 0;

  virtual void enterMetadata_body(SysMLv2GraphicalParser::Metadata_bodyContext *ctx) = 0;
  virtual void exitMetadata_body(SysMLv2GraphicalParser::Metadata_bodyContext *ctx) = 0;

  virtual void enterMetadata_body_usage_member(SysMLv2GraphicalParser::Metadata_body_usage_memberContext *ctx) = 0;
  virtual void exitMetadata_body_usage_member(SysMLv2GraphicalParser::Metadata_body_usage_memberContext *ctx) = 0;

  virtual void enterMetadata_body_usage(SysMLv2GraphicalParser::Metadata_body_usageContext *ctx) = 0;
  virtual void exitMetadata_body_usage(SysMLv2GraphicalParser::Metadata_body_usageContext *ctx) = 0;

  virtual void enterExtended_definition(SysMLv2GraphicalParser::Extended_definitionContext *ctx) = 0;
  virtual void exitExtended_definition(SysMLv2GraphicalParser::Extended_definitionContext *ctx) = 0;

  virtual void enterExtended_usage(SysMLv2GraphicalParser::Extended_usageContext *ctx) = 0;
  virtual void exitExtended_usage(SysMLv2GraphicalParser::Extended_usageContext *ctx) = 0;

  virtual void enterDefined_by(SysMLv2GraphicalParser::Defined_byContext *ctx) = 0;
  virtual void exitDefined_by(SysMLv2GraphicalParser::Defined_byContext *ctx) = 0;

  virtual void enterElements(SysMLv2GraphicalParser::ElementsContext *ctx) = 0;
  virtual void exitElements(SysMLv2GraphicalParser::ElementsContext *ctx) = 0;

  virtual void enterRelationship_owned_elements(SysMLv2GraphicalParser::Relationship_owned_elementsContext *ctx) = 0;
  virtual void exitRelationship_owned_elements(SysMLv2GraphicalParser::Relationship_owned_elementsContext *ctx) = 0;

  virtual void enterRelationship_owned_element(SysMLv2GraphicalParser::Relationship_owned_elementContext *ctx) = 0;
  virtual void exitRelationship_owned_element(SysMLv2GraphicalParser::Relationship_owned_elementContext *ctx) = 0;

  virtual void enterOwned_related_element(SysMLv2GraphicalParser::Owned_related_elementContext *ctx) = 0;
  virtual void exitOwned_related_element(SysMLv2GraphicalParser::Owned_related_elementContext *ctx) = 0;

  virtual void enterNamespace(SysMLv2GraphicalParser::NamespaceContext *ctx) = 0;
  virtual void exitNamespace(SysMLv2GraphicalParser::NamespaceContext *ctx) = 0;

  virtual void enterNamespace_declaration(SysMLv2GraphicalParser::Namespace_declarationContext *ctx) = 0;
  virtual void exitNamespace_declaration(SysMLv2GraphicalParser::Namespace_declarationContext *ctx) = 0;

  virtual void enterNamespace_body(SysMLv2GraphicalParser::Namespace_bodyContext *ctx) = 0;
  virtual void exitNamespace_body(SysMLv2GraphicalParser::Namespace_bodyContext *ctx) = 0;

  virtual void enterNamespace_body_elements(SysMLv2GraphicalParser::Namespace_body_elementsContext *ctx) = 0;
  virtual void exitNamespace_body_elements(SysMLv2GraphicalParser::Namespace_body_elementsContext *ctx) = 0;

  virtual void enterNamespace_body_element(SysMLv2GraphicalParser::Namespace_body_elementContext *ctx) = 0;
  virtual void exitNamespace_body_element(SysMLv2GraphicalParser::Namespace_body_elementContext *ctx) = 0;

  virtual void enterMember_prefix(SysMLv2GraphicalParser::Member_prefixContext *ctx) = 0;
  virtual void exitMember_prefix(SysMLv2GraphicalParser::Member_prefixContext *ctx) = 0;

  virtual void enterVisibility_indicator(SysMLv2GraphicalParser::Visibility_indicatorContext *ctx) = 0;
  virtual void exitVisibility_indicator(SysMLv2GraphicalParser::Visibility_indicatorContext *ctx) = 0;

  virtual void enterNamespace_member(SysMLv2GraphicalParser::Namespace_memberContext *ctx) = 0;
  virtual void exitNamespace_member(SysMLv2GraphicalParser::Namespace_memberContext *ctx) = 0;

  virtual void enterNon_feature_member(SysMLv2GraphicalParser::Non_feature_memberContext *ctx) = 0;
  virtual void exitNon_feature_member(SysMLv2GraphicalParser::Non_feature_memberContext *ctx) = 0;

  virtual void enterNamespace_feature_member(SysMLv2GraphicalParser::Namespace_feature_memberContext *ctx) = 0;
  virtual void exitNamespace_feature_member(SysMLv2GraphicalParser::Namespace_feature_memberContext *ctx) = 0;

  virtual void enterNamespace_import(SysMLv2GraphicalParser::Namespace_importContext *ctx) = 0;
  virtual void exitNamespace_import(SysMLv2GraphicalParser::Namespace_importContext *ctx) = 0;

  virtual void enterImport_declaration(SysMLv2GraphicalParser::Import_declarationContext *ctx) = 0;
  virtual void exitImport_declaration(SysMLv2GraphicalParser::Import_declarationContext *ctx) = 0;

  virtual void enterMembership_import(SysMLv2GraphicalParser::Membership_importContext *ctx) = 0;
  virtual void exitMembership_import(SysMLv2GraphicalParser::Membership_importContext *ctx) = 0;

  virtual void enterFilter_package(SysMLv2GraphicalParser::Filter_packageContext *ctx) = 0;
  virtual void exitFilter_package(SysMLv2GraphicalParser::Filter_packageContext *ctx) = 0;

  virtual void enterFilter_package_member(SysMLv2GraphicalParser::Filter_package_memberContext *ctx) = 0;
  virtual void exitFilter_package_member(SysMLv2GraphicalParser::Filter_package_memberContext *ctx) = 0;

  virtual void enterElement(SysMLv2GraphicalParser::ElementContext *ctx) = 0;
  virtual void exitElement(SysMLv2GraphicalParser::ElementContext *ctx) = 0;

  virtual void enterNon_feature_element(SysMLv2GraphicalParser::Non_feature_elementContext *ctx) = 0;
  virtual void exitNon_feature_element(SysMLv2GraphicalParser::Non_feature_elementContext *ctx) = 0;

  virtual void enterFeature_element(SysMLv2GraphicalParser::Feature_elementContext *ctx) = 0;
  virtual void exitFeature_element(SysMLv2GraphicalParser::Feature_elementContext *ctx) = 0;

  virtual void enterAdditional_options(SysMLv2GraphicalParser::Additional_optionsContext *ctx) = 0;
  virtual void exitAdditional_options(SysMLv2GraphicalParser::Additional_optionsContext *ctx) = 0;

  virtual void enterType(SysMLv2GraphicalParser::TypeContext *ctx) = 0;
  virtual void exitType(SysMLv2GraphicalParser::TypeContext *ctx) = 0;

  virtual void enterType_prefix(SysMLv2GraphicalParser::Type_prefixContext *ctx) = 0;
  virtual void exitType_prefix(SysMLv2GraphicalParser::Type_prefixContext *ctx) = 0;

  virtual void enterType_declaration(SysMLv2GraphicalParser::Type_declarationContext *ctx) = 0;
  virtual void exitType_declaration(SysMLv2GraphicalParser::Type_declarationContext *ctx) = 0;

  virtual void enterSpecialization_part(SysMLv2GraphicalParser::Specialization_partContext *ctx) = 0;
  virtual void exitSpecialization_part(SysMLv2GraphicalParser::Specialization_partContext *ctx) = 0;

  virtual void enterConjugation_part(SysMLv2GraphicalParser::Conjugation_partContext *ctx) = 0;
  virtual void exitConjugation_part(SysMLv2GraphicalParser::Conjugation_partContext *ctx) = 0;

  virtual void enterType_relationship_part(SysMLv2GraphicalParser::Type_relationship_partContext *ctx) = 0;
  virtual void exitType_relationship_part(SysMLv2GraphicalParser::Type_relationship_partContext *ctx) = 0;

  virtual void enterDisjoining_part(SysMLv2GraphicalParser::Disjoining_partContext *ctx) = 0;
  virtual void exitDisjoining_part(SysMLv2GraphicalParser::Disjoining_partContext *ctx) = 0;

  virtual void enterUnioning_part(SysMLv2GraphicalParser::Unioning_partContext *ctx) = 0;
  virtual void exitUnioning_part(SysMLv2GraphicalParser::Unioning_partContext *ctx) = 0;

  virtual void enterIntersecting_part(SysMLv2GraphicalParser::Intersecting_partContext *ctx) = 0;
  virtual void exitIntersecting_part(SysMLv2GraphicalParser::Intersecting_partContext *ctx) = 0;

  virtual void enterDifferencing_part(SysMLv2GraphicalParser::Differencing_partContext *ctx) = 0;
  virtual void exitDifferencing_part(SysMLv2GraphicalParser::Differencing_partContext *ctx) = 0;

  virtual void enterType_body(SysMLv2GraphicalParser::Type_bodyContext *ctx) = 0;
  virtual void exitType_body(SysMLv2GraphicalParser::Type_bodyContext *ctx) = 0;

  virtual void enterType_body_elements(SysMLv2GraphicalParser::Type_body_elementsContext *ctx) = 0;
  virtual void exitType_body_elements(SysMLv2GraphicalParser::Type_body_elementsContext *ctx) = 0;

  virtual void enterType_body_element(SysMLv2GraphicalParser::Type_body_elementContext *ctx) = 0;
  virtual void exitType_body_element(SysMLv2GraphicalParser::Type_body_elementContext *ctx) = 0;

  virtual void enterSpecialization(SysMLv2GraphicalParser::SpecializationContext *ctx) = 0;
  virtual void exitSpecialization(SysMLv2GraphicalParser::SpecializationContext *ctx) = 0;

  virtual void enterOwned_specialization(SysMLv2GraphicalParser::Owned_specializationContext *ctx) = 0;
  virtual void exitOwned_specialization(SysMLv2GraphicalParser::Owned_specializationContext *ctx) = 0;

  virtual void enterSpecific_type(SysMLv2GraphicalParser::Specific_typeContext *ctx) = 0;
  virtual void exitSpecific_type(SysMLv2GraphicalParser::Specific_typeContext *ctx) = 0;

  virtual void enterGeneral_type(SysMLv2GraphicalParser::General_typeContext *ctx) = 0;
  virtual void exitGeneral_type(SysMLv2GraphicalParser::General_typeContext *ctx) = 0;

  virtual void enterConjunction(SysMLv2GraphicalParser::ConjunctionContext *ctx) = 0;
  virtual void exitConjunction(SysMLv2GraphicalParser::ConjunctionContext *ctx) = 0;

  virtual void enterOwned_conjugation(SysMLv2GraphicalParser::Owned_conjugationContext *ctx) = 0;
  virtual void exitOwned_conjugation(SysMLv2GraphicalParser::Owned_conjugationContext *ctx) = 0;

  virtual void enterDisjoining(SysMLv2GraphicalParser::DisjoiningContext *ctx) = 0;
  virtual void exitDisjoining(SysMLv2GraphicalParser::DisjoiningContext *ctx) = 0;

  virtual void enterOwned_disjoining(SysMLv2GraphicalParser::Owned_disjoiningContext *ctx) = 0;
  virtual void exitOwned_disjoining(SysMLv2GraphicalParser::Owned_disjoiningContext *ctx) = 0;

  virtual void enterUnioning(SysMLv2GraphicalParser::UnioningContext *ctx) = 0;
  virtual void exitUnioning(SysMLv2GraphicalParser::UnioningContext *ctx) = 0;

  virtual void enterIntersecting(SysMLv2GraphicalParser::IntersectingContext *ctx) = 0;
  virtual void exitIntersecting(SysMLv2GraphicalParser::IntersectingContext *ctx) = 0;

  virtual void enterDifferencing(SysMLv2GraphicalParser::DifferencingContext *ctx) = 0;
  virtual void exitDifferencing(SysMLv2GraphicalParser::DifferencingContext *ctx) = 0;

  virtual void enterFeature_member(SysMLv2GraphicalParser::Feature_memberContext *ctx) = 0;
  virtual void exitFeature_member(SysMLv2GraphicalParser::Feature_memberContext *ctx) = 0;

  virtual void enterType_feature_member(SysMLv2GraphicalParser::Type_feature_memberContext *ctx) = 0;
  virtual void exitType_feature_member(SysMLv2GraphicalParser::Type_feature_memberContext *ctx) = 0;

  virtual void enterOwned_feature_member(SysMLv2GraphicalParser::Owned_feature_memberContext *ctx) = 0;
  virtual void exitOwned_feature_member(SysMLv2GraphicalParser::Owned_feature_memberContext *ctx) = 0;

  virtual void enterClassifier(SysMLv2GraphicalParser::ClassifierContext *ctx) = 0;
  virtual void exitClassifier(SysMLv2GraphicalParser::ClassifierContext *ctx) = 0;

  virtual void enterClassifier_declaration(SysMLv2GraphicalParser::Classifier_declarationContext *ctx) = 0;
  virtual void exitClassifier_declaration(SysMLv2GraphicalParser::Classifier_declarationContext *ctx) = 0;

  virtual void enterSuperclassing_part(SysMLv2GraphicalParser::Superclassing_partContext *ctx) = 0;
  virtual void exitSuperclassing_part(SysMLv2GraphicalParser::Superclassing_partContext *ctx) = 0;

  virtual void enterSubclassification(SysMLv2GraphicalParser::SubclassificationContext *ctx) = 0;
  virtual void exitSubclassification(SysMLv2GraphicalParser::SubclassificationContext *ctx) = 0;

  virtual void enterOwned_subclassification(SysMLv2GraphicalParser::Owned_subclassificationContext *ctx) = 0;
  virtual void exitOwned_subclassification(SysMLv2GraphicalParser::Owned_subclassificationContext *ctx) = 0;

  virtual void enterFeature(SysMLv2GraphicalParser::FeatureContext *ctx) = 0;
  virtual void exitFeature(SysMLv2GraphicalParser::FeatureContext *ctx) = 0;

  virtual void enterAnonymous_feature(SysMLv2GraphicalParser::Anonymous_featureContext *ctx) = 0;
  virtual void exitAnonymous_feature(SysMLv2GraphicalParser::Anonymous_featureContext *ctx) = 0;

  virtual void enterFeature_prefix(SysMLv2GraphicalParser::Feature_prefixContext *ctx) = 0;
  virtual void exitFeature_prefix(SysMLv2GraphicalParser::Feature_prefixContext *ctx) = 0;

  virtual void enterEnd_feature_prefix(SysMLv2GraphicalParser::End_feature_prefixContext *ctx) = 0;
  virtual void exitEnd_feature_prefix(SysMLv2GraphicalParser::End_feature_prefixContext *ctx) = 0;

  virtual void enterBasic_feature_prefix(SysMLv2GraphicalParser::Basic_feature_prefixContext *ctx) = 0;
  virtual void exitBasic_feature_prefix(SysMLv2GraphicalParser::Basic_feature_prefixContext *ctx) = 0;

  virtual void enterFeature_declaration(SysMLv2GraphicalParser::Feature_declarationContext *ctx) = 0;
  virtual void exitFeature_declaration(SysMLv2GraphicalParser::Feature_declarationContext *ctx) = 0;

  virtual void enterFeature_relationship_part(SysMLv2GraphicalParser::Feature_relationship_partContext *ctx) = 0;
  virtual void exitFeature_relationship_part(SysMLv2GraphicalParser::Feature_relationship_partContext *ctx) = 0;

  virtual void enterChaining_part(SysMLv2GraphicalParser::Chaining_partContext *ctx) = 0;
  virtual void exitChaining_part(SysMLv2GraphicalParser::Chaining_partContext *ctx) = 0;

  virtual void enterInverting_part(SysMLv2GraphicalParser::Inverting_partContext *ctx) = 0;
  virtual void exitInverting_part(SysMLv2GraphicalParser::Inverting_partContext *ctx) = 0;

  virtual void enterType_featuring_part(SysMLv2GraphicalParser::Type_featuring_partContext *ctx) = 0;
  virtual void exitType_featuring_part(SysMLv2GraphicalParser::Type_featuring_partContext *ctx) = 0;

  virtual void enterFeature_specialization_part(SysMLv2GraphicalParser::Feature_specialization_partContext *ctx) = 0;
  virtual void exitFeature_specialization_part(SysMLv2GraphicalParser::Feature_specialization_partContext *ctx) = 0;

  virtual void enterMultiplicity_modifier(SysMLv2GraphicalParser::Multiplicity_modifierContext *ctx) = 0;
  virtual void exitMultiplicity_modifier(SysMLv2GraphicalParser::Multiplicity_modifierContext *ctx) = 0;

  virtual void enterFeature_specialization(SysMLv2GraphicalParser::Feature_specializationContext *ctx) = 0;
  virtual void exitFeature_specialization(SysMLv2GraphicalParser::Feature_specializationContext *ctx) = 0;

  virtual void enterSubsettings(SysMLv2GraphicalParser::SubsettingsContext *ctx) = 0;
  virtual void exitSubsettings(SysMLv2GraphicalParser::SubsettingsContext *ctx) = 0;

  virtual void enterSubsets(SysMLv2GraphicalParser::SubsetsContext *ctx) = 0;
  virtual void exitSubsets(SysMLv2GraphicalParser::SubsetsContext *ctx) = 0;

  virtual void enterReferences(SysMLv2GraphicalParser::ReferencesContext *ctx) = 0;
  virtual void exitReferences(SysMLv2GraphicalParser::ReferencesContext *ctx) = 0;

  virtual void enterCrosses(SysMLv2GraphicalParser::CrossesContext *ctx) = 0;
  virtual void exitCrosses(SysMLv2GraphicalParser::CrossesContext *ctx) = 0;

  virtual void enterRedefinitions(SysMLv2GraphicalParser::RedefinitionsContext *ctx) = 0;
  virtual void exitRedefinitions(SysMLv2GraphicalParser::RedefinitionsContext *ctx) = 0;

  virtual void enterRedefines(SysMLv2GraphicalParser::RedefinesContext *ctx) = 0;
  virtual void exitRedefines(SysMLv2GraphicalParser::RedefinesContext *ctx) = 0;

  virtual void enterFeature_typing(SysMLv2GraphicalParser::Feature_typingContext *ctx) = 0;
  virtual void exitFeature_typing(SysMLv2GraphicalParser::Feature_typingContext *ctx) = 0;

  virtual void enterOwned_feature_typing(SysMLv2GraphicalParser::Owned_feature_typingContext *ctx) = 0;
  virtual void exitOwned_feature_typing(SysMLv2GraphicalParser::Owned_feature_typingContext *ctx) = 0;

  virtual void enterSubsetting(SysMLv2GraphicalParser::SubsettingContext *ctx) = 0;
  virtual void exitSubsetting(SysMLv2GraphicalParser::SubsettingContext *ctx) = 0;

  virtual void enterOwned_subsetting(SysMLv2GraphicalParser::Owned_subsettingContext *ctx) = 0;
  virtual void exitOwned_subsetting(SysMLv2GraphicalParser::Owned_subsettingContext *ctx) = 0;

  virtual void enterOwned_reference_subsetting(SysMLv2GraphicalParser::Owned_reference_subsettingContext *ctx) = 0;
  virtual void exitOwned_reference_subsetting(SysMLv2GraphicalParser::Owned_reference_subsettingContext *ctx) = 0;

  virtual void enterOwned_cross_subsetting(SysMLv2GraphicalParser::Owned_cross_subsettingContext *ctx) = 0;
  virtual void exitOwned_cross_subsetting(SysMLv2GraphicalParser::Owned_cross_subsettingContext *ctx) = 0;

  virtual void enterRedefinition(SysMLv2GraphicalParser::RedefinitionContext *ctx) = 0;
  virtual void exitRedefinition(SysMLv2GraphicalParser::RedefinitionContext *ctx) = 0;

  virtual void enterOwned_redefinition(SysMLv2GraphicalParser::Owned_redefinitionContext *ctx) = 0;
  virtual void exitOwned_redefinition(SysMLv2GraphicalParser::Owned_redefinitionContext *ctx) = 0;

  virtual void enterOwned_feature_chain(SysMLv2GraphicalParser::Owned_feature_chainContext *ctx) = 0;
  virtual void exitOwned_feature_chain(SysMLv2GraphicalParser::Owned_feature_chainContext *ctx) = 0;

  virtual void enterFeature_chain(SysMLv2GraphicalParser::Feature_chainContext *ctx) = 0;
  virtual void exitFeature_chain(SysMLv2GraphicalParser::Feature_chainContext *ctx) = 0;

  virtual void enterOwned_feature_chaining(SysMLv2GraphicalParser::Owned_feature_chainingContext *ctx) = 0;
  virtual void exitOwned_feature_chaining(SysMLv2GraphicalParser::Owned_feature_chainingContext *ctx) = 0;

  virtual void enterFeature_inverting(SysMLv2GraphicalParser::Feature_invertingContext *ctx) = 0;
  virtual void exitFeature_inverting(SysMLv2GraphicalParser::Feature_invertingContext *ctx) = 0;

  virtual void enterOwned_feature_inverting(SysMLv2GraphicalParser::Owned_feature_invertingContext *ctx) = 0;
  virtual void exitOwned_feature_inverting(SysMLv2GraphicalParser::Owned_feature_invertingContext *ctx) = 0;

  virtual void enterType_featuring(SysMLv2GraphicalParser::Type_featuringContext *ctx) = 0;
  virtual void exitType_featuring(SysMLv2GraphicalParser::Type_featuringContext *ctx) = 0;

  virtual void enterOwned_type_featuring(SysMLv2GraphicalParser::Owned_type_featuringContext *ctx) = 0;
  virtual void exitOwned_type_featuring(SysMLv2GraphicalParser::Owned_type_featuringContext *ctx) = 0;

  virtual void enterData_type(SysMLv2GraphicalParser::Data_typeContext *ctx) = 0;
  virtual void exitData_type(SysMLv2GraphicalParser::Data_typeContext *ctx) = 0;

  virtual void enterClass(SysMLv2GraphicalParser::ClassContext *ctx) = 0;
  virtual void exitClass(SysMLv2GraphicalParser::ClassContext *ctx) = 0;

  virtual void enterStructure(SysMLv2GraphicalParser::StructureContext *ctx) = 0;
  virtual void exitStructure(SysMLv2GraphicalParser::StructureContext *ctx) = 0;

  virtual void enterAssociation(SysMLv2GraphicalParser::AssociationContext *ctx) = 0;
  virtual void exitAssociation(SysMLv2GraphicalParser::AssociationContext *ctx) = 0;

  virtual void enterAssociation_structure(SysMLv2GraphicalParser::Association_structureContext *ctx) = 0;
  virtual void exitAssociation_structure(SysMLv2GraphicalParser::Association_structureContext *ctx) = 0;

  virtual void enterConnector(SysMLv2GraphicalParser::ConnectorContext *ctx) = 0;
  virtual void exitConnector(SysMLv2GraphicalParser::ConnectorContext *ctx) = 0;

  virtual void enterConnector_declaration(SysMLv2GraphicalParser::Connector_declarationContext *ctx) = 0;
  virtual void exitConnector_declaration(SysMLv2GraphicalParser::Connector_declarationContext *ctx) = 0;

  virtual void enterBinary_connector_declaration(SysMLv2GraphicalParser::Binary_connector_declarationContext *ctx) = 0;
  virtual void exitBinary_connector_declaration(SysMLv2GraphicalParser::Binary_connector_declarationContext *ctx) = 0;

  virtual void enterNary_connector_declaration(SysMLv2GraphicalParser::Nary_connector_declarationContext *ctx) = 0;
  virtual void exitNary_connector_declaration(SysMLv2GraphicalParser::Nary_connector_declarationContext *ctx) = 0;

  virtual void enterBinding_connector(SysMLv2GraphicalParser::Binding_connectorContext *ctx) = 0;
  virtual void exitBinding_connector(SysMLv2GraphicalParser::Binding_connectorContext *ctx) = 0;

  virtual void enterBinding_connector_declaration(SysMLv2GraphicalParser::Binding_connector_declarationContext *ctx) = 0;
  virtual void exitBinding_connector_declaration(SysMLv2GraphicalParser::Binding_connector_declarationContext *ctx) = 0;

  virtual void enterSuccession(SysMLv2GraphicalParser::SuccessionContext *ctx) = 0;
  virtual void exitSuccession(SysMLv2GraphicalParser::SuccessionContext *ctx) = 0;

  virtual void enterSuccession_declaration(SysMLv2GraphicalParser::Succession_declarationContext *ctx) = 0;
  virtual void exitSuccession_declaration(SysMLv2GraphicalParser::Succession_declarationContext *ctx) = 0;

  virtual void enterBehavior(SysMLv2GraphicalParser::BehaviorContext *ctx) = 0;
  virtual void exitBehavior(SysMLv2GraphicalParser::BehaviorContext *ctx) = 0;

  virtual void enterStep(SysMLv2GraphicalParser::StepContext *ctx) = 0;
  virtual void exitStep(SysMLv2GraphicalParser::StepContext *ctx) = 0;

  virtual void enterFunction(SysMLv2GraphicalParser::FunctionContext *ctx) = 0;
  virtual void exitFunction(SysMLv2GraphicalParser::FunctionContext *ctx) = 0;

  virtual void enterFunction_body(SysMLv2GraphicalParser::Function_bodyContext *ctx) = 0;
  virtual void exitFunction_body(SysMLv2GraphicalParser::Function_bodyContext *ctx) = 0;

  virtual void enterFunction_body_part(SysMLv2GraphicalParser::Function_body_partContext *ctx) = 0;
  virtual void exitFunction_body_part(SysMLv2GraphicalParser::Function_body_partContext *ctx) = 0;

  virtual void enterReturn_feature_member(SysMLv2GraphicalParser::Return_feature_memberContext *ctx) = 0;
  virtual void exitReturn_feature_member(SysMLv2GraphicalParser::Return_feature_memberContext *ctx) = 0;

  virtual void enterExpression(SysMLv2GraphicalParser::ExpressionContext *ctx) = 0;
  virtual void exitExpression(SysMLv2GraphicalParser::ExpressionContext *ctx) = 0;

  virtual void enterPredicate(SysMLv2GraphicalParser::PredicateContext *ctx) = 0;
  virtual void exitPredicate(SysMLv2GraphicalParser::PredicateContext *ctx) = 0;

  virtual void enterBoolean_expression(SysMLv2GraphicalParser::Boolean_expressionContext *ctx) = 0;
  virtual void exitBoolean_expression(SysMLv2GraphicalParser::Boolean_expressionContext *ctx) = 0;

  virtual void enterInvariant(SysMLv2GraphicalParser::InvariantContext *ctx) = 0;
  virtual void exitInvariant(SysMLv2GraphicalParser::InvariantContext *ctx) = 0;

  virtual void enterOwned_expression_reference_member(SysMLv2GraphicalParser::Owned_expression_reference_memberContext *ctx) = 0;
  virtual void exitOwned_expression_reference_member(SysMLv2GraphicalParser::Owned_expression_reference_memberContext *ctx) = 0;

  virtual void enterOwned_expression_reference(SysMLv2GraphicalParser::Owned_expression_referenceContext *ctx) = 0;
  virtual void exitOwned_expression_reference(SysMLv2GraphicalParser::Owned_expression_referenceContext *ctx) = 0;

  virtual void enterOwned_expression_member(SysMLv2GraphicalParser::Owned_expression_memberContext *ctx) = 0;
  virtual void exitOwned_expression_member(SysMLv2GraphicalParser::Owned_expression_memberContext *ctx) = 0;

  virtual void enterSelectExpr(SysMLv2GraphicalParser::SelectExprContext *ctx) = 0;
  virtual void exitSelectExpr(SysMLv2GraphicalParser::SelectExprContext *ctx) = 0;

  virtual void enterCollectExpr(SysMLv2GraphicalParser::CollectExprContext *ctx) = 0;
  virtual void exitCollectExpr(SysMLv2GraphicalParser::CollectExprContext *ctx) = 0;

  virtual void enterBinaryExpr(SysMLv2GraphicalParser::BinaryExprContext *ctx) = 0;
  virtual void exitBinaryExpr(SysMLv2GraphicalParser::BinaryExprContext *ctx) = 0;

  virtual void enterExtentExpr(SysMLv2GraphicalParser::ExtentExprContext *ctx) = 0;
  virtual void exitExtentExpr(SysMLv2GraphicalParser::ExtentExprContext *ctx) = 0;

  virtual void enterConditionalExpr(SysMLv2GraphicalParser::ConditionalExprContext *ctx) = 0;
  virtual void exitConditionalExpr(SysMLv2GraphicalParser::ConditionalExprContext *ctx) = 0;

  virtual void enterUnaryExpr(SysMLv2GraphicalParser::UnaryExprContext *ctx) = 0;
  virtual void exitUnaryExpr(SysMLv2GraphicalParser::UnaryExprContext *ctx) = 0;

  virtual void enterIndexExpr(SysMLv2GraphicalParser::IndexExprContext *ctx) = 0;
  virtual void exitIndexExpr(SysMLv2GraphicalParser::IndexExprContext *ctx) = 0;

  virtual void enterBaseExpr(SysMLv2GraphicalParser::BaseExprContext *ctx) = 0;
  virtual void exitBaseExpr(SysMLv2GraphicalParser::BaseExprContext *ctx) = 0;

  virtual void enterFeatureChainExpr(SysMLv2GraphicalParser::FeatureChainExprContext *ctx) = 0;
  virtual void exitFeatureChainExpr(SysMLv2GraphicalParser::FeatureChainExprContext *ctx) = 0;

  virtual void enterBracketExpr(SysMLv2GraphicalParser::BracketExprContext *ctx) = 0;
  virtual void exitBracketExpr(SysMLv2GraphicalParser::BracketExprContext *ctx) = 0;

  virtual void enterMetaclassificationExpr(SysMLv2GraphicalParser::MetaclassificationExprContext *ctx) = 0;
  virtual void exitMetaclassificationExpr(SysMLv2GraphicalParser::MetaclassificationExprContext *ctx) = 0;

  virtual void enterClassificationExpr(SysMLv2GraphicalParser::ClassificationExprContext *ctx) = 0;
  virtual void exitClassificationExpr(SysMLv2GraphicalParser::ClassificationExprContext *ctx) = 0;

  virtual void enterSequenceExpr(SysMLv2GraphicalParser::SequenceExprContext *ctx) = 0;
  virtual void exitSequenceExpr(SysMLv2GraphicalParser::SequenceExprContext *ctx) = 0;

  virtual void enterFunctionOperationExpr(SysMLv2GraphicalParser::FunctionOperationExprContext *ctx) = 0;
  virtual void exitFunctionOperationExpr(SysMLv2GraphicalParser::FunctionOperationExprContext *ctx) = 0;

  virtual void enterFunction_operation_arguments(SysMLv2GraphicalParser::Function_operation_argumentsContext *ctx) = 0;
  virtual void exitFunction_operation_arguments(SysMLv2GraphicalParser::Function_operation_argumentsContext *ctx) = 0;

  virtual void enterType_reference_member(SysMLv2GraphicalParser::Type_reference_memberContext *ctx) = 0;
  virtual void exitType_reference_member(SysMLv2GraphicalParser::Type_reference_memberContext *ctx) = 0;

  virtual void enterType_result_member(SysMLv2GraphicalParser::Type_result_memberContext *ctx) = 0;
  virtual void exitType_result_member(SysMLv2GraphicalParser::Type_result_memberContext *ctx) = 0;

  virtual void enterType_reference(SysMLv2GraphicalParser::Type_referenceContext *ctx) = 0;
  virtual void exitType_reference(SysMLv2GraphicalParser::Type_referenceContext *ctx) = 0;

  virtual void enterReference_typing(SysMLv2GraphicalParser::Reference_typingContext *ctx) = 0;
  virtual void exitReference_typing(SysMLv2GraphicalParser::Reference_typingContext *ctx) = 0;

  virtual void enterSequence_expression(SysMLv2GraphicalParser::Sequence_expressionContext *ctx) = 0;
  virtual void exitSequence_expression(SysMLv2GraphicalParser::Sequence_expressionContext *ctx) = 0;

  virtual void enterSequence_expression_list(SysMLv2GraphicalParser::Sequence_expression_listContext *ctx) = 0;
  virtual void exitSequence_expression_list(SysMLv2GraphicalParser::Sequence_expression_listContext *ctx) = 0;

  virtual void enterSequence_expression_list_member(SysMLv2GraphicalParser::Sequence_expression_list_memberContext *ctx) = 0;
  virtual void exitSequence_expression_list_member(SysMLv2GraphicalParser::Sequence_expression_list_memberContext *ctx) = 0;

  virtual void enterFunction_reference(SysMLv2GraphicalParser::Function_referenceContext *ctx) = 0;
  virtual void exitFunction_reference(SysMLv2GraphicalParser::Function_referenceContext *ctx) = 0;

  virtual void enterBase_expression(SysMLv2GraphicalParser::Base_expressionContext *ctx) = 0;
  virtual void exitBase_expression(SysMLv2GraphicalParser::Base_expressionContext *ctx) = 0;

  virtual void enterNull_expression(SysMLv2GraphicalParser::Null_expressionContext *ctx) = 0;
  virtual void exitNull_expression(SysMLv2GraphicalParser::Null_expressionContext *ctx) = 0;

  virtual void enterFeature_reference_expression(SysMLv2GraphicalParser::Feature_reference_expressionContext *ctx) = 0;
  virtual void exitFeature_reference_expression(SysMLv2GraphicalParser::Feature_reference_expressionContext *ctx) = 0;

  virtual void enterFeature_reference_member(SysMLv2GraphicalParser::Feature_reference_memberContext *ctx) = 0;
  virtual void exitFeature_reference_member(SysMLv2GraphicalParser::Feature_reference_memberContext *ctx) = 0;

  virtual void enterFeature_reference(SysMLv2GraphicalParser::Feature_referenceContext *ctx) = 0;
  virtual void exitFeature_reference(SysMLv2GraphicalParser::Feature_referenceContext *ctx) = 0;

  virtual void enterMetadata_access_expression(SysMLv2GraphicalParser::Metadata_access_expressionContext *ctx) = 0;
  virtual void exitMetadata_access_expression(SysMLv2GraphicalParser::Metadata_access_expressionContext *ctx) = 0;

  virtual void enterInvocation_expression(SysMLv2GraphicalParser::Invocation_expressionContext *ctx) = 0;
  virtual void exitInvocation_expression(SysMLv2GraphicalParser::Invocation_expressionContext *ctx) = 0;

  virtual void enterInternal_invocation_expression(SysMLv2GraphicalParser::Internal_invocation_expressionContext *ctx) = 0;
  virtual void exitInternal_invocation_expression(SysMLv2GraphicalParser::Internal_invocation_expressionContext *ctx) = 0;

  virtual void enterConstructor_expression(SysMLv2GraphicalParser::Constructor_expressionContext *ctx) = 0;
  virtual void exitConstructor_expression(SysMLv2GraphicalParser::Constructor_expressionContext *ctx) = 0;

  virtual void enterArgument_list(SysMLv2GraphicalParser::Argument_listContext *ctx) = 0;
  virtual void exitArgument_list(SysMLv2GraphicalParser::Argument_listContext *ctx) = 0;

  virtual void enterPositional_argument_list(SysMLv2GraphicalParser::Positional_argument_listContext *ctx) = 0;
  virtual void exitPositional_argument_list(SysMLv2GraphicalParser::Positional_argument_listContext *ctx) = 0;

  virtual void enterNamed_argument_list(SysMLv2GraphicalParser::Named_argument_listContext *ctx) = 0;
  virtual void exitNamed_argument_list(SysMLv2GraphicalParser::Named_argument_listContext *ctx) = 0;

  virtual void enterNamed_argument_member(SysMLv2GraphicalParser::Named_argument_memberContext *ctx) = 0;
  virtual void exitNamed_argument_member(SysMLv2GraphicalParser::Named_argument_memberContext *ctx) = 0;

  virtual void enterNamed_argument(SysMLv2GraphicalParser::Named_argumentContext *ctx) = 0;
  virtual void exitNamed_argument(SysMLv2GraphicalParser::Named_argumentContext *ctx) = 0;

  virtual void enterParameter_redefinition(SysMLv2GraphicalParser::Parameter_redefinitionContext *ctx) = 0;
  virtual void exitParameter_redefinition(SysMLv2GraphicalParser::Parameter_redefinitionContext *ctx) = 0;

  virtual void enterBody_expression(SysMLv2GraphicalParser::Body_expressionContext *ctx) = 0;
  virtual void exitBody_expression(SysMLv2GraphicalParser::Body_expressionContext *ctx) = 0;

  virtual void enterExpression_body_member(SysMLv2GraphicalParser::Expression_body_memberContext *ctx) = 0;
  virtual void exitExpression_body_member(SysMLv2GraphicalParser::Expression_body_memberContext *ctx) = 0;

  virtual void enterLiteral_expression(SysMLv2GraphicalParser::Literal_expressionContext *ctx) = 0;
  virtual void exitLiteral_expression(SysMLv2GraphicalParser::Literal_expressionContext *ctx) = 0;

  virtual void enterLiteral_boolean(SysMLv2GraphicalParser::Literal_booleanContext *ctx) = 0;
  virtual void exitLiteral_boolean(SysMLv2GraphicalParser::Literal_booleanContext *ctx) = 0;

  virtual void enterBoolean_value(SysMLv2GraphicalParser::Boolean_valueContext *ctx) = 0;
  virtual void exitBoolean_value(SysMLv2GraphicalParser::Boolean_valueContext *ctx) = 0;

  virtual void enterLiteral_string(SysMLv2GraphicalParser::Literal_stringContext *ctx) = 0;
  virtual void exitLiteral_string(SysMLv2GraphicalParser::Literal_stringContext *ctx) = 0;

  virtual void enterLiteral_integer(SysMLv2GraphicalParser::Literal_integerContext *ctx) = 0;
  virtual void exitLiteral_integer(SysMLv2GraphicalParser::Literal_integerContext *ctx) = 0;

  virtual void enterLiteral_real(SysMLv2GraphicalParser::Literal_realContext *ctx) = 0;
  virtual void exitLiteral_real(SysMLv2GraphicalParser::Literal_realContext *ctx) = 0;

  virtual void enterReal_value(SysMLv2GraphicalParser::Real_valueContext *ctx) = 0;
  virtual void exitReal_value(SysMLv2GraphicalParser::Real_valueContext *ctx) = 0;

  virtual void enterLiteral_infinity(SysMLv2GraphicalParser::Literal_infinityContext *ctx) = 0;
  virtual void exitLiteral_infinity(SysMLv2GraphicalParser::Literal_infinityContext *ctx) = 0;

  virtual void enterInteraction(SysMLv2GraphicalParser::InteractionContext *ctx) = 0;
  virtual void exitInteraction(SysMLv2GraphicalParser::InteractionContext *ctx) = 0;

  virtual void enterItem_flow(SysMLv2GraphicalParser::Item_flowContext *ctx) = 0;
  virtual void exitItem_flow(SysMLv2GraphicalParser::Item_flowContext *ctx) = 0;

  virtual void enterSuccession_item_flow(SysMLv2GraphicalParser::Succession_item_flowContext *ctx) = 0;
  virtual void exitSuccession_item_flow(SysMLv2GraphicalParser::Succession_item_flowContext *ctx) = 0;

  virtual void enterItem_flow_declaration(SysMLv2GraphicalParser::Item_flow_declarationContext *ctx) = 0;
  virtual void exitItem_flow_declaration(SysMLv2GraphicalParser::Item_flow_declarationContext *ctx) = 0;

  virtual void enterItem_feature_member(SysMLv2GraphicalParser::Item_feature_memberContext *ctx) = 0;
  virtual void exitItem_feature_member(SysMLv2GraphicalParser::Item_feature_memberContext *ctx) = 0;

  virtual void enterItem_feature(SysMLv2GraphicalParser::Item_featureContext *ctx) = 0;
  virtual void exitItem_feature(SysMLv2GraphicalParser::Item_featureContext *ctx) = 0;

  virtual void enterItem_feature_specialization_part(SysMLv2GraphicalParser::Item_feature_specialization_partContext *ctx) = 0;
  virtual void exitItem_feature_specialization_part(SysMLv2GraphicalParser::Item_feature_specialization_partContext *ctx) = 0;

  virtual void enterItem_flow_end_member(SysMLv2GraphicalParser::Item_flow_end_memberContext *ctx) = 0;
  virtual void exitItem_flow_end_member(SysMLv2GraphicalParser::Item_flow_end_memberContext *ctx) = 0;

  virtual void enterItem_flow_end(SysMLv2GraphicalParser::Item_flow_endContext *ctx) = 0;
  virtual void exitItem_flow_end(SysMLv2GraphicalParser::Item_flow_endContext *ctx) = 0;

  virtual void enterItem_flow_feature_member(SysMLv2GraphicalParser::Item_flow_feature_memberContext *ctx) = 0;
  virtual void exitItem_flow_feature_member(SysMLv2GraphicalParser::Item_flow_feature_memberContext *ctx) = 0;

  virtual void enterItem_flow_feature(SysMLv2GraphicalParser::Item_flow_featureContext *ctx) = 0;
  virtual void exitItem_flow_feature(SysMLv2GraphicalParser::Item_flow_featureContext *ctx) = 0;

  virtual void enterItem_flow_redefinition(SysMLv2GraphicalParser::Item_flow_redefinitionContext *ctx) = 0;
  virtual void exitItem_flow_redefinition(SysMLv2GraphicalParser::Item_flow_redefinitionContext *ctx) = 0;

  virtual void enterValue_part(SysMLv2GraphicalParser::Value_partContext *ctx) = 0;
  virtual void exitValue_part(SysMLv2GraphicalParser::Value_partContext *ctx) = 0;

  virtual void enterFeature_value(SysMLv2GraphicalParser::Feature_valueContext *ctx) = 0;
  virtual void exitFeature_value(SysMLv2GraphicalParser::Feature_valueContext *ctx) = 0;

  virtual void enterFeature_assignment(SysMLv2GraphicalParser::Feature_assignmentContext *ctx) = 0;
  virtual void exitFeature_assignment(SysMLv2GraphicalParser::Feature_assignmentContext *ctx) = 0;

  virtual void enterMultiplicity(SysMLv2GraphicalParser::MultiplicityContext *ctx) = 0;
  virtual void exitMultiplicity(SysMLv2GraphicalParser::MultiplicityContext *ctx) = 0;

  virtual void enterMultiplicity_subset(SysMLv2GraphicalParser::Multiplicity_subsetContext *ctx) = 0;
  virtual void exitMultiplicity_subset(SysMLv2GraphicalParser::Multiplicity_subsetContext *ctx) = 0;

  virtual void enterOwned_multiplicity_range(SysMLv2GraphicalParser::Owned_multiplicity_rangeContext *ctx) = 0;
  virtual void exitOwned_multiplicity_range(SysMLv2GraphicalParser::Owned_multiplicity_rangeContext *ctx) = 0;

  virtual void enterMultiplicity_bounds(SysMLv2GraphicalParser::Multiplicity_boundsContext *ctx) = 0;
  virtual void exitMultiplicity_bounds(SysMLv2GraphicalParser::Multiplicity_boundsContext *ctx) = 0;

  virtual void enterMultiplicity_expression_member(SysMLv2GraphicalParser::Multiplicity_expression_memberContext *ctx) = 0;
  virtual void exitMultiplicity_expression_member(SysMLv2GraphicalParser::Multiplicity_expression_memberContext *ctx) = 0;

  virtual void enterInternal_multiplicity_expression_member(SysMLv2GraphicalParser::Internal_multiplicity_expression_memberContext *ctx) = 0;
  virtual void exitInternal_multiplicity_expression_member(SysMLv2GraphicalParser::Internal_multiplicity_expression_memberContext *ctx) = 0;

  virtual void enterPrefix_metadata_feature(SysMLv2GraphicalParser::Prefix_metadata_featureContext *ctx) = 0;
  virtual void exitPrefix_metadata_feature(SysMLv2GraphicalParser::Prefix_metadata_featureContext *ctx) = 0;

  virtual void enterMetadata_feature(SysMLv2GraphicalParser::Metadata_featureContext *ctx) = 0;
  virtual void exitMetadata_feature(SysMLv2GraphicalParser::Metadata_featureContext *ctx) = 0;

  virtual void enterMetadata_feature_declaration(SysMLv2GraphicalParser::Metadata_feature_declarationContext *ctx) = 0;
  virtual void exitMetadata_feature_declaration(SysMLv2GraphicalParser::Metadata_feature_declarationContext *ctx) = 0;

  virtual void enterMetadata_body_element(SysMLv2GraphicalParser::Metadata_body_elementContext *ctx) = 0;
  virtual void exitMetadata_body_element(SysMLv2GraphicalParser::Metadata_body_elementContext *ctx) = 0;

  virtual void enterMetadata_body_feature_member(SysMLv2GraphicalParser::Metadata_body_feature_memberContext *ctx) = 0;
  virtual void exitMetadata_body_feature_member(SysMLv2GraphicalParser::Metadata_body_feature_memberContext *ctx) = 0;

  virtual void enterMetadata_body_feature(SysMLv2GraphicalParser::Metadata_body_featureContext *ctx) = 0;
  virtual void exitMetadata_body_feature(SysMLv2GraphicalParser::Metadata_body_featureContext *ctx) = 0;

  virtual void enterLibrary_package(SysMLv2GraphicalParser::Library_packageContext *ctx) = 0;
  virtual void exitLibrary_package(SysMLv2GraphicalParser::Library_packageContext *ctx) = 0;

  virtual void enterPackage_declaration(SysMLv2GraphicalParser::Package_declarationContext *ctx) = 0;
  virtual void exitPackage_declaration(SysMLv2GraphicalParser::Package_declarationContext *ctx) = 0;

  virtual void enterElement_filter_member(SysMLv2GraphicalParser::Element_filter_memberContext *ctx) = 0;
  virtual void exitElement_filter_member(SysMLv2GraphicalParser::Element_filter_memberContext *ctx) = 0;

  virtual void enterMeta_assignment(SysMLv2GraphicalParser::Meta_assignmentContext *ctx) = 0;
  virtual void exitMeta_assignment(SysMLv2GraphicalParser::Meta_assignmentContext *ctx) = 0;

  virtual void enterTyped_by_operator(SysMLv2GraphicalParser::Typed_by_operatorContext *ctx) = 0;
  virtual void exitTyped_by_operator(SysMLv2GraphicalParser::Typed_by_operatorContext *ctx) = 0;

  virtual void enterSpecializes_operator(SysMLv2GraphicalParser::Specializes_operatorContext *ctx) = 0;
  virtual void exitSpecializes_operator(SysMLv2GraphicalParser::Specializes_operatorContext *ctx) = 0;

  virtual void enterSubsets_operator(SysMLv2GraphicalParser::Subsets_operatorContext *ctx) = 0;
  virtual void exitSubsets_operator(SysMLv2GraphicalParser::Subsets_operatorContext *ctx) = 0;

  virtual void enterReferences_operator(SysMLv2GraphicalParser::References_operatorContext *ctx) = 0;
  virtual void exitReferences_operator(SysMLv2GraphicalParser::References_operatorContext *ctx) = 0;

  virtual void enterRedefines_operator(SysMLv2GraphicalParser::Redefines_operatorContext *ctx) = 0;
  virtual void exitRedefines_operator(SysMLv2GraphicalParser::Redefines_operatorContext *ctx) = 0;

  virtual void enterConjugates_operator(SysMLv2GraphicalParser::Conjugates_operatorContext *ctx) = 0;
  virtual void exitConjugates_operator(SysMLv2GraphicalParser::Conjugates_operatorContext *ctx) = 0;

  virtual void enterCrosses_operator(SysMLv2GraphicalParser::Crosses_operatorContext *ctx) = 0;
  virtual void exitCrosses_operator(SysMLv2GraphicalParser::Crosses_operatorContext *ctx) = 0;


};

