
    #include <sysmlv2/sysmlv2file_global.h>


    #include <sysmlv2/sysmlv2file_global.h>


    #include <sysmlv2/sysmlv2file_global.h>


// Generated from filehandling/resources/grammars/SysMLv2Graphical.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"
#include <sysmlv2/graphical/parser/SysMLv2GraphicalListener.h>


/**
 * This class provides an empty implementation of SysMLv2GraphicalListener,
 * which can be extended to create a listener which only needs to handle a subset
 * of the available methods.
 */
class SYSMLV2FILE_EXPORT SysMLv2GraphicalBaseListener : public SysMLv2GraphicalListener {
public:

  virtual void enterDiagram_file(SysMLv2GraphicalParser::Diagram_fileContext * /*ctx*/) override { }
  virtual void exitDiagram_file(SysMLv2GraphicalParser::Diagram_fileContext * /*ctx*/) override { }

  virtual void enterDiagram(SysMLv2GraphicalParser::DiagramContext * /*ctx*/) override { }
  virtual void exitDiagram(SysMLv2GraphicalParser::DiagramContext * /*ctx*/) override { }

  virtual void enterElement_id(SysMLv2GraphicalParser::Element_idContext * /*ctx*/) override { }
  virtual void exitElement_id(SysMLv2GraphicalParser::Element_idContext * /*ctx*/) override { }

  virtual void enterLayout_info(SysMLv2GraphicalParser::Layout_infoContext * /*ctx*/) override { }
  virtual void exitLayout_info(SysMLv2GraphicalParser::Layout_infoContext * /*ctx*/) override { }

  virtual void enterLayout_value(SysMLv2GraphicalParser::Layout_valueContext * /*ctx*/) override { }
  virtual void exitLayout_value(SysMLv2GraphicalParser::Layout_valueContext * /*ctx*/) override { }

  virtual void enterEdge_ends(SysMLv2GraphicalParser::Edge_endsContext * /*ctx*/) override { }
  virtual void exitEdge_ends(SysMLv2GraphicalParser::Edge_endsContext * /*ctx*/) override { }

  virtual void enterEdge_end(SysMLv2GraphicalParser::Edge_endContext * /*ctx*/) override { }
  virtual void exitEdge_end(SysMLv2GraphicalParser::Edge_endContext * /*ctx*/) override { }

  virtual void enterElement_graphical(SysMLv2GraphicalParser::Element_graphicalContext * /*ctx*/) override { }
  virtual void exitElement_graphical(SysMLv2GraphicalParser::Element_graphicalContext * /*ctx*/) override { }

  virtual void enterCompartment(SysMLv2GraphicalParser::CompartmentContext * /*ctx*/) override { }
  virtual void exitCompartment(SysMLv2GraphicalParser::CompartmentContext * /*ctx*/) override { }

  virtual void enterGeneral_compartment(SysMLv2GraphicalParser::General_compartmentContext * /*ctx*/) override { }
  virtual void exitGeneral_compartment(SysMLv2GraphicalParser::General_compartmentContext * /*ctx*/) override { }

  virtual void enterGeneral_view(SysMLv2GraphicalParser::General_viewContext * /*ctx*/) override { }
  virtual void exitGeneral_view(SysMLv2GraphicalParser::General_viewContext * /*ctx*/) override { }

  virtual void enterEllipsis_at_lower_left_corner(SysMLv2GraphicalParser::Ellipsis_at_lower_left_cornerContext * /*ctx*/) override { }
  virtual void exitEllipsis_at_lower_left_corner(SysMLv2GraphicalParser::Ellipsis_at_lower_left_cornerContext * /*ctx*/) override { }

  virtual void enterGeneral_element(SysMLv2GraphicalParser::General_elementContext * /*ctx*/) override { }
  virtual void exitGeneral_element(SysMLv2GraphicalParser::General_elementContext * /*ctx*/) override { }

  virtual void enterElement_node(SysMLv2GraphicalParser::Element_nodeContext * /*ctx*/) override { }
  virtual void exitElement_node(SysMLv2GraphicalParser::Element_nodeContext * /*ctx*/) override { }

  virtual void enterRel_name(SysMLv2GraphicalParser::Rel_nameContext * /*ctx*/) override { }
  virtual void exitRel_name(SysMLv2GraphicalParser::Rel_nameContext * /*ctx*/) override { }

  virtual void enterDependencies_and_annotations_element(SysMLv2GraphicalParser::Dependencies_and_annotations_elementContext * /*ctx*/) override { }
  virtual void exitDependencies_and_annotations_element(SysMLv2GraphicalParser::Dependencies_and_annotations_elementContext * /*ctx*/) override { }

  virtual void enterDependencies_element(SysMLv2GraphicalParser::Dependencies_elementContext * /*ctx*/) override { }
  virtual void exitDependencies_element(SysMLv2GraphicalParser::Dependencies_elementContext * /*ctx*/) override { }

  virtual void enterBinary_dependency(SysMLv2GraphicalParser::Binary_dependencyContext * /*ctx*/) override { }
  virtual void exitBinary_dependency(SysMLv2GraphicalParser::Binary_dependencyContext * /*ctx*/) override { }

  virtual void enterN_ary_dependency(SysMLv2GraphicalParser::N_ary_dependencyContext * /*ctx*/) override { }
  virtual void exitN_ary_dependency(SysMLv2GraphicalParser::N_ary_dependencyContext * /*ctx*/) override { }

  virtual void enterN_ary_dependency_client_or_supplier_link(SysMLv2GraphicalParser::N_ary_dependency_client_or_supplier_linkContext * /*ctx*/) override { }
  virtual void exitN_ary_dependency_client_or_supplier_link(SysMLv2GraphicalParser::N_ary_dependency_client_or_supplier_linkContext * /*ctx*/) override { }

  virtual void enterN_ary_association_dot(SysMLv2GraphicalParser::N_ary_association_dotContext * /*ctx*/) override { }
  virtual void exitN_ary_association_dot(SysMLv2GraphicalParser::N_ary_association_dotContext * /*ctx*/) override { }

  virtual void enterN_ary_dependency_client_link(SysMLv2GraphicalParser::N_ary_dependency_client_linkContext * /*ctx*/) override { }
  virtual void exitN_ary_dependency_client_link(SysMLv2GraphicalParser::N_ary_dependency_client_linkContext * /*ctx*/) override { }

  virtual void enterN_ary_dependency_supplier_link(SysMLv2GraphicalParser::N_ary_dependency_supplier_linkContext * /*ctx*/) override { }
  virtual void exitN_ary_dependency_supplier_link(SysMLv2GraphicalParser::N_ary_dependency_supplier_linkContext * /*ctx*/) override { }

  virtual void enterAnnotation_node(SysMLv2GraphicalParser::Annotation_nodeContext * /*ctx*/) override { }
  virtual void exitAnnotation_node(SysMLv2GraphicalParser::Annotation_nodeContext * /*ctx*/) override { }

  virtual void enterText_block(SysMLv2GraphicalParser::Text_blockContext * /*ctx*/) override { }
  virtual void exitText_block(SysMLv2GraphicalParser::Text_blockContext * /*ctx*/) override { }

  virtual void enterComment_node(SysMLv2GraphicalParser::Comment_nodeContext * /*ctx*/) override { }
  virtual void exitComment_node(SysMLv2GraphicalParser::Comment_nodeContext * /*ctx*/) override { }

  virtual void enterComment_without_keyword(SysMLv2GraphicalParser::Comment_without_keywordContext * /*ctx*/) override { }
  virtual void exitComment_without_keyword(SysMLv2GraphicalParser::Comment_without_keywordContext * /*ctx*/) override { }

  virtual void enterComment_with_keyword(SysMLv2GraphicalParser::Comment_with_keywordContext * /*ctx*/) override { }
  virtual void exitComment_with_keyword(SysMLv2GraphicalParser::Comment_with_keywordContext * /*ctx*/) override { }

  virtual void enterDocumentation_node(SysMLv2GraphicalParser::Documentation_nodeContext * /*ctx*/) override { }
  virtual void exitDocumentation_node(SysMLv2GraphicalParser::Documentation_nodeContext * /*ctx*/) override { }

  virtual void enterDocumentation_compartment(SysMLv2GraphicalParser::Documentation_compartmentContext * /*ctx*/) override { }
  virtual void exitDocumentation_compartment(SysMLv2GraphicalParser::Documentation_compartmentContext * /*ctx*/) override { }

  virtual void enterTextual_representation_node(SysMLv2GraphicalParser::Textual_representation_nodeContext * /*ctx*/) override { }
  virtual void exitTextual_representation_node(SysMLv2GraphicalParser::Textual_representation_nodeContext * /*ctx*/) override { }

  virtual void enterLanguage_string(SysMLv2GraphicalParser::Language_stringContext * /*ctx*/) override { }
  virtual void exitLanguage_string(SysMLv2GraphicalParser::Language_stringContext * /*ctx*/) override { }

  virtual void enterAnnotation_link(SysMLv2GraphicalParser::Annotation_linkContext * /*ctx*/) override { }
  virtual void exitAnnotation_link(SysMLv2GraphicalParser::Annotation_linkContext * /*ctx*/) override { }

  virtual void enterAnnotated_element(SysMLv2GraphicalParser::Annotated_elementContext * /*ctx*/) override { }
  virtual void exitAnnotated_element(SysMLv2GraphicalParser::Annotated_elementContext * /*ctx*/) override { }

  virtual void enterGeneral_node(SysMLv2GraphicalParser::General_nodeContext * /*ctx*/) override { }
  virtual void exitGeneral_node(SysMLv2GraphicalParser::General_nodeContext * /*ctx*/) override { }

  virtual void enterNamespace_node(SysMLv2GraphicalParser::Namespace_nodeContext * /*ctx*/) override { }
  virtual void exitNamespace_node(SysMLv2GraphicalParser::Namespace_nodeContext * /*ctx*/) override { }

  virtual void enterPackage_node(SysMLv2GraphicalParser::Package_nodeContext * /*ctx*/) override { }
  virtual void exitPackage_node(SysMLv2GraphicalParser::Package_nodeContext * /*ctx*/) override { }

  virtual void enterPackage_with_name_inside(SysMLv2GraphicalParser::Package_with_name_insideContext * /*ctx*/) override { }
  virtual void exitPackage_with_name_inside(SysMLv2GraphicalParser::Package_with_name_insideContext * /*ctx*/) override { }

  virtual void enterPackage_with_name_in_tab(SysMLv2GraphicalParser::Package_with_name_in_tabContext * /*ctx*/) override { }
  virtual void exitPackage_with_name_in_tab(SysMLv2GraphicalParser::Package_with_name_in_tabContext * /*ctx*/) override { }

  virtual void enterImported_package_with_name_inside(SysMLv2GraphicalParser::Imported_package_with_name_insideContext * /*ctx*/) override { }
  virtual void exitImported_package_with_name_inside(SysMLv2GraphicalParser::Imported_package_with_name_insideContext * /*ctx*/) override { }

  virtual void enterImported_package_with_name_in_tab(SysMLv2GraphicalParser::Imported_package_with_name_in_tabContext * /*ctx*/) override { }
  virtual void exitImported_package_with_name_in_tab(SysMLv2GraphicalParser::Imported_package_with_name_in_tabContext * /*ctx*/) override { }

  virtual void enterPackage_compartment(SysMLv2GraphicalParser::Package_compartmentContext * /*ctx*/) override { }
  virtual void exitPackage_compartment(SysMLv2GraphicalParser::Package_compartmentContext * /*ctx*/) override { }

  virtual void enterPackages_compartment(SysMLv2GraphicalParser::Packages_compartmentContext * /*ctx*/) override { }
  virtual void exitPackages_compartment(SysMLv2GraphicalParser::Packages_compartmentContext * /*ctx*/) override { }

  virtual void enterPackages_compartment_contents(SysMLv2GraphicalParser::Packages_compartment_contentsContext * /*ctx*/) override { }
  virtual void exitPackages_compartment_contents(SysMLv2GraphicalParser::Packages_compartment_contentsContext * /*ctx*/) override { }

  virtual void enterPackages_compartment_element(SysMLv2GraphicalParser::Packages_compartment_elementContext * /*ctx*/) override { }
  virtual void exitPackages_compartment_element(SysMLv2GraphicalParser::Packages_compartment_elementContext * /*ctx*/) override { }

  virtual void enterMembers_compartment(SysMLv2GraphicalParser::Members_compartmentContext * /*ctx*/) override { }
  virtual void exitMembers_compartment(SysMLv2GraphicalParser::Members_compartmentContext * /*ctx*/) override { }

  virtual void enterMembers_compartment_contents(SysMLv2GraphicalParser::Members_compartment_contentsContext * /*ctx*/) override { }
  virtual void exitMembers_compartment_contents(SysMLv2GraphicalParser::Members_compartment_contentsContext * /*ctx*/) override { }

  virtual void enterMembers_compartment_element(SysMLv2GraphicalParser::Members_compartment_elementContext * /*ctx*/) override { }
  virtual void exitMembers_compartment_element(SysMLv2GraphicalParser::Members_compartment_elementContext * /*ctx*/) override { }

  virtual void enterRelationships_compartment(SysMLv2GraphicalParser::Relationships_compartmentContext * /*ctx*/) override { }
  virtual void exitRelationships_compartment(SysMLv2GraphicalParser::Relationships_compartmentContext * /*ctx*/) override { }

  virtual void enterRelationships_compartment_contents(SysMLv2GraphicalParser::Relationships_compartment_contentsContext * /*ctx*/) override { }
  virtual void exitRelationships_compartment_contents(SysMLv2GraphicalParser::Relationships_compartment_contentsContext * /*ctx*/) override { }

  virtual void enterRelationships_compartment_element(SysMLv2GraphicalParser::Relationships_compartment_elementContext * /*ctx*/) override { }
  virtual void exitRelationships_compartment_element(SysMLv2GraphicalParser::Relationships_compartment_elementContext * /*ctx*/) override { }

  virtual void enterRelationship_name(SysMLv2GraphicalParser::Relationship_nameContext * /*ctx*/) override { }
  virtual void exitRelationship_name(SysMLv2GraphicalParser::Relationship_nameContext * /*ctx*/) override { }

  virtual void enterGeneral_relationship(SysMLv2GraphicalParser::General_relationshipContext * /*ctx*/) override { }
  virtual void exitGeneral_relationship(SysMLv2GraphicalParser::General_relationshipContext * /*ctx*/) override { }

  virtual void enterImport_graphical(SysMLv2GraphicalParser::Import_graphicalContext * /*ctx*/) override { }
  virtual void exitImport_graphical(SysMLv2GraphicalParser::Import_graphicalContext * /*ctx*/) override { }

  virtual void enterTop_level_import(SysMLv2GraphicalParser::Top_level_importContext * /*ctx*/) override { }
  virtual void exitTop_level_import(SysMLv2GraphicalParser::Top_level_importContext * /*ctx*/) override { }

  virtual void enterRecursive_import(SysMLv2GraphicalParser::Recursive_importContext * /*ctx*/) override { }
  virtual void exitRecursive_import(SysMLv2GraphicalParser::Recursive_importContext * /*ctx*/) override { }

  virtual void enterOwned_membership(SysMLv2GraphicalParser::Owned_membershipContext * /*ctx*/) override { }
  virtual void exitOwned_membership(SysMLv2GraphicalParser::Owned_membershipContext * /*ctx*/) override { }

  virtual void enterUnowned_membership(SysMLv2GraphicalParser::Unowned_membershipContext * /*ctx*/) override { }
  virtual void exitUnowned_membership(SysMLv2GraphicalParser::Unowned_membershipContext * /*ctx*/) override { }

  virtual void enterType_node(SysMLv2GraphicalParser::Type_nodeContext * /*ctx*/) override { }
  virtual void exitType_node(SysMLv2GraphicalParser::Type_nodeContext * /*ctx*/) override { }

  virtual void enterDefinition_name_with_alias(SysMLv2GraphicalParser::Definition_name_with_aliasContext * /*ctx*/) override { }
  virtual void exitDefinition_name_with_alias(SysMLv2GraphicalParser::Definition_name_with_aliasContext * /*ctx*/) override { }

  virtual void enterUsage_name_with_alias(SysMLv2GraphicalParser::Usage_name_with_aliasContext * /*ctx*/) override { }
  virtual void exitUsage_name_with_alias(SysMLv2GraphicalParser::Usage_name_with_aliasContext * /*ctx*/) override { }

  virtual void enterCompartment_stack(SysMLv2GraphicalParser::Compartment_stackContext * /*ctx*/) override { }
  virtual void exitCompartment_stack(SysMLv2GraphicalParser::Compartment_stackContext * /*ctx*/) override { }

  virtual void enterFeatures_compartment(SysMLv2GraphicalParser::Features_compartmentContext * /*ctx*/) override { }
  virtual void exitFeatures_compartment(SysMLv2GraphicalParser::Features_compartmentContext * /*ctx*/) override { }

  virtual void enterFeatures_compartment_contents(SysMLv2GraphicalParser::Features_compartment_contentsContext * /*ctx*/) override { }
  virtual void exitFeatures_compartment_contents(SysMLv2GraphicalParser::Features_compartment_contentsContext * /*ctx*/) override { }

  virtual void enterFeatures_compartment_element(SysMLv2GraphicalParser::Features_compartment_elementContext * /*ctx*/) override { }
  virtual void exitFeatures_compartment_element(SysMLv2GraphicalParser::Features_compartment_elementContext * /*ctx*/) override { }

  virtual void enterVariants_compartment(SysMLv2GraphicalParser::Variants_compartmentContext * /*ctx*/) override { }
  virtual void exitVariants_compartment(SysMLv2GraphicalParser::Variants_compartmentContext * /*ctx*/) override { }

  virtual void enterVariants_compartment_contents(SysMLv2GraphicalParser::Variants_compartment_contentsContext * /*ctx*/) override { }
  virtual void exitVariants_compartment_contents(SysMLv2GraphicalParser::Variants_compartment_contentsContext * /*ctx*/) override { }

  virtual void enterVariant_elementusages_compartment(SysMLv2GraphicalParser::Variant_elementusages_compartmentContext * /*ctx*/) override { }
  virtual void exitVariant_elementusages_compartment(SysMLv2GraphicalParser::Variant_elementusages_compartmentContext * /*ctx*/) override { }

  virtual void enterType_relationship(SysMLv2GraphicalParser::Type_relationshipContext * /*ctx*/) override { }
  virtual void exitType_relationship(SysMLv2GraphicalParser::Type_relationshipContext * /*ctx*/) override { }

  virtual void enterSubclassification_graphical(SysMLv2GraphicalParser::Subclassification_graphicalContext * /*ctx*/) override { }
  virtual void exitSubclassification_graphical(SysMLv2GraphicalParser::Subclassification_graphicalContext * /*ctx*/) override { }

  virtual void enterDefinition_graphical(SysMLv2GraphicalParser::Definition_graphicalContext * /*ctx*/) override { }
  virtual void exitDefinition_graphical(SysMLv2GraphicalParser::Definition_graphicalContext * /*ctx*/) override { }

  virtual void enterSubsetting_graphical(SysMLv2GraphicalParser::Subsetting_graphicalContext * /*ctx*/) override { }
  virtual void exitSubsetting_graphical(SysMLv2GraphicalParser::Subsetting_graphicalContext * /*ctx*/) override { }

  virtual void enterReference_subsetting(SysMLv2GraphicalParser::Reference_subsettingContext * /*ctx*/) override { }
  virtual void exitReference_subsetting(SysMLv2GraphicalParser::Reference_subsettingContext * /*ctx*/) override { }

  virtual void enterRedefinition_graphical(SysMLv2GraphicalParser::Redefinition_graphicalContext * /*ctx*/) override { }
  virtual void exitRedefinition_graphical(SysMLv2GraphicalParser::Redefinition_graphicalContext * /*ctx*/) override { }

  virtual void enterComposite_feature_membership(SysMLv2GraphicalParser::Composite_feature_membershipContext * /*ctx*/) override { }
  virtual void exitComposite_feature_membership(SysMLv2GraphicalParser::Composite_feature_membershipContext * /*ctx*/) override { }

  virtual void enterNoncomposite_feature_membership(SysMLv2GraphicalParser::Noncomposite_feature_membershipContext * /*ctx*/) override { }
  virtual void exitNoncomposite_feature_membership(SysMLv2GraphicalParser::Noncomposite_feature_membershipContext * /*ctx*/) override { }

  virtual void enterEl_prefix(SysMLv2GraphicalParser::El_prefixContext * /*ctx*/) override { }
  virtual void exitEl_prefix(SysMLv2GraphicalParser::El_prefixContext * /*ctx*/) override { }

  virtual void enterUsage_cp(SysMLv2GraphicalParser::Usage_cpContext * /*ctx*/) override { }
  virtual void exitUsage_cp(SysMLv2GraphicalParser::Usage_cpContext * /*ctx*/) override { }

  virtual void enterExtended_def(SysMLv2GraphicalParser::Extended_defContext * /*ctx*/) override { }
  virtual void exitExtended_def(SysMLv2GraphicalParser::Extended_defContext * /*ctx*/) override { }

  virtual void enterExtended_def_name_compartment(SysMLv2GraphicalParser::Extended_def_name_compartmentContext * /*ctx*/) override { }
  virtual void exitExtended_def_name_compartment(SysMLv2GraphicalParser::Extended_def_name_compartmentContext * /*ctx*/) override { }

  virtual void enterDefinition_node(SysMLv2GraphicalParser::Definition_nodeContext * /*ctx*/) override { }
  virtual void exitDefinition_node(SysMLv2GraphicalParser::Definition_nodeContext * /*ctx*/) override { }

  virtual void enterExtended_usage_graphical(SysMLv2GraphicalParser::Extended_usage_graphicalContext * /*ctx*/) override { }
  virtual void exitExtended_usage_graphical(SysMLv2GraphicalParser::Extended_usage_graphicalContext * /*ctx*/) override { }

  virtual void enterExtended_usage_name_compartment(SysMLv2GraphicalParser::Extended_usage_name_compartmentContext * /*ctx*/) override { }
  virtual void exitExtended_usage_name_compartment(SysMLv2GraphicalParser::Extended_usage_name_compartmentContext * /*ctx*/) override { }

  virtual void enterUsage_node(SysMLv2GraphicalParser::Usage_nodeContext * /*ctx*/) override { }
  virtual void exitUsage_node(SysMLv2GraphicalParser::Usage_nodeContext * /*ctx*/) override { }

  virtual void enterAttribute_def(SysMLv2GraphicalParser::Attribute_defContext * /*ctx*/) override { }
  virtual void exitAttribute_def(SysMLv2GraphicalParser::Attribute_defContext * /*ctx*/) override { }

  virtual void enterAttribute_def_name_compartment(SysMLv2GraphicalParser::Attribute_def_name_compartmentContext * /*ctx*/) override { }
  virtual void exitAttribute_def_name_compartment(SysMLv2GraphicalParser::Attribute_def_name_compartmentContext * /*ctx*/) override { }

  virtual void enterAttribute(SysMLv2GraphicalParser::AttributeContext * /*ctx*/) override { }
  virtual void exitAttribute(SysMLv2GraphicalParser::AttributeContext * /*ctx*/) override { }

  virtual void enterAttribute_name_compartment(SysMLv2GraphicalParser::Attribute_name_compartmentContext * /*ctx*/) override { }
  virtual void exitAttribute_name_compartment(SysMLv2GraphicalParser::Attribute_name_compartmentContext * /*ctx*/) override { }

  virtual void enterAttributes_compartment(SysMLv2GraphicalParser::Attributes_compartmentContext * /*ctx*/) override { }
  virtual void exitAttributes_compartment(SysMLv2GraphicalParser::Attributes_compartmentContext * /*ctx*/) override { }

  virtual void enterAttributes_compartment_contents(SysMLv2GraphicalParser::Attributes_compartment_contentsContext * /*ctx*/) override { }
  virtual void exitAttributes_compartment_contents(SysMLv2GraphicalParser::Attributes_compartment_contentsContext * /*ctx*/) override { }

  virtual void enterAttributes_compartment_element(SysMLv2GraphicalParser::Attributes_compartment_elementContext * /*ctx*/) override { }
  virtual void exitAttributes_compartment_element(SysMLv2GraphicalParser::Attributes_compartment_elementContext * /*ctx*/) override { }

  virtual void enterEnumeration_def(SysMLv2GraphicalParser::Enumeration_defContext * /*ctx*/) override { }
  virtual void exitEnumeration_def(SysMLv2GraphicalParser::Enumeration_defContext * /*ctx*/) override { }

  virtual void enterEnumeration_def_name_compartment(SysMLv2GraphicalParser::Enumeration_def_name_compartmentContext * /*ctx*/) override { }
  virtual void exitEnumeration_def_name_compartment(SysMLv2GraphicalParser::Enumeration_def_name_compartmentContext * /*ctx*/) override { }

  virtual void enterEnumeration(SysMLv2GraphicalParser::EnumerationContext * /*ctx*/) override { }
  virtual void exitEnumeration(SysMLv2GraphicalParser::EnumerationContext * /*ctx*/) override { }

  virtual void enterEnumeration_name_compartment(SysMLv2GraphicalParser::Enumeration_name_compartmentContext * /*ctx*/) override { }
  virtual void exitEnumeration_name_compartment(SysMLv2GraphicalParser::Enumeration_name_compartmentContext * /*ctx*/) override { }

  virtual void enterEnums_compartment(SysMLv2GraphicalParser::Enums_compartmentContext * /*ctx*/) override { }
  virtual void exitEnums_compartment(SysMLv2GraphicalParser::Enums_compartmentContext * /*ctx*/) override { }

  virtual void enterEnums_compartment_contents(SysMLv2GraphicalParser::Enums_compartment_contentsContext * /*ctx*/) override { }
  virtual void exitEnums_compartment_contents(SysMLv2GraphicalParser::Enums_compartment_contentsContext * /*ctx*/) override { }

  virtual void enterEnums_compartment_element(SysMLv2GraphicalParser::Enums_compartment_elementContext * /*ctx*/) override { }
  virtual void exitEnums_compartment_element(SysMLv2GraphicalParser::Enums_compartment_elementContext * /*ctx*/) override { }

  virtual void enterItem_def(SysMLv2GraphicalParser::Item_defContext * /*ctx*/) override { }
  virtual void exitItem_def(SysMLv2GraphicalParser::Item_defContext * /*ctx*/) override { }

  virtual void enterItem_def_name_compartment(SysMLv2GraphicalParser::Item_def_name_compartmentContext * /*ctx*/) override { }
  virtual void exitItem_def_name_compartment(SysMLv2GraphicalParser::Item_def_name_compartmentContext * /*ctx*/) override { }

  virtual void enterItem(SysMLv2GraphicalParser::ItemContext * /*ctx*/) override { }
  virtual void exitItem(SysMLv2GraphicalParser::ItemContext * /*ctx*/) override { }

  virtual void enterItem_name_compartment(SysMLv2GraphicalParser::Item_name_compartmentContext * /*ctx*/) override { }
  virtual void exitItem_name_compartment(SysMLv2GraphicalParser::Item_name_compartmentContext * /*ctx*/) override { }

  virtual void enterItem_ref(SysMLv2GraphicalParser::Item_refContext * /*ctx*/) override { }
  virtual void exitItem_ref(SysMLv2GraphicalParser::Item_refContext * /*ctx*/) override { }

  virtual void enterItems_compartment(SysMLv2GraphicalParser::Items_compartmentContext * /*ctx*/) override { }
  virtual void exitItems_compartment(SysMLv2GraphicalParser::Items_compartmentContext * /*ctx*/) override { }

  virtual void enterItems_compartment_contents(SysMLv2GraphicalParser::Items_compartment_contentsContext * /*ctx*/) override { }
  virtual void exitItems_compartment_contents(SysMLv2GraphicalParser::Items_compartment_contentsContext * /*ctx*/) override { }

  virtual void enterItems_compartment_element(SysMLv2GraphicalParser::Items_compartment_elementContext * /*ctx*/) override { }
  virtual void exitItems_compartment_element(SysMLv2GraphicalParser::Items_compartment_elementContext * /*ctx*/) override { }

  virtual void enterPart_def(SysMLv2GraphicalParser::Part_defContext * /*ctx*/) override { }
  virtual void exitPart_def(SysMLv2GraphicalParser::Part_defContext * /*ctx*/) override { }

  virtual void enterPart_def_name_compartment(SysMLv2GraphicalParser::Part_def_name_compartmentContext * /*ctx*/) override { }
  virtual void exitPart_def_name_compartment(SysMLv2GraphicalParser::Part_def_name_compartmentContext * /*ctx*/) override { }

  virtual void enterPart(SysMLv2GraphicalParser::PartContext * /*ctx*/) override { }
  virtual void exitPart(SysMLv2GraphicalParser::PartContext * /*ctx*/) override { }

  virtual void enterPart_name_compartment(SysMLv2GraphicalParser::Part_name_compartmentContext * /*ctx*/) override { }
  virtual void exitPart_name_compartment(SysMLv2GraphicalParser::Part_name_compartmentContext * /*ctx*/) override { }

  virtual void enterPart_ref(SysMLv2GraphicalParser::Part_refContext * /*ctx*/) override { }
  virtual void exitPart_ref(SysMLv2GraphicalParser::Part_refContext * /*ctx*/) override { }

  virtual void enterParts_compartment(SysMLv2GraphicalParser::Parts_compartmentContext * /*ctx*/) override { }
  virtual void exitParts_compartment(SysMLv2GraphicalParser::Parts_compartmentContext * /*ctx*/) override { }

  virtual void enterParts_compartment_contents(SysMLv2GraphicalParser::Parts_compartment_contentsContext * /*ctx*/) override { }
  virtual void exitParts_compartment_contents(SysMLv2GraphicalParser::Parts_compartment_contentsContext * /*ctx*/) override { }

  virtual void enterParts_compartment_element(SysMLv2GraphicalParser::Parts_compartment_elementContext * /*ctx*/) override { }
  virtual void exitParts_compartment_element(SysMLv2GraphicalParser::Parts_compartment_elementContext * /*ctx*/) override { }

  virtual void enterDirected_features_compartment(SysMLv2GraphicalParser::Directed_features_compartmentContext * /*ctx*/) override { }
  virtual void exitDirected_features_compartment(SysMLv2GraphicalParser::Directed_features_compartmentContext * /*ctx*/) override { }

  virtual void enterDirected_features_compartment_contents(SysMLv2GraphicalParser::Directed_features_compartment_contentsContext * /*ctx*/) override { }
  virtual void exitDirected_features_compartment_contents(SysMLv2GraphicalParser::Directed_features_compartment_contentsContext * /*ctx*/) override { }

  virtual void enterDirected_features_compartment_element(SysMLv2GraphicalParser::Directed_features_compartment_elementContext * /*ctx*/) override { }
  virtual void exitDirected_features_compartment_element(SysMLv2GraphicalParser::Directed_features_compartment_elementContext * /*ctx*/) override { }

  virtual void enterSysml_name(SysMLv2GraphicalParser::Sysml_nameContext * /*ctx*/) override { }
  virtual void exitSysml_name(SysMLv2GraphicalParser::Sysml_nameContext * /*ctx*/) override { }

  virtual void enterName_or_graphical_keyword(SysMLv2GraphicalParser::Name_or_graphical_keywordContext * /*ctx*/) override { }
  virtual void exitName_or_graphical_keyword(SysMLv2GraphicalParser::Name_or_graphical_keywordContext * /*ctx*/) override { }

  virtual void enterConnector_end(SysMLv2GraphicalParser::Connector_endContext * /*ctx*/) override { }
  virtual void exitConnector_end(SysMLv2GraphicalParser::Connector_endContext * /*ctx*/) override { }

  virtual void enterInterface_end(SysMLv2GraphicalParser::Interface_endContext * /*ctx*/) override { }
  virtual void exitInterface_end(SysMLv2GraphicalParser::Interface_endContext * /*ctx*/) override { }

  virtual void enterFeature_identification(SysMLv2GraphicalParser::Feature_identificationContext * /*ctx*/) override { }
  virtual void exitFeature_identification(SysMLv2GraphicalParser::Feature_identificationContext * /*ctx*/) override { }

  virtual void enterMetaclass(SysMLv2GraphicalParser::MetaclassContext * /*ctx*/) override { }
  virtual void exitMetaclass(SysMLv2GraphicalParser::MetaclassContext * /*ctx*/) override { }

  virtual void enterStart(SysMLv2GraphicalParser::StartContext * /*ctx*/) override { }
  virtual void exitStart(SysMLv2GraphicalParser::StartContext * /*ctx*/) override { }

  virtual void enterIdentification(SysMLv2GraphicalParser::IdentificationContext * /*ctx*/) override { }
  virtual void exitIdentification(SysMLv2GraphicalParser::IdentificationContext * /*ctx*/) override { }

  virtual void enterQualified_name(SysMLv2GraphicalParser::Qualified_nameContext * /*ctx*/) override { }
  virtual void exitQualified_name(SysMLv2GraphicalParser::Qualified_nameContext * /*ctx*/) override { }

  virtual void enterStart_element(SysMLv2GraphicalParser::Start_elementContext * /*ctx*/) override { }
  virtual void exitStart_element(SysMLv2GraphicalParser::Start_elementContext * /*ctx*/) override { }

  virtual void enterStartRule(SysMLv2GraphicalParser::StartRuleContext * /*ctx*/) override { }
  virtual void exitStartRule(SysMLv2GraphicalParser::StartRuleContext * /*ctx*/) override { }

  virtual void enterRelationship_body(SysMLv2GraphicalParser::Relationship_bodyContext * /*ctx*/) override { }
  virtual void exitRelationship_body(SysMLv2GraphicalParser::Relationship_bodyContext * /*ctx*/) override { }

  virtual void enterDependency(SysMLv2GraphicalParser::DependencyContext * /*ctx*/) override { }
  virtual void exitDependency(SysMLv2GraphicalParser::DependencyContext * /*ctx*/) override { }

  virtual void enterDependency_declaration(SysMLv2GraphicalParser::Dependency_declarationContext * /*ctx*/) override { }
  virtual void exitDependency_declaration(SysMLv2GraphicalParser::Dependency_declarationContext * /*ctx*/) override { }

  virtual void enterAnnotation(SysMLv2GraphicalParser::AnnotationContext * /*ctx*/) override { }
  virtual void exitAnnotation(SysMLv2GraphicalParser::AnnotationContext * /*ctx*/) override { }

  virtual void enterOwned_annotation(SysMLv2GraphicalParser::Owned_annotationContext * /*ctx*/) override { }
  virtual void exitOwned_annotation(SysMLv2GraphicalParser::Owned_annotationContext * /*ctx*/) override { }

  virtual void enterAnnotating_member(SysMLv2GraphicalParser::Annotating_memberContext * /*ctx*/) override { }
  virtual void exitAnnotating_member(SysMLv2GraphicalParser::Annotating_memberContext * /*ctx*/) override { }

  virtual void enterAnnotating_element(SysMLv2GraphicalParser::Annotating_elementContext * /*ctx*/) override { }
  virtual void exitAnnotating_element(SysMLv2GraphicalParser::Annotating_elementContext * /*ctx*/) override { }

  virtual void enterComment(SysMLv2GraphicalParser::CommentContext * /*ctx*/) override { }
  virtual void exitComment(SysMLv2GraphicalParser::CommentContext * /*ctx*/) override { }

  virtual void enterDocumentation(SysMLv2GraphicalParser::DocumentationContext * /*ctx*/) override { }
  virtual void exitDocumentation(SysMLv2GraphicalParser::DocumentationContext * /*ctx*/) override { }

  virtual void enterTextual_representation(SysMLv2GraphicalParser::Textual_representationContext * /*ctx*/) override { }
  virtual void exitTextual_representation(SysMLv2GraphicalParser::Textual_representationContext * /*ctx*/) override { }

  virtual void enterRoot_namespace(SysMLv2GraphicalParser::Root_namespaceContext * /*ctx*/) override { }
  virtual void exitRoot_namespace(SysMLv2GraphicalParser::Root_namespaceContext * /*ctx*/) override { }

  virtual void enterPackage(SysMLv2GraphicalParser::PackageContext * /*ctx*/) override { }
  virtual void exitPackage(SysMLv2GraphicalParser::PackageContext * /*ctx*/) override { }

  virtual void enterPackage_body(SysMLv2GraphicalParser::Package_bodyContext * /*ctx*/) override { }
  virtual void exitPackage_body(SysMLv2GraphicalParser::Package_bodyContext * /*ctx*/) override { }

  virtual void enterPackage_body_element(SysMLv2GraphicalParser::Package_body_elementContext * /*ctx*/) override { }
  virtual void exitPackage_body_element(SysMLv2GraphicalParser::Package_body_elementContext * /*ctx*/) override { }

  virtual void enterPackage_member(SysMLv2GraphicalParser::Package_memberContext * /*ctx*/) override { }
  virtual void exitPackage_member(SysMLv2GraphicalParser::Package_memberContext * /*ctx*/) override { }

  virtual void enterAlias_member(SysMLv2GraphicalParser::Alias_memberContext * /*ctx*/) override { }
  virtual void exitAlias_member(SysMLv2GraphicalParser::Alias_memberContext * /*ctx*/) override { }

  virtual void enterDefinition_element(SysMLv2GraphicalParser::Definition_elementContext * /*ctx*/) override { }
  virtual void exitDefinition_element(SysMLv2GraphicalParser::Definition_elementContext * /*ctx*/) override { }

  virtual void enterUsage_element(SysMLv2GraphicalParser::Usage_elementContext * /*ctx*/) override { }
  virtual void exitUsage_element(SysMLv2GraphicalParser::Usage_elementContext * /*ctx*/) override { }

  virtual void enterBasic_definition_prefix(SysMLv2GraphicalParser::Basic_definition_prefixContext * /*ctx*/) override { }
  virtual void exitBasic_definition_prefix(SysMLv2GraphicalParser::Basic_definition_prefixContext * /*ctx*/) override { }

  virtual void enterDefinition_extension_keyword(SysMLv2GraphicalParser::Definition_extension_keywordContext * /*ctx*/) override { }
  virtual void exitDefinition_extension_keyword(SysMLv2GraphicalParser::Definition_extension_keywordContext * /*ctx*/) override { }

  virtual void enterDefinition_prefix(SysMLv2GraphicalParser::Definition_prefixContext * /*ctx*/) override { }
  virtual void exitDefinition_prefix(SysMLv2GraphicalParser::Definition_prefixContext * /*ctx*/) override { }

  virtual void enterDefinition(SysMLv2GraphicalParser::DefinitionContext * /*ctx*/) override { }
  virtual void exitDefinition(SysMLv2GraphicalParser::DefinitionContext * /*ctx*/) override { }

  virtual void enterDefinition_declaration(SysMLv2GraphicalParser::Definition_declarationContext * /*ctx*/) override { }
  virtual void exitDefinition_declaration(SysMLv2GraphicalParser::Definition_declarationContext * /*ctx*/) override { }

  virtual void enterDefinition_body(SysMLv2GraphicalParser::Definition_bodyContext * /*ctx*/) override { }
  virtual void exitDefinition_body(SysMLv2GraphicalParser::Definition_bodyContext * /*ctx*/) override { }

  virtual void enterDefinition_body_item(SysMLv2GraphicalParser::Definition_body_itemContext * /*ctx*/) override { }
  virtual void exitDefinition_body_item(SysMLv2GraphicalParser::Definition_body_itemContext * /*ctx*/) override { }

  virtual void enterDefinition_member(SysMLv2GraphicalParser::Definition_memberContext * /*ctx*/) override { }
  virtual void exitDefinition_member(SysMLv2GraphicalParser::Definition_memberContext * /*ctx*/) override { }

  virtual void enterVariant_usage_member(SysMLv2GraphicalParser::Variant_usage_memberContext * /*ctx*/) override { }
  virtual void exitVariant_usage_member(SysMLv2GraphicalParser::Variant_usage_memberContext * /*ctx*/) override { }

  virtual void enterNon_occurrence_usage_member(SysMLv2GraphicalParser::Non_occurrence_usage_memberContext * /*ctx*/) override { }
  virtual void exitNon_occurrence_usage_member(SysMLv2GraphicalParser::Non_occurrence_usage_memberContext * /*ctx*/) override { }

  virtual void enterOccurrence_usage_member(SysMLv2GraphicalParser::Occurrence_usage_memberContext * /*ctx*/) override { }
  virtual void exitOccurrence_usage_member(SysMLv2GraphicalParser::Occurrence_usage_memberContext * /*ctx*/) override { }

  virtual void enterKerml_feature_member(SysMLv2GraphicalParser::Kerml_feature_memberContext * /*ctx*/) override { }
  virtual void exitKerml_feature_member(SysMLv2GraphicalParser::Kerml_feature_memberContext * /*ctx*/) override { }

  virtual void enterKerml_explicit_feature(SysMLv2GraphicalParser::Kerml_explicit_featureContext * /*ctx*/) override { }
  virtual void exitKerml_explicit_feature(SysMLv2GraphicalParser::Kerml_explicit_featureContext * /*ctx*/) override { }

  virtual void enterStructure_usage_member(SysMLv2GraphicalParser::Structure_usage_memberContext * /*ctx*/) override { }
  virtual void exitStructure_usage_member(SysMLv2GraphicalParser::Structure_usage_memberContext * /*ctx*/) override { }

  virtual void enterBehavior_usage_member(SysMLv2GraphicalParser::Behavior_usage_memberContext * /*ctx*/) override { }
  virtual void exitBehavior_usage_member(SysMLv2GraphicalParser::Behavior_usage_memberContext * /*ctx*/) override { }

  virtual void enterFeature_direction(SysMLv2GraphicalParser::Feature_directionContext * /*ctx*/) override { }
  virtual void exitFeature_direction(SysMLv2GraphicalParser::Feature_directionContext * /*ctx*/) override { }

  virtual void enterRef_prefix(SysMLv2GraphicalParser::Ref_prefixContext * /*ctx*/) override { }
  virtual void exitRef_prefix(SysMLv2GraphicalParser::Ref_prefixContext * /*ctx*/) override { }

  virtual void enterBasic_usage_prefix(SysMLv2GraphicalParser::Basic_usage_prefixContext * /*ctx*/) override { }
  virtual void exitBasic_usage_prefix(SysMLv2GraphicalParser::Basic_usage_prefixContext * /*ctx*/) override { }

  virtual void enterEnd_usage_prefix(SysMLv2GraphicalParser::End_usage_prefixContext * /*ctx*/) override { }
  virtual void exitEnd_usage_prefix(SysMLv2GraphicalParser::End_usage_prefixContext * /*ctx*/) override { }

  virtual void enterOwned_cross_feature_member(SysMLv2GraphicalParser::Owned_cross_feature_memberContext * /*ctx*/) override { }
  virtual void exitOwned_cross_feature_member(SysMLv2GraphicalParser::Owned_cross_feature_memberContext * /*ctx*/) override { }

  virtual void enterOwned_cross_feature(SysMLv2GraphicalParser::Owned_cross_featureContext * /*ctx*/) override { }
  virtual void exitOwned_cross_feature(SysMLv2GraphicalParser::Owned_cross_featureContext * /*ctx*/) override { }

  virtual void enterUsage_extention_keyword(SysMLv2GraphicalParser::Usage_extention_keywordContext * /*ctx*/) override { }
  virtual void exitUsage_extention_keyword(SysMLv2GraphicalParser::Usage_extention_keywordContext * /*ctx*/) override { }

  virtual void enterUnextended_usage_prefix(SysMLv2GraphicalParser::Unextended_usage_prefixContext * /*ctx*/) override { }
  virtual void exitUnextended_usage_prefix(SysMLv2GraphicalParser::Unextended_usage_prefixContext * /*ctx*/) override { }

  virtual void enterUsage_prefix(SysMLv2GraphicalParser::Usage_prefixContext * /*ctx*/) override { }
  virtual void exitUsage_prefix(SysMLv2GraphicalParser::Usage_prefixContext * /*ctx*/) override { }

  virtual void enterUsage(SysMLv2GraphicalParser::UsageContext * /*ctx*/) override { }
  virtual void exitUsage(SysMLv2GraphicalParser::UsageContext * /*ctx*/) override { }

  virtual void enterUsage_declaration(SysMLv2GraphicalParser::Usage_declarationContext * /*ctx*/) override { }
  virtual void exitUsage_declaration(SysMLv2GraphicalParser::Usage_declarationContext * /*ctx*/) override { }

  virtual void enterUsage_completion(SysMLv2GraphicalParser::Usage_completionContext * /*ctx*/) override { }
  virtual void exitUsage_completion(SysMLv2GraphicalParser::Usage_completionContext * /*ctx*/) override { }

  virtual void enterUsage_body(SysMLv2GraphicalParser::Usage_bodyContext * /*ctx*/) override { }
  virtual void exitUsage_body(SysMLv2GraphicalParser::Usage_bodyContext * /*ctx*/) override { }

  virtual void enterDefault_reference_usage(SysMLv2GraphicalParser::Default_reference_usageContext * /*ctx*/) override { }
  virtual void exitDefault_reference_usage(SysMLv2GraphicalParser::Default_reference_usageContext * /*ctx*/) override { }

  virtual void enterReference_usage(SysMLv2GraphicalParser::Reference_usageContext * /*ctx*/) override { }
  virtual void exitReference_usage(SysMLv2GraphicalParser::Reference_usageContext * /*ctx*/) override { }

  virtual void enterVariant_reference(SysMLv2GraphicalParser::Variant_referenceContext * /*ctx*/) override { }
  virtual void exitVariant_reference(SysMLv2GraphicalParser::Variant_referenceContext * /*ctx*/) override { }

  virtual void enterRedefinition_usage_element(SysMLv2GraphicalParser::Redefinition_usage_elementContext * /*ctx*/) override { }
  virtual void exitRedefinition_usage_element(SysMLv2GraphicalParser::Redefinition_usage_elementContext * /*ctx*/) override { }

  virtual void enterRedefinition_usage(SysMLv2GraphicalParser::Redefinition_usageContext * /*ctx*/) override { }
  virtual void exitRedefinition_usage(SysMLv2GraphicalParser::Redefinition_usageContext * /*ctx*/) override { }

  virtual void enterNon_occurrence_usage_element(SysMLv2GraphicalParser::Non_occurrence_usage_elementContext * /*ctx*/) override { }
  virtual void exitNon_occurrence_usage_element(SysMLv2GraphicalParser::Non_occurrence_usage_elementContext * /*ctx*/) override { }

  virtual void enterOccurrence_usage_element(SysMLv2GraphicalParser::Occurrence_usage_elementContext * /*ctx*/) override { }
  virtual void exitOccurrence_usage_element(SysMLv2GraphicalParser::Occurrence_usage_elementContext * /*ctx*/) override { }

  virtual void enterStructure_usage_element(SysMLv2GraphicalParser::Structure_usage_elementContext * /*ctx*/) override { }
  virtual void exitStructure_usage_element(SysMLv2GraphicalParser::Structure_usage_elementContext * /*ctx*/) override { }

  virtual void enterBehavior_usage_element(SysMLv2GraphicalParser::Behavior_usage_elementContext * /*ctx*/) override { }
  virtual void exitBehavior_usage_element(SysMLv2GraphicalParser::Behavior_usage_elementContext * /*ctx*/) override { }

  virtual void enterVariant_usage_element(SysMLv2GraphicalParser::Variant_usage_elementContext * /*ctx*/) override { }
  virtual void exitVariant_usage_element(SysMLv2GraphicalParser::Variant_usage_elementContext * /*ctx*/) override { }

  virtual void enterSubsclassification_part(SysMLv2GraphicalParser::Subsclassification_partContext * /*ctx*/) override { }
  virtual void exitSubsclassification_part(SysMLv2GraphicalParser::Subsclassification_partContext * /*ctx*/) override { }

  virtual void enterMultiplicity_part(SysMLv2GraphicalParser::Multiplicity_partContext * /*ctx*/) override { }
  virtual void exitMultiplicity_part(SysMLv2GraphicalParser::Multiplicity_partContext * /*ctx*/) override { }

  virtual void enterOwned_multiplicity(SysMLv2GraphicalParser::Owned_multiplicityContext * /*ctx*/) override { }
  virtual void exitOwned_multiplicity(SysMLv2GraphicalParser::Owned_multiplicityContext * /*ctx*/) override { }

  virtual void enterMultiplicity_range(SysMLv2GraphicalParser::Multiplicity_rangeContext * /*ctx*/) override { }
  virtual void exitMultiplicity_range(SysMLv2GraphicalParser::Multiplicity_rangeContext * /*ctx*/) override { }

  virtual void enterAttribute_definition(SysMLv2GraphicalParser::Attribute_definitionContext * /*ctx*/) override { }
  virtual void exitAttribute_definition(SysMLv2GraphicalParser::Attribute_definitionContext * /*ctx*/) override { }

  virtual void enterAttribute_usage(SysMLv2GraphicalParser::Attribute_usageContext * /*ctx*/) override { }
  virtual void exitAttribute_usage(SysMLv2GraphicalParser::Attribute_usageContext * /*ctx*/) override { }

  virtual void enterEnumeration_definition(SysMLv2GraphicalParser::Enumeration_definitionContext * /*ctx*/) override { }
  virtual void exitEnumeration_definition(SysMLv2GraphicalParser::Enumeration_definitionContext * /*ctx*/) override { }

  virtual void enterEnumeration_body(SysMLv2GraphicalParser::Enumeration_bodyContext * /*ctx*/) override { }
  virtual void exitEnumeration_body(SysMLv2GraphicalParser::Enumeration_bodyContext * /*ctx*/) override { }

  virtual void enterEnumeration_usage_member(SysMLv2GraphicalParser::Enumeration_usage_memberContext * /*ctx*/) override { }
  virtual void exitEnumeration_usage_member(SysMLv2GraphicalParser::Enumeration_usage_memberContext * /*ctx*/) override { }

  virtual void enterEnumerated_value(SysMLv2GraphicalParser::Enumerated_valueContext * /*ctx*/) override { }
  virtual void exitEnumerated_value(SysMLv2GraphicalParser::Enumerated_valueContext * /*ctx*/) override { }

  virtual void enterEnumeration_usage(SysMLv2GraphicalParser::Enumeration_usageContext * /*ctx*/) override { }
  virtual void exitEnumeration_usage(SysMLv2GraphicalParser::Enumeration_usageContext * /*ctx*/) override { }

  virtual void enterOccurrence_definition_prefix(SysMLv2GraphicalParser::Occurrence_definition_prefixContext * /*ctx*/) override { }
  virtual void exitOccurrence_definition_prefix(SysMLv2GraphicalParser::Occurrence_definition_prefixContext * /*ctx*/) override { }

  virtual void enterOccurrence_definition(SysMLv2GraphicalParser::Occurrence_definitionContext * /*ctx*/) override { }
  virtual void exitOccurrence_definition(SysMLv2GraphicalParser::Occurrence_definitionContext * /*ctx*/) override { }

  virtual void enterIndividual_definition(SysMLv2GraphicalParser::Individual_definitionContext * /*ctx*/) override { }
  virtual void exitIndividual_definition(SysMLv2GraphicalParser::Individual_definitionContext * /*ctx*/) override { }

  virtual void enterOccurrence_usage_prefix(SysMLv2GraphicalParser::Occurrence_usage_prefixContext * /*ctx*/) override { }
  virtual void exitOccurrence_usage_prefix(SysMLv2GraphicalParser::Occurrence_usage_prefixContext * /*ctx*/) override { }

  virtual void enterOccurrence_usage(SysMLv2GraphicalParser::Occurrence_usageContext * /*ctx*/) override { }
  virtual void exitOccurrence_usage(SysMLv2GraphicalParser::Occurrence_usageContext * /*ctx*/) override { }

  virtual void enterIndividual_usage(SysMLv2GraphicalParser::Individual_usageContext * /*ctx*/) override { }
  virtual void exitIndividual_usage(SysMLv2GraphicalParser::Individual_usageContext * /*ctx*/) override { }

  virtual void enterPortion_usage(SysMLv2GraphicalParser::Portion_usageContext * /*ctx*/) override { }
  virtual void exitPortion_usage(SysMLv2GraphicalParser::Portion_usageContext * /*ctx*/) override { }

  virtual void enterPortion_kind(SysMLv2GraphicalParser::Portion_kindContext * /*ctx*/) override { }
  virtual void exitPortion_kind(SysMLv2GraphicalParser::Portion_kindContext * /*ctx*/) override { }

  virtual void enterEvent_occurrence_usage(SysMLv2GraphicalParser::Event_occurrence_usageContext * /*ctx*/) override { }
  virtual void exitEvent_occurrence_usage(SysMLv2GraphicalParser::Event_occurrence_usageContext * /*ctx*/) override { }

  virtual void enterSource_succession_member(SysMLv2GraphicalParser::Source_succession_memberContext * /*ctx*/) override { }
  virtual void exitSource_succession_member(SysMLv2GraphicalParser::Source_succession_memberContext * /*ctx*/) override { }

  virtual void enterSource_succession(SysMLv2GraphicalParser::Source_successionContext * /*ctx*/) override { }
  virtual void exitSource_succession(SysMLv2GraphicalParser::Source_successionContext * /*ctx*/) override { }

  virtual void enterSource_end_member(SysMLv2GraphicalParser::Source_end_memberContext * /*ctx*/) override { }
  virtual void exitSource_end_member(SysMLv2GraphicalParser::Source_end_memberContext * /*ctx*/) override { }

  virtual void enterSource_end(SysMLv2GraphicalParser::Source_endContext * /*ctx*/) override { }
  virtual void exitSource_end(SysMLv2GraphicalParser::Source_endContext * /*ctx*/) override { }

  virtual void enterItem_definition(SysMLv2GraphicalParser::Item_definitionContext * /*ctx*/) override { }
  virtual void exitItem_definition(SysMLv2GraphicalParser::Item_definitionContext * /*ctx*/) override { }

  virtual void enterItem_usage(SysMLv2GraphicalParser::Item_usageContext * /*ctx*/) override { }
  virtual void exitItem_usage(SysMLv2GraphicalParser::Item_usageContext * /*ctx*/) override { }

  virtual void enterPart_definition(SysMLv2GraphicalParser::Part_definitionContext * /*ctx*/) override { }
  virtual void exitPart_definition(SysMLv2GraphicalParser::Part_definitionContext * /*ctx*/) override { }

  virtual void enterPart_usage(SysMLv2GraphicalParser::Part_usageContext * /*ctx*/) override { }
  virtual void exitPart_usage(SysMLv2GraphicalParser::Part_usageContext * /*ctx*/) override { }

  virtual void enterPort_definition(SysMLv2GraphicalParser::Port_definitionContext * /*ctx*/) override { }
  virtual void exitPort_definition(SysMLv2GraphicalParser::Port_definitionContext * /*ctx*/) override { }

  virtual void enterPort_usage(SysMLv2GraphicalParser::Port_usageContext * /*ctx*/) override { }
  virtual void exitPort_usage(SysMLv2GraphicalParser::Port_usageContext * /*ctx*/) override { }

  virtual void enterConjungated_port_typing(SysMLv2GraphicalParser::Conjungated_port_typingContext * /*ctx*/) override { }
  virtual void exitConjungated_port_typing(SysMLv2GraphicalParser::Conjungated_port_typingContext * /*ctx*/) override { }

  virtual void enterFeature_typing_target(SysMLv2GraphicalParser::Feature_typing_targetContext * /*ctx*/) override { }
  virtual void exitFeature_typing_target(SysMLv2GraphicalParser::Feature_typing_targetContext * /*ctx*/) override { }

  virtual void enterTypings(SysMLv2GraphicalParser::TypingsContext * /*ctx*/) override { }
  virtual void exitTypings(SysMLv2GraphicalParser::TypingsContext * /*ctx*/) override { }

  virtual void enterTyped_by(SysMLv2GraphicalParser::Typed_byContext * /*ctx*/) override { }
  virtual void exitTyped_by(SysMLv2GraphicalParser::Typed_byContext * /*ctx*/) override { }

  virtual void enterConnection_definition(SysMLv2GraphicalParser::Connection_definitionContext * /*ctx*/) override { }
  virtual void exitConnection_definition(SysMLv2GraphicalParser::Connection_definitionContext * /*ctx*/) override { }

  virtual void enterConnection_usage(SysMLv2GraphicalParser::Connection_usageContext * /*ctx*/) override { }
  virtual void exitConnection_usage(SysMLv2GraphicalParser::Connection_usageContext * /*ctx*/) override { }

  virtual void enterConnector_part(SysMLv2GraphicalParser::Connector_partContext * /*ctx*/) override { }
  virtual void exitConnector_part(SysMLv2GraphicalParser::Connector_partContext * /*ctx*/) override { }

  virtual void enterBinary_connector_part(SysMLv2GraphicalParser::Binary_connector_partContext * /*ctx*/) override { }
  virtual void exitBinary_connector_part(SysMLv2GraphicalParser::Binary_connector_partContext * /*ctx*/) override { }

  virtual void enterNary_connector_part(SysMLv2GraphicalParser::Nary_connector_partContext * /*ctx*/) override { }
  virtual void exitNary_connector_part(SysMLv2GraphicalParser::Nary_connector_partContext * /*ctx*/) override { }

  virtual void enterConnector_end_member(SysMLv2GraphicalParser::Connector_end_memberContext * /*ctx*/) override { }
  virtual void exitConnector_end_member(SysMLv2GraphicalParser::Connector_end_memberContext * /*ctx*/) override { }

  virtual void enterConnecotr_end(SysMLv2GraphicalParser::Connecotr_endContext * /*ctx*/) override { }
  virtual void exitConnecotr_end(SysMLv2GraphicalParser::Connecotr_endContext * /*ctx*/) override { }

  virtual void enterOwned_cross_multiplicity_member(SysMLv2GraphicalParser::Owned_cross_multiplicity_memberContext * /*ctx*/) override { }
  virtual void exitOwned_cross_multiplicity_member(SysMLv2GraphicalParser::Owned_cross_multiplicity_memberContext * /*ctx*/) override { }

  virtual void enterOwned_cross_multiplicity(SysMLv2GraphicalParser::Owned_cross_multiplicityContext * /*ctx*/) override { }
  virtual void exitOwned_cross_multiplicity(SysMLv2GraphicalParser::Owned_cross_multiplicityContext * /*ctx*/) override { }

  virtual void enterBinding_connector_as_usage(SysMLv2GraphicalParser::Binding_connector_as_usageContext * /*ctx*/) override { }
  virtual void exitBinding_connector_as_usage(SysMLv2GraphicalParser::Binding_connector_as_usageContext * /*ctx*/) override { }

  virtual void enterBinding_end_usage_member(SysMLv2GraphicalParser::Binding_end_usage_memberContext * /*ctx*/) override { }
  virtual void exitBinding_end_usage_member(SysMLv2GraphicalParser::Binding_end_usage_memberContext * /*ctx*/) override { }

  virtual void enterSuccession_as_usage(SysMLv2GraphicalParser::Succession_as_usageContext * /*ctx*/) override { }
  virtual void exitSuccession_as_usage(SysMLv2GraphicalParser::Succession_as_usageContext * /*ctx*/) override { }

  virtual void enterInterface_definition(SysMLv2GraphicalParser::Interface_definitionContext * /*ctx*/) override { }
  virtual void exitInterface_definition(SysMLv2GraphicalParser::Interface_definitionContext * /*ctx*/) override { }

  virtual void enterInterface_body(SysMLv2GraphicalParser::Interface_bodyContext * /*ctx*/) override { }
  virtual void exitInterface_body(SysMLv2GraphicalParser::Interface_bodyContext * /*ctx*/) override { }

  virtual void enterInterface_body_item(SysMLv2GraphicalParser::Interface_body_itemContext * /*ctx*/) override { }
  virtual void exitInterface_body_item(SysMLv2GraphicalParser::Interface_body_itemContext * /*ctx*/) override { }

  virtual void enterInterface_non_occurrence_usage_member(SysMLv2GraphicalParser::Interface_non_occurrence_usage_memberContext * /*ctx*/) override { }
  virtual void exitInterface_non_occurrence_usage_member(SysMLv2GraphicalParser::Interface_non_occurrence_usage_memberContext * /*ctx*/) override { }

  virtual void enterInterface_non_occurrence_usage_element(SysMLv2GraphicalParser::Interface_non_occurrence_usage_elementContext * /*ctx*/) override { }
  virtual void exitInterface_non_occurrence_usage_element(SysMLv2GraphicalParser::Interface_non_occurrence_usage_elementContext * /*ctx*/) override { }

  virtual void enterInterface_occurrence_usage_member(SysMLv2GraphicalParser::Interface_occurrence_usage_memberContext * /*ctx*/) override { }
  virtual void exitInterface_occurrence_usage_member(SysMLv2GraphicalParser::Interface_occurrence_usage_memberContext * /*ctx*/) override { }

  virtual void enterInterface_occurrence_usage_element(SysMLv2GraphicalParser::Interface_occurrence_usage_elementContext * /*ctx*/) override { }
  virtual void exitInterface_occurrence_usage_element(SysMLv2GraphicalParser::Interface_occurrence_usage_elementContext * /*ctx*/) override { }

  virtual void enterDefault_interface_end(SysMLv2GraphicalParser::Default_interface_endContext * /*ctx*/) override { }
  virtual void exitDefault_interface_end(SysMLv2GraphicalParser::Default_interface_endContext * /*ctx*/) override { }

  virtual void enterInterface_usage(SysMLv2GraphicalParser::Interface_usageContext * /*ctx*/) override { }
  virtual void exitInterface_usage(SysMLv2GraphicalParser::Interface_usageContext * /*ctx*/) override { }

  virtual void enterInterface_usage_declaration(SysMLv2GraphicalParser::Interface_usage_declarationContext * /*ctx*/) override { }
  virtual void exitInterface_usage_declaration(SysMLv2GraphicalParser::Interface_usage_declarationContext * /*ctx*/) override { }

  virtual void enterInterface_part(SysMLv2GraphicalParser::Interface_partContext * /*ctx*/) override { }
  virtual void exitInterface_part(SysMLv2GraphicalParser::Interface_partContext * /*ctx*/) override { }

  virtual void enterBinary_interface_part(SysMLv2GraphicalParser::Binary_interface_partContext * /*ctx*/) override { }
  virtual void exitBinary_interface_part(SysMLv2GraphicalParser::Binary_interface_partContext * /*ctx*/) override { }

  virtual void enterNary_interface_part(SysMLv2GraphicalParser::Nary_interface_partContext * /*ctx*/) override { }
  virtual void exitNary_interface_part(SysMLv2GraphicalParser::Nary_interface_partContext * /*ctx*/) override { }

  virtual void enterInterface_end_member(SysMLv2GraphicalParser::Interface_end_memberContext * /*ctx*/) override { }
  virtual void exitInterface_end_member(SysMLv2GraphicalParser::Interface_end_memberContext * /*ctx*/) override { }

  virtual void enterAllocation_definition(SysMLv2GraphicalParser::Allocation_definitionContext * /*ctx*/) override { }
  virtual void exitAllocation_definition(SysMLv2GraphicalParser::Allocation_definitionContext * /*ctx*/) override { }

  virtual void enterAllocation_usage(SysMLv2GraphicalParser::Allocation_usageContext * /*ctx*/) override { }
  virtual void exitAllocation_usage(SysMLv2GraphicalParser::Allocation_usageContext * /*ctx*/) override { }

  virtual void enterAllocation_usage_declaration(SysMLv2GraphicalParser::Allocation_usage_declarationContext * /*ctx*/) override { }
  virtual void exitAllocation_usage_declaration(SysMLv2GraphicalParser::Allocation_usage_declarationContext * /*ctx*/) override { }

  virtual void enterFlow_definition(SysMLv2GraphicalParser::Flow_definitionContext * /*ctx*/) override { }
  virtual void exitFlow_definition(SysMLv2GraphicalParser::Flow_definitionContext * /*ctx*/) override { }

  virtual void enterMessage(SysMLv2GraphicalParser::MessageContext * /*ctx*/) override { }
  virtual void exitMessage(SysMLv2GraphicalParser::MessageContext * /*ctx*/) override { }

  virtual void enterMessage_declaration(SysMLv2GraphicalParser::Message_declarationContext * /*ctx*/) override { }
  virtual void exitMessage_declaration(SysMLv2GraphicalParser::Message_declarationContext * /*ctx*/) override { }

  virtual void enterMessage_event_member(SysMLv2GraphicalParser::Message_event_memberContext * /*ctx*/) override { }
  virtual void exitMessage_event_member(SysMLv2GraphicalParser::Message_event_memberContext * /*ctx*/) override { }

  virtual void enterMessage_event(SysMLv2GraphicalParser::Message_eventContext * /*ctx*/) override { }
  virtual void exitMessage_event(SysMLv2GraphicalParser::Message_eventContext * /*ctx*/) override { }

  virtual void enterFlow_usage(SysMLv2GraphicalParser::Flow_usageContext * /*ctx*/) override { }
  virtual void exitFlow_usage(SysMLv2GraphicalParser::Flow_usageContext * /*ctx*/) override { }

  virtual void enterSuccession_flow_usage(SysMLv2GraphicalParser::Succession_flow_usageContext * /*ctx*/) override { }
  virtual void exitSuccession_flow_usage(SysMLv2GraphicalParser::Succession_flow_usageContext * /*ctx*/) override { }

  virtual void enterFlow_declaration(SysMLv2GraphicalParser::Flow_declarationContext * /*ctx*/) override { }
  virtual void exitFlow_declaration(SysMLv2GraphicalParser::Flow_declarationContext * /*ctx*/) override { }

  virtual void enterFlow_payload_feature_member(SysMLv2GraphicalParser::Flow_payload_feature_memberContext * /*ctx*/) override { }
  virtual void exitFlow_payload_feature_member(SysMLv2GraphicalParser::Flow_payload_feature_memberContext * /*ctx*/) override { }

  virtual void enterFlow_payload_feature(SysMLv2GraphicalParser::Flow_payload_featureContext * /*ctx*/) override { }
  virtual void exitFlow_payload_feature(SysMLv2GraphicalParser::Flow_payload_featureContext * /*ctx*/) override { }

  virtual void enterPayload_feature(SysMLv2GraphicalParser::Payload_featureContext * /*ctx*/) override { }
  virtual void exitPayload_feature(SysMLv2GraphicalParser::Payload_featureContext * /*ctx*/) override { }

  virtual void enterPayload_feature_specialization_part(SysMLv2GraphicalParser::Payload_feature_specialization_partContext * /*ctx*/) override { }
  virtual void exitPayload_feature_specialization_part(SysMLv2GraphicalParser::Payload_feature_specialization_partContext * /*ctx*/) override { }

  virtual void enterFlow_end_member(SysMLv2GraphicalParser::Flow_end_memberContext * /*ctx*/) override { }
  virtual void exitFlow_end_member(SysMLv2GraphicalParser::Flow_end_memberContext * /*ctx*/) override { }

  virtual void enterFlow_end(SysMLv2GraphicalParser::Flow_endContext * /*ctx*/) override { }
  virtual void exitFlow_end(SysMLv2GraphicalParser::Flow_endContext * /*ctx*/) override { }

  virtual void enterFlow_end_subsetting(SysMLv2GraphicalParser::Flow_end_subsettingContext * /*ctx*/) override { }
  virtual void exitFlow_end_subsetting(SysMLv2GraphicalParser::Flow_end_subsettingContext * /*ctx*/) override { }

  virtual void enterFeature_chain_prefix(SysMLv2GraphicalParser::Feature_chain_prefixContext * /*ctx*/) override { }
  virtual void exitFeature_chain_prefix(SysMLv2GraphicalParser::Feature_chain_prefixContext * /*ctx*/) override { }

  virtual void enterFlow_feature_member(SysMLv2GraphicalParser::Flow_feature_memberContext * /*ctx*/) override { }
  virtual void exitFlow_feature_member(SysMLv2GraphicalParser::Flow_feature_memberContext * /*ctx*/) override { }

  virtual void enterFlow_feature(SysMLv2GraphicalParser::Flow_featureContext * /*ctx*/) override { }
  virtual void exitFlow_feature(SysMLv2GraphicalParser::Flow_featureContext * /*ctx*/) override { }

  virtual void enterFlow_feature_redefinition(SysMLv2GraphicalParser::Flow_feature_redefinitionContext * /*ctx*/) override { }
  virtual void exitFlow_feature_redefinition(SysMLv2GraphicalParser::Flow_feature_redefinitionContext * /*ctx*/) override { }

  virtual void enterAction_definition(SysMLv2GraphicalParser::Action_definitionContext * /*ctx*/) override { }
  virtual void exitAction_definition(SysMLv2GraphicalParser::Action_definitionContext * /*ctx*/) override { }

  virtual void enterAction_body(SysMLv2GraphicalParser::Action_bodyContext * /*ctx*/) override { }
  virtual void exitAction_body(SysMLv2GraphicalParser::Action_bodyContext * /*ctx*/) override { }

  virtual void enterAction_body_item(SysMLv2GraphicalParser::Action_body_itemContext * /*ctx*/) override { }
  virtual void exitAction_body_item(SysMLv2GraphicalParser::Action_body_itemContext * /*ctx*/) override { }

  virtual void enterNon_behavior_body_item(SysMLv2GraphicalParser::Non_behavior_body_itemContext * /*ctx*/) override { }
  virtual void exitNon_behavior_body_item(SysMLv2GraphicalParser::Non_behavior_body_itemContext * /*ctx*/) override { }

  virtual void enterAction_behavior_member(SysMLv2GraphicalParser::Action_behavior_memberContext * /*ctx*/) override { }
  virtual void exitAction_behavior_member(SysMLv2GraphicalParser::Action_behavior_memberContext * /*ctx*/) override { }

  virtual void enterInitial_node_member(SysMLv2GraphicalParser::Initial_node_memberContext * /*ctx*/) override { }
  virtual void exitInitial_node_member(SysMLv2GraphicalParser::Initial_node_memberContext * /*ctx*/) override { }

  virtual void enterAction_node_member(SysMLv2GraphicalParser::Action_node_memberContext * /*ctx*/) override { }
  virtual void exitAction_node_member(SysMLv2GraphicalParser::Action_node_memberContext * /*ctx*/) override { }

  virtual void enterAction_target_succession_member(SysMLv2GraphicalParser::Action_target_succession_memberContext * /*ctx*/) override { }
  virtual void exitAction_target_succession_member(SysMLv2GraphicalParser::Action_target_succession_memberContext * /*ctx*/) override { }

  virtual void enterGuarded_succession_member(SysMLv2GraphicalParser::Guarded_succession_memberContext * /*ctx*/) override { }
  virtual void exitGuarded_succession_member(SysMLv2GraphicalParser::Guarded_succession_memberContext * /*ctx*/) override { }

  virtual void enterAction_usage(SysMLv2GraphicalParser::Action_usageContext * /*ctx*/) override { }
  virtual void exitAction_usage(SysMLv2GraphicalParser::Action_usageContext * /*ctx*/) override { }

  virtual void enterAction_usage_declaration(SysMLv2GraphicalParser::Action_usage_declarationContext * /*ctx*/) override { }
  virtual void exitAction_usage_declaration(SysMLv2GraphicalParser::Action_usage_declarationContext * /*ctx*/) override { }

  virtual void enterPerform_action_usage(SysMLv2GraphicalParser::Perform_action_usageContext * /*ctx*/) override { }
  virtual void exitPerform_action_usage(SysMLv2GraphicalParser::Perform_action_usageContext * /*ctx*/) override { }

  virtual void enterPerform_action_usage_declaration(SysMLv2GraphicalParser::Perform_action_usage_declarationContext * /*ctx*/) override { }
  virtual void exitPerform_action_usage_declaration(SysMLv2GraphicalParser::Perform_action_usage_declarationContext * /*ctx*/) override { }

  virtual void enterAction_node(SysMLv2GraphicalParser::Action_nodeContext * /*ctx*/) override { }
  virtual void exitAction_node(SysMLv2GraphicalParser::Action_nodeContext * /*ctx*/) override { }

  virtual void enterAction_node_usage_declaration(SysMLv2GraphicalParser::Action_node_usage_declarationContext * /*ctx*/) override { }
  virtual void exitAction_node_usage_declaration(SysMLv2GraphicalParser::Action_node_usage_declarationContext * /*ctx*/) override { }

  virtual void enterAction_node_prefix(SysMLv2GraphicalParser::Action_node_prefixContext * /*ctx*/) override { }
  virtual void exitAction_node_prefix(SysMLv2GraphicalParser::Action_node_prefixContext * /*ctx*/) override { }

  virtual void enterControl_node(SysMLv2GraphicalParser::Control_nodeContext * /*ctx*/) override { }
  virtual void exitControl_node(SysMLv2GraphicalParser::Control_nodeContext * /*ctx*/) override { }

  virtual void enterControl_node_prefix(SysMLv2GraphicalParser::Control_node_prefixContext * /*ctx*/) override { }
  virtual void exitControl_node_prefix(SysMLv2GraphicalParser::Control_node_prefixContext * /*ctx*/) override { }

  virtual void enterMerge_node(SysMLv2GraphicalParser::Merge_nodeContext * /*ctx*/) override { }
  virtual void exitMerge_node(SysMLv2GraphicalParser::Merge_nodeContext * /*ctx*/) override { }

  virtual void enterDecision_node(SysMLv2GraphicalParser::Decision_nodeContext * /*ctx*/) override { }
  virtual void exitDecision_node(SysMLv2GraphicalParser::Decision_nodeContext * /*ctx*/) override { }

  virtual void enterJoin_node(SysMLv2GraphicalParser::Join_nodeContext * /*ctx*/) override { }
  virtual void exitJoin_node(SysMLv2GraphicalParser::Join_nodeContext * /*ctx*/) override { }

  virtual void enterFork_node(SysMLv2GraphicalParser::Fork_nodeContext * /*ctx*/) override { }
  virtual void exitFork_node(SysMLv2GraphicalParser::Fork_nodeContext * /*ctx*/) override { }

  virtual void enterAccept_node(SysMLv2GraphicalParser::Accept_nodeContext * /*ctx*/) override { }
  virtual void exitAccept_node(SysMLv2GraphicalParser::Accept_nodeContext * /*ctx*/) override { }

  virtual void enterAccept_node_declaration(SysMLv2GraphicalParser::Accept_node_declarationContext * /*ctx*/) override { }
  virtual void exitAccept_node_declaration(SysMLv2GraphicalParser::Accept_node_declarationContext * /*ctx*/) override { }

  virtual void enterAccept_parameter_part(SysMLv2GraphicalParser::Accept_parameter_partContext * /*ctx*/) override { }
  virtual void exitAccept_parameter_part(SysMLv2GraphicalParser::Accept_parameter_partContext * /*ctx*/) override { }

  virtual void enterPayload_parameter_member(SysMLv2GraphicalParser::Payload_parameter_memberContext * /*ctx*/) override { }
  virtual void exitPayload_parameter_member(SysMLv2GraphicalParser::Payload_parameter_memberContext * /*ctx*/) override { }

  virtual void enterPayload_parameter(SysMLv2GraphicalParser::Payload_parameterContext * /*ctx*/) override { }
  virtual void exitPayload_parameter(SysMLv2GraphicalParser::Payload_parameterContext * /*ctx*/) override { }

  virtual void enterTrigger_value_part(SysMLv2GraphicalParser::Trigger_value_partContext * /*ctx*/) override { }
  virtual void exitTrigger_value_part(SysMLv2GraphicalParser::Trigger_value_partContext * /*ctx*/) override { }

  virtual void enterTrigger_expression(SysMLv2GraphicalParser::Trigger_expressionContext * /*ctx*/) override { }
  virtual void exitTrigger_expression(SysMLv2GraphicalParser::Trigger_expressionContext * /*ctx*/) override { }

  virtual void enterSend_node(SysMLv2GraphicalParser::Send_nodeContext * /*ctx*/) override { }
  virtual void exitSend_node(SysMLv2GraphicalParser::Send_nodeContext * /*ctx*/) override { }

  virtual void enterSend_node_declaration(SysMLv2GraphicalParser::Send_node_declarationContext * /*ctx*/) override { }
  virtual void exitSend_node_declaration(SysMLv2GraphicalParser::Send_node_declarationContext * /*ctx*/) override { }

  virtual void enterSender_receiver_part(SysMLv2GraphicalParser::Sender_receiver_partContext * /*ctx*/) override { }
  virtual void exitSender_receiver_part(SysMLv2GraphicalParser::Sender_receiver_partContext * /*ctx*/) override { }

  virtual void enterNode_parameter_member(SysMLv2GraphicalParser::Node_parameter_memberContext * /*ctx*/) override { }
  virtual void exitNode_parameter_member(SysMLv2GraphicalParser::Node_parameter_memberContext * /*ctx*/) override { }

  virtual void enterNode_parameter(SysMLv2GraphicalParser::Node_parameterContext * /*ctx*/) override { }
  virtual void exitNode_parameter(SysMLv2GraphicalParser::Node_parameterContext * /*ctx*/) override { }

  virtual void enterFeature_binding(SysMLv2GraphicalParser::Feature_bindingContext * /*ctx*/) override { }
  virtual void exitFeature_binding(SysMLv2GraphicalParser::Feature_bindingContext * /*ctx*/) override { }

  virtual void enterAssignment_node(SysMLv2GraphicalParser::Assignment_nodeContext * /*ctx*/) override { }
  virtual void exitAssignment_node(SysMLv2GraphicalParser::Assignment_nodeContext * /*ctx*/) override { }

  virtual void enterAssignment_node_declaration(SysMLv2GraphicalParser::Assignment_node_declarationContext * /*ctx*/) override { }
  virtual void exitAssignment_node_declaration(SysMLv2GraphicalParser::Assignment_node_declarationContext * /*ctx*/) override { }

  virtual void enterAssignment_target_member(SysMLv2GraphicalParser::Assignment_target_memberContext * /*ctx*/) override { }
  virtual void exitAssignment_target_member(SysMLv2GraphicalParser::Assignment_target_memberContext * /*ctx*/) override { }

  virtual void enterAssignment_target_parameter(SysMLv2GraphicalParser::Assignment_target_parameterContext * /*ctx*/) override { }
  virtual void exitAssignment_target_parameter(SysMLv2GraphicalParser::Assignment_target_parameterContext * /*ctx*/) override { }

  virtual void enterAssignment_target_binding(SysMLv2GraphicalParser::Assignment_target_bindingContext * /*ctx*/) override { }
  virtual void exitAssignment_target_binding(SysMLv2GraphicalParser::Assignment_target_bindingContext * /*ctx*/) override { }

  virtual void enterFeature_chain_member(SysMLv2GraphicalParser::Feature_chain_memberContext * /*ctx*/) override { }
  virtual void exitFeature_chain_member(SysMLv2GraphicalParser::Feature_chain_memberContext * /*ctx*/) override { }

  virtual void enterOwned_feature_chain_member(SysMLv2GraphicalParser::Owned_feature_chain_memberContext * /*ctx*/) override { }
  virtual void exitOwned_feature_chain_member(SysMLv2GraphicalParser::Owned_feature_chain_memberContext * /*ctx*/) override { }

  virtual void enterExpression_body(SysMLv2GraphicalParser::Expression_bodyContext * /*ctx*/) override { }
  virtual void exitExpression_body(SysMLv2GraphicalParser::Expression_bodyContext * /*ctx*/) override { }

  virtual void enterTerminate_node(SysMLv2GraphicalParser::Terminate_nodeContext * /*ctx*/) override { }
  virtual void exitTerminate_node(SysMLv2GraphicalParser::Terminate_nodeContext * /*ctx*/) override { }

  virtual void enterIf_node(SysMLv2GraphicalParser::If_nodeContext * /*ctx*/) override { }
  virtual void exitIf_node(SysMLv2GraphicalParser::If_nodeContext * /*ctx*/) override { }

  virtual void enterExpression_parameter_member(SysMLv2GraphicalParser::Expression_parameter_memberContext * /*ctx*/) override { }
  virtual void exitExpression_parameter_member(SysMLv2GraphicalParser::Expression_parameter_memberContext * /*ctx*/) override { }

  virtual void enterAction_body_parameter_member(SysMLv2GraphicalParser::Action_body_parameter_memberContext * /*ctx*/) override { }
  virtual void exitAction_body_parameter_member(SysMLv2GraphicalParser::Action_body_parameter_memberContext * /*ctx*/) override { }

  virtual void enterAction_body_parameter(SysMLv2GraphicalParser::Action_body_parameterContext * /*ctx*/) override { }
  virtual void exitAction_body_parameter(SysMLv2GraphicalParser::Action_body_parameterContext * /*ctx*/) override { }

  virtual void enterIf_node_parameter_member(SysMLv2GraphicalParser::If_node_parameter_memberContext * /*ctx*/) override { }
  virtual void exitIf_node_parameter_member(SysMLv2GraphicalParser::If_node_parameter_memberContext * /*ctx*/) override { }

  virtual void enterWhile_loop_node(SysMLv2GraphicalParser::While_loop_nodeContext * /*ctx*/) override { }
  virtual void exitWhile_loop_node(SysMLv2GraphicalParser::While_loop_nodeContext * /*ctx*/) override { }

  virtual void enterFor_loop_node(SysMLv2GraphicalParser::For_loop_nodeContext * /*ctx*/) override { }
  virtual void exitFor_loop_node(SysMLv2GraphicalParser::For_loop_nodeContext * /*ctx*/) override { }

  virtual void enterFor_variable_declaration_member(SysMLv2GraphicalParser::For_variable_declaration_memberContext * /*ctx*/) override { }
  virtual void exitFor_variable_declaration_member(SysMLv2GraphicalParser::For_variable_declaration_memberContext * /*ctx*/) override { }

  virtual void enterFor_variable_declaration(SysMLv2GraphicalParser::For_variable_declarationContext * /*ctx*/) override { }
  virtual void exitFor_variable_declaration(SysMLv2GraphicalParser::For_variable_declarationContext * /*ctx*/) override { }

  virtual void enterAction_target_succession(SysMLv2GraphicalParser::Action_target_successionContext * /*ctx*/) override { }
  virtual void exitAction_target_succession(SysMLv2GraphicalParser::Action_target_successionContext * /*ctx*/) override { }

  virtual void enterTarget_succession(SysMLv2GraphicalParser::Target_successionContext * /*ctx*/) override { }
  virtual void exitTarget_succession(SysMLv2GraphicalParser::Target_successionContext * /*ctx*/) override { }

  virtual void enterGuarded_target_succession(SysMLv2GraphicalParser::Guarded_target_successionContext * /*ctx*/) override { }
  virtual void exitGuarded_target_succession(SysMLv2GraphicalParser::Guarded_target_successionContext * /*ctx*/) override { }

  virtual void enterDefault_target_succession(SysMLv2GraphicalParser::Default_target_successionContext * /*ctx*/) override { }
  virtual void exitDefault_target_succession(SysMLv2GraphicalParser::Default_target_successionContext * /*ctx*/) override { }

  virtual void enterGuarded_succession(SysMLv2GraphicalParser::Guarded_successionContext * /*ctx*/) override { }
  virtual void exitGuarded_succession(SysMLv2GraphicalParser::Guarded_successionContext * /*ctx*/) override { }

  virtual void enterState_definition(SysMLv2GraphicalParser::State_definitionContext * /*ctx*/) override { }
  virtual void exitState_definition(SysMLv2GraphicalParser::State_definitionContext * /*ctx*/) override { }

  virtual void enterState_def_body(SysMLv2GraphicalParser::State_def_bodyContext * /*ctx*/) override { }
  virtual void exitState_def_body(SysMLv2GraphicalParser::State_def_bodyContext * /*ctx*/) override { }

  virtual void enterState_body_item(SysMLv2GraphicalParser::State_body_itemContext * /*ctx*/) override { }
  virtual void exitState_body_item(SysMLv2GraphicalParser::State_body_itemContext * /*ctx*/) override { }

  virtual void enterEntry_action_member(SysMLv2GraphicalParser::Entry_action_memberContext * /*ctx*/) override { }
  virtual void exitEntry_action_member(SysMLv2GraphicalParser::Entry_action_memberContext * /*ctx*/) override { }

  virtual void enterDo_action_member(SysMLv2GraphicalParser::Do_action_memberContext * /*ctx*/) override { }
  virtual void exitDo_action_member(SysMLv2GraphicalParser::Do_action_memberContext * /*ctx*/) override { }

  virtual void enterExit_action_member(SysMLv2GraphicalParser::Exit_action_memberContext * /*ctx*/) override { }
  virtual void exitExit_action_member(SysMLv2GraphicalParser::Exit_action_memberContext * /*ctx*/) override { }

  virtual void enterEntry_transition_member(SysMLv2GraphicalParser::Entry_transition_memberContext * /*ctx*/) override { }
  virtual void exitEntry_transition_member(SysMLv2GraphicalParser::Entry_transition_memberContext * /*ctx*/) override { }

  virtual void enterState_action_usage(SysMLv2GraphicalParser::State_action_usageContext * /*ctx*/) override { }
  virtual void exitState_action_usage(SysMLv2GraphicalParser::State_action_usageContext * /*ctx*/) override { }

  virtual void enterEmpty_action_usage(SysMLv2GraphicalParser::Empty_action_usageContext * /*ctx*/) override { }
  virtual void exitEmpty_action_usage(SysMLv2GraphicalParser::Empty_action_usageContext * /*ctx*/) override { }

  virtual void enterState_perform_action_uage(SysMLv2GraphicalParser::State_perform_action_uageContext * /*ctx*/) override { }
  virtual void exitState_perform_action_uage(SysMLv2GraphicalParser::State_perform_action_uageContext * /*ctx*/) override { }

  virtual void enterState_accept_action_usage(SysMLv2GraphicalParser::State_accept_action_usageContext * /*ctx*/) override { }
  virtual void exitState_accept_action_usage(SysMLv2GraphicalParser::State_accept_action_usageContext * /*ctx*/) override { }

  virtual void enterState_send_action_usage(SysMLv2GraphicalParser::State_send_action_usageContext * /*ctx*/) override { }
  virtual void exitState_send_action_usage(SysMLv2GraphicalParser::State_send_action_usageContext * /*ctx*/) override { }

  virtual void enterState_assignment_action_usage(SysMLv2GraphicalParser::State_assignment_action_usageContext * /*ctx*/) override { }
  virtual void exitState_assignment_action_usage(SysMLv2GraphicalParser::State_assignment_action_usageContext * /*ctx*/) override { }

  virtual void enterTransition_usage_member(SysMLv2GraphicalParser::Transition_usage_memberContext * /*ctx*/) override { }
  virtual void exitTransition_usage_member(SysMLv2GraphicalParser::Transition_usage_memberContext * /*ctx*/) override { }

  virtual void enterTarget_transition_usage_member(SysMLv2GraphicalParser::Target_transition_usage_memberContext * /*ctx*/) override { }
  virtual void exitTarget_transition_usage_member(SysMLv2GraphicalParser::Target_transition_usage_memberContext * /*ctx*/) override { }

  virtual void enterState_usage(SysMLv2GraphicalParser::State_usageContext * /*ctx*/) override { }
  virtual void exitState_usage(SysMLv2GraphicalParser::State_usageContext * /*ctx*/) override { }

  virtual void enterState_usage_body(SysMLv2GraphicalParser::State_usage_bodyContext * /*ctx*/) override { }
  virtual void exitState_usage_body(SysMLv2GraphicalParser::State_usage_bodyContext * /*ctx*/) override { }

  virtual void enterExhibit_state_usage(SysMLv2GraphicalParser::Exhibit_state_usageContext * /*ctx*/) override { }
  virtual void exitExhibit_state_usage(SysMLv2GraphicalParser::Exhibit_state_usageContext * /*ctx*/) override { }

  virtual void enterTransition_usage(SysMLv2GraphicalParser::Transition_usageContext * /*ctx*/) override { }
  virtual void exitTransition_usage(SysMLv2GraphicalParser::Transition_usageContext * /*ctx*/) override { }

  virtual void enterTarget_transition_usage(SysMLv2GraphicalParser::Target_transition_usageContext * /*ctx*/) override { }
  virtual void exitTarget_transition_usage(SysMLv2GraphicalParser::Target_transition_usageContext * /*ctx*/) override { }

  virtual void enterTrigger_action_member(SysMLv2GraphicalParser::Trigger_action_memberContext * /*ctx*/) override { }
  virtual void exitTrigger_action_member(SysMLv2GraphicalParser::Trigger_action_memberContext * /*ctx*/) override { }

  virtual void enterTrigger_action(SysMLv2GraphicalParser::Trigger_actionContext * /*ctx*/) override { }
  virtual void exitTrigger_action(SysMLv2GraphicalParser::Trigger_actionContext * /*ctx*/) override { }

  virtual void enterGuard_expression_member(SysMLv2GraphicalParser::Guard_expression_memberContext * /*ctx*/) override { }
  virtual void exitGuard_expression_member(SysMLv2GraphicalParser::Guard_expression_memberContext * /*ctx*/) override { }

  virtual void enterEffect_behavior_member(SysMLv2GraphicalParser::Effect_behavior_memberContext * /*ctx*/) override { }
  virtual void exitEffect_behavior_member(SysMLv2GraphicalParser::Effect_behavior_memberContext * /*ctx*/) override { }

  virtual void enterEffect_behavior_usage(SysMLv2GraphicalParser::Effect_behavior_usageContext * /*ctx*/) override { }
  virtual void exitEffect_behavior_usage(SysMLv2GraphicalParser::Effect_behavior_usageContext * /*ctx*/) override { }

  virtual void enterTransition_perform_action_usage(SysMLv2GraphicalParser::Transition_perform_action_usageContext * /*ctx*/) override { }
  virtual void exitTransition_perform_action_usage(SysMLv2GraphicalParser::Transition_perform_action_usageContext * /*ctx*/) override { }

  virtual void enterTransition_accept_action_usage(SysMLv2GraphicalParser::Transition_accept_action_usageContext * /*ctx*/) override { }
  virtual void exitTransition_accept_action_usage(SysMLv2GraphicalParser::Transition_accept_action_usageContext * /*ctx*/) override { }

  virtual void enterTransition_send_action_usage(SysMLv2GraphicalParser::Transition_send_action_usageContext * /*ctx*/) override { }
  virtual void exitTransition_send_action_usage(SysMLv2GraphicalParser::Transition_send_action_usageContext * /*ctx*/) override { }

  virtual void enterTransition_assignment_action_usage(SysMLv2GraphicalParser::Transition_assignment_action_usageContext * /*ctx*/) override { }
  virtual void exitTransition_assignment_action_usage(SysMLv2GraphicalParser::Transition_assignment_action_usageContext * /*ctx*/) override { }

  virtual void enterTransition_succession_member(SysMLv2GraphicalParser::Transition_succession_memberContext * /*ctx*/) override { }
  virtual void exitTransition_succession_member(SysMLv2GraphicalParser::Transition_succession_memberContext * /*ctx*/) override { }

  virtual void enterTransition_succession(SysMLv2GraphicalParser::Transition_successionContext * /*ctx*/) override { }
  virtual void exitTransition_succession(SysMLv2GraphicalParser::Transition_successionContext * /*ctx*/) override { }

  virtual void enterCalculation_definition(SysMLv2GraphicalParser::Calculation_definitionContext * /*ctx*/) override { }
  virtual void exitCalculation_definition(SysMLv2GraphicalParser::Calculation_definitionContext * /*ctx*/) override { }

  virtual void enterCalculation_usage(SysMLv2GraphicalParser::Calculation_usageContext * /*ctx*/) override { }
  virtual void exitCalculation_usage(SysMLv2GraphicalParser::Calculation_usageContext * /*ctx*/) override { }

  virtual void enterCalculation_body(SysMLv2GraphicalParser::Calculation_bodyContext * /*ctx*/) override { }
  virtual void exitCalculation_body(SysMLv2GraphicalParser::Calculation_bodyContext * /*ctx*/) override { }

  virtual void enterCalculation_body_part(SysMLv2GraphicalParser::Calculation_body_partContext * /*ctx*/) override { }
  virtual void exitCalculation_body_part(SysMLv2GraphicalParser::Calculation_body_partContext * /*ctx*/) override { }

  virtual void enterCalculation_body_item(SysMLv2GraphicalParser::Calculation_body_itemContext * /*ctx*/) override { }
  virtual void exitCalculation_body_item(SysMLv2GraphicalParser::Calculation_body_itemContext * /*ctx*/) override { }

  virtual void enterReturn_parameter_member(SysMLv2GraphicalParser::Return_parameter_memberContext * /*ctx*/) override { }
  virtual void exitReturn_parameter_member(SysMLv2GraphicalParser::Return_parameter_memberContext * /*ctx*/) override { }

  virtual void enterResult_expression_member(SysMLv2GraphicalParser::Result_expression_memberContext * /*ctx*/) override { }
  virtual void exitResult_expression_member(SysMLv2GraphicalParser::Result_expression_memberContext * /*ctx*/) override { }

  virtual void enterConstraint_definition(SysMLv2GraphicalParser::Constraint_definitionContext * /*ctx*/) override { }
  virtual void exitConstraint_definition(SysMLv2GraphicalParser::Constraint_definitionContext * /*ctx*/) override { }

  virtual void enterConstraint_usage(SysMLv2GraphicalParser::Constraint_usageContext * /*ctx*/) override { }
  virtual void exitConstraint_usage(SysMLv2GraphicalParser::Constraint_usageContext * /*ctx*/) override { }

  virtual void enterAssert_constriant_usage(SysMLv2GraphicalParser::Assert_constriant_usageContext * /*ctx*/) override { }
  virtual void exitAssert_constriant_usage(SysMLv2GraphicalParser::Assert_constriant_usageContext * /*ctx*/) override { }

  virtual void enterConstraint_usage_declaration(SysMLv2GraphicalParser::Constraint_usage_declarationContext * /*ctx*/) override { }
  virtual void exitConstraint_usage_declaration(SysMLv2GraphicalParser::Constraint_usage_declarationContext * /*ctx*/) override { }

  virtual void enterRequirement_definition(SysMLv2GraphicalParser::Requirement_definitionContext * /*ctx*/) override { }
  virtual void exitRequirement_definition(SysMLv2GraphicalParser::Requirement_definitionContext * /*ctx*/) override { }

  virtual void enterRequirement_body(SysMLv2GraphicalParser::Requirement_bodyContext * /*ctx*/) override { }
  virtual void exitRequirement_body(SysMLv2GraphicalParser::Requirement_bodyContext * /*ctx*/) override { }

  virtual void enterRequirement_body_item(SysMLv2GraphicalParser::Requirement_body_itemContext * /*ctx*/) override { }
  virtual void exitRequirement_body_item(SysMLv2GraphicalParser::Requirement_body_itemContext * /*ctx*/) override { }

  virtual void enterSubject_member(SysMLv2GraphicalParser::Subject_memberContext * /*ctx*/) override { }
  virtual void exitSubject_member(SysMLv2GraphicalParser::Subject_memberContext * /*ctx*/) override { }

  virtual void enterSubject_usage(SysMLv2GraphicalParser::Subject_usageContext * /*ctx*/) override { }
  virtual void exitSubject_usage(SysMLv2GraphicalParser::Subject_usageContext * /*ctx*/) override { }

  virtual void enterRequirement_constraint_member(SysMLv2GraphicalParser::Requirement_constraint_memberContext * /*ctx*/) override { }
  virtual void exitRequirement_constraint_member(SysMLv2GraphicalParser::Requirement_constraint_memberContext * /*ctx*/) override { }

  virtual void enterRequriement_kind(SysMLv2GraphicalParser::Requriement_kindContext * /*ctx*/) override { }
  virtual void exitRequriement_kind(SysMLv2GraphicalParser::Requriement_kindContext * /*ctx*/) override { }

  virtual void enterRequirement_constraint_usage(SysMLv2GraphicalParser::Requirement_constraint_usageContext * /*ctx*/) override { }
  virtual void exitRequirement_constraint_usage(SysMLv2GraphicalParser::Requirement_constraint_usageContext * /*ctx*/) override { }

  virtual void enterFramed_concern_member(SysMLv2GraphicalParser::Framed_concern_memberContext * /*ctx*/) override { }
  virtual void exitFramed_concern_member(SysMLv2GraphicalParser::Framed_concern_memberContext * /*ctx*/) override { }

  virtual void enterFramed_concern_usage(SysMLv2GraphicalParser::Framed_concern_usageContext * /*ctx*/) override { }
  virtual void exitFramed_concern_usage(SysMLv2GraphicalParser::Framed_concern_usageContext * /*ctx*/) override { }

  virtual void enterActor_member(SysMLv2GraphicalParser::Actor_memberContext * /*ctx*/) override { }
  virtual void exitActor_member(SysMLv2GraphicalParser::Actor_memberContext * /*ctx*/) override { }

  virtual void enterActor_usage(SysMLv2GraphicalParser::Actor_usageContext * /*ctx*/) override { }
  virtual void exitActor_usage(SysMLv2GraphicalParser::Actor_usageContext * /*ctx*/) override { }

  virtual void enterStakeholder_member(SysMLv2GraphicalParser::Stakeholder_memberContext * /*ctx*/) override { }
  virtual void exitStakeholder_member(SysMLv2GraphicalParser::Stakeholder_memberContext * /*ctx*/) override { }

  virtual void enterStakeholder_usage(SysMLv2GraphicalParser::Stakeholder_usageContext * /*ctx*/) override { }
  virtual void exitStakeholder_usage(SysMLv2GraphicalParser::Stakeholder_usageContext * /*ctx*/) override { }

  virtual void enterRequirement_usage(SysMLv2GraphicalParser::Requirement_usageContext * /*ctx*/) override { }
  virtual void exitRequirement_usage(SysMLv2GraphicalParser::Requirement_usageContext * /*ctx*/) override { }

  virtual void enterSatisfy_requirement_usage(SysMLv2GraphicalParser::Satisfy_requirement_usageContext * /*ctx*/) override { }
  virtual void exitSatisfy_requirement_usage(SysMLv2GraphicalParser::Satisfy_requirement_usageContext * /*ctx*/) override { }

  virtual void enterSatisfaction_subject_member(SysMLv2GraphicalParser::Satisfaction_subject_memberContext * /*ctx*/) override { }
  virtual void exitSatisfaction_subject_member(SysMLv2GraphicalParser::Satisfaction_subject_memberContext * /*ctx*/) override { }

  virtual void enterSatisfaction_parameter(SysMLv2GraphicalParser::Satisfaction_parameterContext * /*ctx*/) override { }
  virtual void exitSatisfaction_parameter(SysMLv2GraphicalParser::Satisfaction_parameterContext * /*ctx*/) override { }

  virtual void enterSatisfaction_feature_value(SysMLv2GraphicalParser::Satisfaction_feature_valueContext * /*ctx*/) override { }
  virtual void exitSatisfaction_feature_value(SysMLv2GraphicalParser::Satisfaction_feature_valueContext * /*ctx*/) override { }

  virtual void enterSatisfaction_reference_expression(SysMLv2GraphicalParser::Satisfaction_reference_expressionContext * /*ctx*/) override { }
  virtual void exitSatisfaction_reference_expression(SysMLv2GraphicalParser::Satisfaction_reference_expressionContext * /*ctx*/) override { }

  virtual void enterConcern_definition(SysMLv2GraphicalParser::Concern_definitionContext * /*ctx*/) override { }
  virtual void exitConcern_definition(SysMLv2GraphicalParser::Concern_definitionContext * /*ctx*/) override { }

  virtual void enterConcern_usage(SysMLv2GraphicalParser::Concern_usageContext * /*ctx*/) override { }
  virtual void exitConcern_usage(SysMLv2GraphicalParser::Concern_usageContext * /*ctx*/) override { }

  virtual void enterCase_definition(SysMLv2GraphicalParser::Case_definitionContext * /*ctx*/) override { }
  virtual void exitCase_definition(SysMLv2GraphicalParser::Case_definitionContext * /*ctx*/) override { }

  virtual void enterCase_usage(SysMLv2GraphicalParser::Case_usageContext * /*ctx*/) override { }
  virtual void exitCase_usage(SysMLv2GraphicalParser::Case_usageContext * /*ctx*/) override { }

  virtual void enterCase_body(SysMLv2GraphicalParser::Case_bodyContext * /*ctx*/) override { }
  virtual void exitCase_body(SysMLv2GraphicalParser::Case_bodyContext * /*ctx*/) override { }

  virtual void enterCase_body_item(SysMLv2GraphicalParser::Case_body_itemContext * /*ctx*/) override { }
  virtual void exitCase_body_item(SysMLv2GraphicalParser::Case_body_itemContext * /*ctx*/) override { }

  virtual void enterObjective_member(SysMLv2GraphicalParser::Objective_memberContext * /*ctx*/) override { }
  virtual void exitObjective_member(SysMLv2GraphicalParser::Objective_memberContext * /*ctx*/) override { }

  virtual void enterObjective_requirement_usage(SysMLv2GraphicalParser::Objective_requirement_usageContext * /*ctx*/) override { }
  virtual void exitObjective_requirement_usage(SysMLv2GraphicalParser::Objective_requirement_usageContext * /*ctx*/) override { }

  virtual void enterAnalysis_case_definition(SysMLv2GraphicalParser::Analysis_case_definitionContext * /*ctx*/) override { }
  virtual void exitAnalysis_case_definition(SysMLv2GraphicalParser::Analysis_case_definitionContext * /*ctx*/) override { }

  virtual void enterAnalysis_case_usage(SysMLv2GraphicalParser::Analysis_case_usageContext * /*ctx*/) override { }
  virtual void exitAnalysis_case_usage(SysMLv2GraphicalParser::Analysis_case_usageContext * /*ctx*/) override { }

  virtual void enterVerification_case_definition(SysMLv2GraphicalParser::Verification_case_definitionContext * /*ctx*/) override { }
  virtual void exitVerification_case_definition(SysMLv2GraphicalParser::Verification_case_definitionContext * /*ctx*/) override { }

  virtual void enterVerification_case_usage(SysMLv2GraphicalParser::Verification_case_usageContext * /*ctx*/) override { }
  virtual void exitVerification_case_usage(SysMLv2GraphicalParser::Verification_case_usageContext * /*ctx*/) override { }

  virtual void enterRequirement_verification_member(SysMLv2GraphicalParser::Requirement_verification_memberContext * /*ctx*/) override { }
  virtual void exitRequirement_verification_member(SysMLv2GraphicalParser::Requirement_verification_memberContext * /*ctx*/) override { }

  virtual void enterRequirement_verification_usage(SysMLv2GraphicalParser::Requirement_verification_usageContext * /*ctx*/) override { }
  virtual void exitRequirement_verification_usage(SysMLv2GraphicalParser::Requirement_verification_usageContext * /*ctx*/) override { }

  virtual void enterUse_case_definition(SysMLv2GraphicalParser::Use_case_definitionContext * /*ctx*/) override { }
  virtual void exitUse_case_definition(SysMLv2GraphicalParser::Use_case_definitionContext * /*ctx*/) override { }

  virtual void enterUse_case_usage(SysMLv2GraphicalParser::Use_case_usageContext * /*ctx*/) override { }
  virtual void exitUse_case_usage(SysMLv2GraphicalParser::Use_case_usageContext * /*ctx*/) override { }

  virtual void enterInclude_use_case_usage(SysMLv2GraphicalParser::Include_use_case_usageContext * /*ctx*/) override { }
  virtual void exitInclude_use_case_usage(SysMLv2GraphicalParser::Include_use_case_usageContext * /*ctx*/) override { }

  virtual void enterView_definition(SysMLv2GraphicalParser::View_definitionContext * /*ctx*/) override { }
  virtual void exitView_definition(SysMLv2GraphicalParser::View_definitionContext * /*ctx*/) override { }

  virtual void enterView_definition_body(SysMLv2GraphicalParser::View_definition_bodyContext * /*ctx*/) override { }
  virtual void exitView_definition_body(SysMLv2GraphicalParser::View_definition_bodyContext * /*ctx*/) override { }

  virtual void enterView_definition_body_item(SysMLv2GraphicalParser::View_definition_body_itemContext * /*ctx*/) override { }
  virtual void exitView_definition_body_item(SysMLv2GraphicalParser::View_definition_body_itemContext * /*ctx*/) override { }

  virtual void enterView_rendering_member(SysMLv2GraphicalParser::View_rendering_memberContext * /*ctx*/) override { }
  virtual void exitView_rendering_member(SysMLv2GraphicalParser::View_rendering_memberContext * /*ctx*/) override { }

  virtual void enterView_rendering_usage(SysMLv2GraphicalParser::View_rendering_usageContext * /*ctx*/) override { }
  virtual void exitView_rendering_usage(SysMLv2GraphicalParser::View_rendering_usageContext * /*ctx*/) override { }

  virtual void enterView_usage(SysMLv2GraphicalParser::View_usageContext * /*ctx*/) override { }
  virtual void exitView_usage(SysMLv2GraphicalParser::View_usageContext * /*ctx*/) override { }

  virtual void enterView_body(SysMLv2GraphicalParser::View_bodyContext * /*ctx*/) override { }
  virtual void exitView_body(SysMLv2GraphicalParser::View_bodyContext * /*ctx*/) override { }

  virtual void enterView_body_item(SysMLv2GraphicalParser::View_body_itemContext * /*ctx*/) override { }
  virtual void exitView_body_item(SysMLv2GraphicalParser::View_body_itemContext * /*ctx*/) override { }

  virtual void enterExpose(SysMLv2GraphicalParser::ExposeContext * /*ctx*/) override { }
  virtual void exitExpose(SysMLv2GraphicalParser::ExposeContext * /*ctx*/) override { }

  virtual void enterMembership_expose(SysMLv2GraphicalParser::Membership_exposeContext * /*ctx*/) override { }
  virtual void exitMembership_expose(SysMLv2GraphicalParser::Membership_exposeContext * /*ctx*/) override { }

  virtual void enterNamespace_expose(SysMLv2GraphicalParser::Namespace_exposeContext * /*ctx*/) override { }
  virtual void exitNamespace_expose(SysMLv2GraphicalParser::Namespace_exposeContext * /*ctx*/) override { }

  virtual void enterViewpoint_definition(SysMLv2GraphicalParser::Viewpoint_definitionContext * /*ctx*/) override { }
  virtual void exitViewpoint_definition(SysMLv2GraphicalParser::Viewpoint_definitionContext * /*ctx*/) override { }

  virtual void enterViewpoint_usage(SysMLv2GraphicalParser::Viewpoint_usageContext * /*ctx*/) override { }
  virtual void exitViewpoint_usage(SysMLv2GraphicalParser::Viewpoint_usageContext * /*ctx*/) override { }

  virtual void enterRendering_definition(SysMLv2GraphicalParser::Rendering_definitionContext * /*ctx*/) override { }
  virtual void exitRendering_definition(SysMLv2GraphicalParser::Rendering_definitionContext * /*ctx*/) override { }

  virtual void enterRendering_usage(SysMLv2GraphicalParser::Rendering_usageContext * /*ctx*/) override { }
  virtual void exitRendering_usage(SysMLv2GraphicalParser::Rendering_usageContext * /*ctx*/) override { }

  virtual void enterMetadata_definition(SysMLv2GraphicalParser::Metadata_definitionContext * /*ctx*/) override { }
  virtual void exitMetadata_definition(SysMLv2GraphicalParser::Metadata_definitionContext * /*ctx*/) override { }

  virtual void enterPrefix_metadata_annotation(SysMLv2GraphicalParser::Prefix_metadata_annotationContext * /*ctx*/) override { }
  virtual void exitPrefix_metadata_annotation(SysMLv2GraphicalParser::Prefix_metadata_annotationContext * /*ctx*/) override { }

  virtual void enterPrefix_metadata_member(SysMLv2GraphicalParser::Prefix_metadata_memberContext * /*ctx*/) override { }
  virtual void exitPrefix_metadata_member(SysMLv2GraphicalParser::Prefix_metadata_memberContext * /*ctx*/) override { }

  virtual void enterPrefix_metadata_usage(SysMLv2GraphicalParser::Prefix_metadata_usageContext * /*ctx*/) override { }
  virtual void exitPrefix_metadata_usage(SysMLv2GraphicalParser::Prefix_metadata_usageContext * /*ctx*/) override { }

  virtual void enterMetadata_usage(SysMLv2GraphicalParser::Metadata_usageContext * /*ctx*/) override { }
  virtual void exitMetadata_usage(SysMLv2GraphicalParser::Metadata_usageContext * /*ctx*/) override { }

  virtual void enterMetadata_usage_declaration(SysMLv2GraphicalParser::Metadata_usage_declarationContext * /*ctx*/) override { }
  virtual void exitMetadata_usage_declaration(SysMLv2GraphicalParser::Metadata_usage_declarationContext * /*ctx*/) override { }

  virtual void enterMetadata_body(SysMLv2GraphicalParser::Metadata_bodyContext * /*ctx*/) override { }
  virtual void exitMetadata_body(SysMLv2GraphicalParser::Metadata_bodyContext * /*ctx*/) override { }

  virtual void enterMetadata_body_usage_member(SysMLv2GraphicalParser::Metadata_body_usage_memberContext * /*ctx*/) override { }
  virtual void exitMetadata_body_usage_member(SysMLv2GraphicalParser::Metadata_body_usage_memberContext * /*ctx*/) override { }

  virtual void enterMetadata_body_usage(SysMLv2GraphicalParser::Metadata_body_usageContext * /*ctx*/) override { }
  virtual void exitMetadata_body_usage(SysMLv2GraphicalParser::Metadata_body_usageContext * /*ctx*/) override { }

  virtual void enterExtended_definition(SysMLv2GraphicalParser::Extended_definitionContext * /*ctx*/) override { }
  virtual void exitExtended_definition(SysMLv2GraphicalParser::Extended_definitionContext * /*ctx*/) override { }

  virtual void enterExtended_usage(SysMLv2GraphicalParser::Extended_usageContext * /*ctx*/) override { }
  virtual void exitExtended_usage(SysMLv2GraphicalParser::Extended_usageContext * /*ctx*/) override { }

  virtual void enterDefined_by(SysMLv2GraphicalParser::Defined_byContext * /*ctx*/) override { }
  virtual void exitDefined_by(SysMLv2GraphicalParser::Defined_byContext * /*ctx*/) override { }

  virtual void enterElements(SysMLv2GraphicalParser::ElementsContext * /*ctx*/) override { }
  virtual void exitElements(SysMLv2GraphicalParser::ElementsContext * /*ctx*/) override { }

  virtual void enterRelationship_owned_elements(SysMLv2GraphicalParser::Relationship_owned_elementsContext * /*ctx*/) override { }
  virtual void exitRelationship_owned_elements(SysMLv2GraphicalParser::Relationship_owned_elementsContext * /*ctx*/) override { }

  virtual void enterRelationship_owned_element(SysMLv2GraphicalParser::Relationship_owned_elementContext * /*ctx*/) override { }
  virtual void exitRelationship_owned_element(SysMLv2GraphicalParser::Relationship_owned_elementContext * /*ctx*/) override { }

  virtual void enterOwned_related_element(SysMLv2GraphicalParser::Owned_related_elementContext * /*ctx*/) override { }
  virtual void exitOwned_related_element(SysMLv2GraphicalParser::Owned_related_elementContext * /*ctx*/) override { }

  virtual void enterNamespace(SysMLv2GraphicalParser::NamespaceContext * /*ctx*/) override { }
  virtual void exitNamespace(SysMLv2GraphicalParser::NamespaceContext * /*ctx*/) override { }

  virtual void enterNamespace_declaration(SysMLv2GraphicalParser::Namespace_declarationContext * /*ctx*/) override { }
  virtual void exitNamespace_declaration(SysMLv2GraphicalParser::Namespace_declarationContext * /*ctx*/) override { }

  virtual void enterNamespace_body(SysMLv2GraphicalParser::Namespace_bodyContext * /*ctx*/) override { }
  virtual void exitNamespace_body(SysMLv2GraphicalParser::Namespace_bodyContext * /*ctx*/) override { }

  virtual void enterNamespace_body_elements(SysMLv2GraphicalParser::Namespace_body_elementsContext * /*ctx*/) override { }
  virtual void exitNamespace_body_elements(SysMLv2GraphicalParser::Namespace_body_elementsContext * /*ctx*/) override { }

  virtual void enterNamespace_body_element(SysMLv2GraphicalParser::Namespace_body_elementContext * /*ctx*/) override { }
  virtual void exitNamespace_body_element(SysMLv2GraphicalParser::Namespace_body_elementContext * /*ctx*/) override { }

  virtual void enterMember_prefix(SysMLv2GraphicalParser::Member_prefixContext * /*ctx*/) override { }
  virtual void exitMember_prefix(SysMLv2GraphicalParser::Member_prefixContext * /*ctx*/) override { }

  virtual void enterVisibility_indicator(SysMLv2GraphicalParser::Visibility_indicatorContext * /*ctx*/) override { }
  virtual void exitVisibility_indicator(SysMLv2GraphicalParser::Visibility_indicatorContext * /*ctx*/) override { }

  virtual void enterNamespace_member(SysMLv2GraphicalParser::Namespace_memberContext * /*ctx*/) override { }
  virtual void exitNamespace_member(SysMLv2GraphicalParser::Namespace_memberContext * /*ctx*/) override { }

  virtual void enterNon_feature_member(SysMLv2GraphicalParser::Non_feature_memberContext * /*ctx*/) override { }
  virtual void exitNon_feature_member(SysMLv2GraphicalParser::Non_feature_memberContext * /*ctx*/) override { }

  virtual void enterNamespace_feature_member(SysMLv2GraphicalParser::Namespace_feature_memberContext * /*ctx*/) override { }
  virtual void exitNamespace_feature_member(SysMLv2GraphicalParser::Namespace_feature_memberContext * /*ctx*/) override { }

  virtual void enterNamespace_import(SysMLv2GraphicalParser::Namespace_importContext * /*ctx*/) override { }
  virtual void exitNamespace_import(SysMLv2GraphicalParser::Namespace_importContext * /*ctx*/) override { }

  virtual void enterImport_declaration(SysMLv2GraphicalParser::Import_declarationContext * /*ctx*/) override { }
  virtual void exitImport_declaration(SysMLv2GraphicalParser::Import_declarationContext * /*ctx*/) override { }

  virtual void enterMembership_import(SysMLv2GraphicalParser::Membership_importContext * /*ctx*/) override { }
  virtual void exitMembership_import(SysMLv2GraphicalParser::Membership_importContext * /*ctx*/) override { }

  virtual void enterFilter_package(SysMLv2GraphicalParser::Filter_packageContext * /*ctx*/) override { }
  virtual void exitFilter_package(SysMLv2GraphicalParser::Filter_packageContext * /*ctx*/) override { }

  virtual void enterFilter_package_member(SysMLv2GraphicalParser::Filter_package_memberContext * /*ctx*/) override { }
  virtual void exitFilter_package_member(SysMLv2GraphicalParser::Filter_package_memberContext * /*ctx*/) override { }

  virtual void enterElement(SysMLv2GraphicalParser::ElementContext * /*ctx*/) override { }
  virtual void exitElement(SysMLv2GraphicalParser::ElementContext * /*ctx*/) override { }

  virtual void enterNon_feature_element(SysMLv2GraphicalParser::Non_feature_elementContext * /*ctx*/) override { }
  virtual void exitNon_feature_element(SysMLv2GraphicalParser::Non_feature_elementContext * /*ctx*/) override { }

  virtual void enterFeature_element(SysMLv2GraphicalParser::Feature_elementContext * /*ctx*/) override { }
  virtual void exitFeature_element(SysMLv2GraphicalParser::Feature_elementContext * /*ctx*/) override { }

  virtual void enterAdditional_options(SysMLv2GraphicalParser::Additional_optionsContext * /*ctx*/) override { }
  virtual void exitAdditional_options(SysMLv2GraphicalParser::Additional_optionsContext * /*ctx*/) override { }

  virtual void enterType(SysMLv2GraphicalParser::TypeContext * /*ctx*/) override { }
  virtual void exitType(SysMLv2GraphicalParser::TypeContext * /*ctx*/) override { }

  virtual void enterType_prefix(SysMLv2GraphicalParser::Type_prefixContext * /*ctx*/) override { }
  virtual void exitType_prefix(SysMLv2GraphicalParser::Type_prefixContext * /*ctx*/) override { }

  virtual void enterType_declaration(SysMLv2GraphicalParser::Type_declarationContext * /*ctx*/) override { }
  virtual void exitType_declaration(SysMLv2GraphicalParser::Type_declarationContext * /*ctx*/) override { }

  virtual void enterSpecialization_part(SysMLv2GraphicalParser::Specialization_partContext * /*ctx*/) override { }
  virtual void exitSpecialization_part(SysMLv2GraphicalParser::Specialization_partContext * /*ctx*/) override { }

  virtual void enterConjugation_part(SysMLv2GraphicalParser::Conjugation_partContext * /*ctx*/) override { }
  virtual void exitConjugation_part(SysMLv2GraphicalParser::Conjugation_partContext * /*ctx*/) override { }

  virtual void enterType_relationship_part(SysMLv2GraphicalParser::Type_relationship_partContext * /*ctx*/) override { }
  virtual void exitType_relationship_part(SysMLv2GraphicalParser::Type_relationship_partContext * /*ctx*/) override { }

  virtual void enterDisjoining_part(SysMLv2GraphicalParser::Disjoining_partContext * /*ctx*/) override { }
  virtual void exitDisjoining_part(SysMLv2GraphicalParser::Disjoining_partContext * /*ctx*/) override { }

  virtual void enterUnioning_part(SysMLv2GraphicalParser::Unioning_partContext * /*ctx*/) override { }
  virtual void exitUnioning_part(SysMLv2GraphicalParser::Unioning_partContext * /*ctx*/) override { }

  virtual void enterIntersecting_part(SysMLv2GraphicalParser::Intersecting_partContext * /*ctx*/) override { }
  virtual void exitIntersecting_part(SysMLv2GraphicalParser::Intersecting_partContext * /*ctx*/) override { }

  virtual void enterDifferencing_part(SysMLv2GraphicalParser::Differencing_partContext * /*ctx*/) override { }
  virtual void exitDifferencing_part(SysMLv2GraphicalParser::Differencing_partContext * /*ctx*/) override { }

  virtual void enterType_body(SysMLv2GraphicalParser::Type_bodyContext * /*ctx*/) override { }
  virtual void exitType_body(SysMLv2GraphicalParser::Type_bodyContext * /*ctx*/) override { }

  virtual void enterType_body_elements(SysMLv2GraphicalParser::Type_body_elementsContext * /*ctx*/) override { }
  virtual void exitType_body_elements(SysMLv2GraphicalParser::Type_body_elementsContext * /*ctx*/) override { }

  virtual void enterType_body_element(SysMLv2GraphicalParser::Type_body_elementContext * /*ctx*/) override { }
  virtual void exitType_body_element(SysMLv2GraphicalParser::Type_body_elementContext * /*ctx*/) override { }

  virtual void enterSpecialization(SysMLv2GraphicalParser::SpecializationContext * /*ctx*/) override { }
  virtual void exitSpecialization(SysMLv2GraphicalParser::SpecializationContext * /*ctx*/) override { }

  virtual void enterOwned_specialization(SysMLv2GraphicalParser::Owned_specializationContext * /*ctx*/) override { }
  virtual void exitOwned_specialization(SysMLv2GraphicalParser::Owned_specializationContext * /*ctx*/) override { }

  virtual void enterSpecific_type(SysMLv2GraphicalParser::Specific_typeContext * /*ctx*/) override { }
  virtual void exitSpecific_type(SysMLv2GraphicalParser::Specific_typeContext * /*ctx*/) override { }

  virtual void enterGeneral_type(SysMLv2GraphicalParser::General_typeContext * /*ctx*/) override { }
  virtual void exitGeneral_type(SysMLv2GraphicalParser::General_typeContext * /*ctx*/) override { }

  virtual void enterConjunction(SysMLv2GraphicalParser::ConjunctionContext * /*ctx*/) override { }
  virtual void exitConjunction(SysMLv2GraphicalParser::ConjunctionContext * /*ctx*/) override { }

  virtual void enterOwned_conjugation(SysMLv2GraphicalParser::Owned_conjugationContext * /*ctx*/) override { }
  virtual void exitOwned_conjugation(SysMLv2GraphicalParser::Owned_conjugationContext * /*ctx*/) override { }

  virtual void enterDisjoining(SysMLv2GraphicalParser::DisjoiningContext * /*ctx*/) override { }
  virtual void exitDisjoining(SysMLv2GraphicalParser::DisjoiningContext * /*ctx*/) override { }

  virtual void enterOwned_disjoining(SysMLv2GraphicalParser::Owned_disjoiningContext * /*ctx*/) override { }
  virtual void exitOwned_disjoining(SysMLv2GraphicalParser::Owned_disjoiningContext * /*ctx*/) override { }

  virtual void enterUnioning(SysMLv2GraphicalParser::UnioningContext * /*ctx*/) override { }
  virtual void exitUnioning(SysMLv2GraphicalParser::UnioningContext * /*ctx*/) override { }

  virtual void enterIntersecting(SysMLv2GraphicalParser::IntersectingContext * /*ctx*/) override { }
  virtual void exitIntersecting(SysMLv2GraphicalParser::IntersectingContext * /*ctx*/) override { }

  virtual void enterDifferencing(SysMLv2GraphicalParser::DifferencingContext * /*ctx*/) override { }
  virtual void exitDifferencing(SysMLv2GraphicalParser::DifferencingContext * /*ctx*/) override { }

  virtual void enterFeature_member(SysMLv2GraphicalParser::Feature_memberContext * /*ctx*/) override { }
  virtual void exitFeature_member(SysMLv2GraphicalParser::Feature_memberContext * /*ctx*/) override { }

  virtual void enterType_feature_member(SysMLv2GraphicalParser::Type_feature_memberContext * /*ctx*/) override { }
  virtual void exitType_feature_member(SysMLv2GraphicalParser::Type_feature_memberContext * /*ctx*/) override { }

  virtual void enterOwned_feature_member(SysMLv2GraphicalParser::Owned_feature_memberContext * /*ctx*/) override { }
  virtual void exitOwned_feature_member(SysMLv2GraphicalParser::Owned_feature_memberContext * /*ctx*/) override { }

  virtual void enterClassifier(SysMLv2GraphicalParser::ClassifierContext * /*ctx*/) override { }
  virtual void exitClassifier(SysMLv2GraphicalParser::ClassifierContext * /*ctx*/) override { }

  virtual void enterClassifier_declaration(SysMLv2GraphicalParser::Classifier_declarationContext * /*ctx*/) override { }
  virtual void exitClassifier_declaration(SysMLv2GraphicalParser::Classifier_declarationContext * /*ctx*/) override { }

  virtual void enterSuperclassing_part(SysMLv2GraphicalParser::Superclassing_partContext * /*ctx*/) override { }
  virtual void exitSuperclassing_part(SysMLv2GraphicalParser::Superclassing_partContext * /*ctx*/) override { }

  virtual void enterSubclassification(SysMLv2GraphicalParser::SubclassificationContext * /*ctx*/) override { }
  virtual void exitSubclassification(SysMLv2GraphicalParser::SubclassificationContext * /*ctx*/) override { }

  virtual void enterOwned_subclassification(SysMLv2GraphicalParser::Owned_subclassificationContext * /*ctx*/) override { }
  virtual void exitOwned_subclassification(SysMLv2GraphicalParser::Owned_subclassificationContext * /*ctx*/) override { }

  virtual void enterFeature(SysMLv2GraphicalParser::FeatureContext * /*ctx*/) override { }
  virtual void exitFeature(SysMLv2GraphicalParser::FeatureContext * /*ctx*/) override { }

  virtual void enterAnonymous_feature(SysMLv2GraphicalParser::Anonymous_featureContext * /*ctx*/) override { }
  virtual void exitAnonymous_feature(SysMLv2GraphicalParser::Anonymous_featureContext * /*ctx*/) override { }

  virtual void enterFeature_prefix(SysMLv2GraphicalParser::Feature_prefixContext * /*ctx*/) override { }
  virtual void exitFeature_prefix(SysMLv2GraphicalParser::Feature_prefixContext * /*ctx*/) override { }

  virtual void enterEnd_feature_prefix(SysMLv2GraphicalParser::End_feature_prefixContext * /*ctx*/) override { }
  virtual void exitEnd_feature_prefix(SysMLv2GraphicalParser::End_feature_prefixContext * /*ctx*/) override { }

  virtual void enterBasic_feature_prefix(SysMLv2GraphicalParser::Basic_feature_prefixContext * /*ctx*/) override { }
  virtual void exitBasic_feature_prefix(SysMLv2GraphicalParser::Basic_feature_prefixContext * /*ctx*/) override { }

  virtual void enterFeature_declaration(SysMLv2GraphicalParser::Feature_declarationContext * /*ctx*/) override { }
  virtual void exitFeature_declaration(SysMLv2GraphicalParser::Feature_declarationContext * /*ctx*/) override { }

  virtual void enterFeature_relationship_part(SysMLv2GraphicalParser::Feature_relationship_partContext * /*ctx*/) override { }
  virtual void exitFeature_relationship_part(SysMLv2GraphicalParser::Feature_relationship_partContext * /*ctx*/) override { }

  virtual void enterChaining_part(SysMLv2GraphicalParser::Chaining_partContext * /*ctx*/) override { }
  virtual void exitChaining_part(SysMLv2GraphicalParser::Chaining_partContext * /*ctx*/) override { }

  virtual void enterInverting_part(SysMLv2GraphicalParser::Inverting_partContext * /*ctx*/) override { }
  virtual void exitInverting_part(SysMLv2GraphicalParser::Inverting_partContext * /*ctx*/) override { }

  virtual void enterType_featuring_part(SysMLv2GraphicalParser::Type_featuring_partContext * /*ctx*/) override { }
  virtual void exitType_featuring_part(SysMLv2GraphicalParser::Type_featuring_partContext * /*ctx*/) override { }

  virtual void enterFeature_specialization_part(SysMLv2GraphicalParser::Feature_specialization_partContext * /*ctx*/) override { }
  virtual void exitFeature_specialization_part(SysMLv2GraphicalParser::Feature_specialization_partContext * /*ctx*/) override { }

  virtual void enterMultiplicity_modifier(SysMLv2GraphicalParser::Multiplicity_modifierContext * /*ctx*/) override { }
  virtual void exitMultiplicity_modifier(SysMLv2GraphicalParser::Multiplicity_modifierContext * /*ctx*/) override { }

  virtual void enterFeature_specialization(SysMLv2GraphicalParser::Feature_specializationContext * /*ctx*/) override { }
  virtual void exitFeature_specialization(SysMLv2GraphicalParser::Feature_specializationContext * /*ctx*/) override { }

  virtual void enterSubsettings(SysMLv2GraphicalParser::SubsettingsContext * /*ctx*/) override { }
  virtual void exitSubsettings(SysMLv2GraphicalParser::SubsettingsContext * /*ctx*/) override { }

  virtual void enterSubsets(SysMLv2GraphicalParser::SubsetsContext * /*ctx*/) override { }
  virtual void exitSubsets(SysMLv2GraphicalParser::SubsetsContext * /*ctx*/) override { }

  virtual void enterReferences(SysMLv2GraphicalParser::ReferencesContext * /*ctx*/) override { }
  virtual void exitReferences(SysMLv2GraphicalParser::ReferencesContext * /*ctx*/) override { }

  virtual void enterCrosses(SysMLv2GraphicalParser::CrossesContext * /*ctx*/) override { }
  virtual void exitCrosses(SysMLv2GraphicalParser::CrossesContext * /*ctx*/) override { }

  virtual void enterRedefinitions(SysMLv2GraphicalParser::RedefinitionsContext * /*ctx*/) override { }
  virtual void exitRedefinitions(SysMLv2GraphicalParser::RedefinitionsContext * /*ctx*/) override { }

  virtual void enterRedefines(SysMLv2GraphicalParser::RedefinesContext * /*ctx*/) override { }
  virtual void exitRedefines(SysMLv2GraphicalParser::RedefinesContext * /*ctx*/) override { }

  virtual void enterFeature_typing(SysMLv2GraphicalParser::Feature_typingContext * /*ctx*/) override { }
  virtual void exitFeature_typing(SysMLv2GraphicalParser::Feature_typingContext * /*ctx*/) override { }

  virtual void enterOwned_feature_typing(SysMLv2GraphicalParser::Owned_feature_typingContext * /*ctx*/) override { }
  virtual void exitOwned_feature_typing(SysMLv2GraphicalParser::Owned_feature_typingContext * /*ctx*/) override { }

  virtual void enterSubsetting(SysMLv2GraphicalParser::SubsettingContext * /*ctx*/) override { }
  virtual void exitSubsetting(SysMLv2GraphicalParser::SubsettingContext * /*ctx*/) override { }

  virtual void enterOwned_subsetting(SysMLv2GraphicalParser::Owned_subsettingContext * /*ctx*/) override { }
  virtual void exitOwned_subsetting(SysMLv2GraphicalParser::Owned_subsettingContext * /*ctx*/) override { }

  virtual void enterOwned_reference_subsetting(SysMLv2GraphicalParser::Owned_reference_subsettingContext * /*ctx*/) override { }
  virtual void exitOwned_reference_subsetting(SysMLv2GraphicalParser::Owned_reference_subsettingContext * /*ctx*/) override { }

  virtual void enterOwned_cross_subsetting(SysMLv2GraphicalParser::Owned_cross_subsettingContext * /*ctx*/) override { }
  virtual void exitOwned_cross_subsetting(SysMLv2GraphicalParser::Owned_cross_subsettingContext * /*ctx*/) override { }

  virtual void enterRedefinition(SysMLv2GraphicalParser::RedefinitionContext * /*ctx*/) override { }
  virtual void exitRedefinition(SysMLv2GraphicalParser::RedefinitionContext * /*ctx*/) override { }

  virtual void enterOwned_redefinition(SysMLv2GraphicalParser::Owned_redefinitionContext * /*ctx*/) override { }
  virtual void exitOwned_redefinition(SysMLv2GraphicalParser::Owned_redefinitionContext * /*ctx*/) override { }

  virtual void enterOwned_feature_chain(SysMLv2GraphicalParser::Owned_feature_chainContext * /*ctx*/) override { }
  virtual void exitOwned_feature_chain(SysMLv2GraphicalParser::Owned_feature_chainContext * /*ctx*/) override { }

  virtual void enterFeature_chain(SysMLv2GraphicalParser::Feature_chainContext * /*ctx*/) override { }
  virtual void exitFeature_chain(SysMLv2GraphicalParser::Feature_chainContext * /*ctx*/) override { }

  virtual void enterOwned_feature_chaining(SysMLv2GraphicalParser::Owned_feature_chainingContext * /*ctx*/) override { }
  virtual void exitOwned_feature_chaining(SysMLv2GraphicalParser::Owned_feature_chainingContext * /*ctx*/) override { }

  virtual void enterFeature_inverting(SysMLv2GraphicalParser::Feature_invertingContext * /*ctx*/) override { }
  virtual void exitFeature_inverting(SysMLv2GraphicalParser::Feature_invertingContext * /*ctx*/) override { }

  virtual void enterOwned_feature_inverting(SysMLv2GraphicalParser::Owned_feature_invertingContext * /*ctx*/) override { }
  virtual void exitOwned_feature_inverting(SysMLv2GraphicalParser::Owned_feature_invertingContext * /*ctx*/) override { }

  virtual void enterType_featuring(SysMLv2GraphicalParser::Type_featuringContext * /*ctx*/) override { }
  virtual void exitType_featuring(SysMLv2GraphicalParser::Type_featuringContext * /*ctx*/) override { }

  virtual void enterOwned_type_featuring(SysMLv2GraphicalParser::Owned_type_featuringContext * /*ctx*/) override { }
  virtual void exitOwned_type_featuring(SysMLv2GraphicalParser::Owned_type_featuringContext * /*ctx*/) override { }

  virtual void enterData_type(SysMLv2GraphicalParser::Data_typeContext * /*ctx*/) override { }
  virtual void exitData_type(SysMLv2GraphicalParser::Data_typeContext * /*ctx*/) override { }

  virtual void enterClass(SysMLv2GraphicalParser::ClassContext * /*ctx*/) override { }
  virtual void exitClass(SysMLv2GraphicalParser::ClassContext * /*ctx*/) override { }

  virtual void enterStructure(SysMLv2GraphicalParser::StructureContext * /*ctx*/) override { }
  virtual void exitStructure(SysMLv2GraphicalParser::StructureContext * /*ctx*/) override { }

  virtual void enterAssociation(SysMLv2GraphicalParser::AssociationContext * /*ctx*/) override { }
  virtual void exitAssociation(SysMLv2GraphicalParser::AssociationContext * /*ctx*/) override { }

  virtual void enterAssociation_structure(SysMLv2GraphicalParser::Association_structureContext * /*ctx*/) override { }
  virtual void exitAssociation_structure(SysMLv2GraphicalParser::Association_structureContext * /*ctx*/) override { }

  virtual void enterConnector(SysMLv2GraphicalParser::ConnectorContext * /*ctx*/) override { }
  virtual void exitConnector(SysMLv2GraphicalParser::ConnectorContext * /*ctx*/) override { }

  virtual void enterConnector_declaration(SysMLv2GraphicalParser::Connector_declarationContext * /*ctx*/) override { }
  virtual void exitConnector_declaration(SysMLv2GraphicalParser::Connector_declarationContext * /*ctx*/) override { }

  virtual void enterBinary_connector_declaration(SysMLv2GraphicalParser::Binary_connector_declarationContext * /*ctx*/) override { }
  virtual void exitBinary_connector_declaration(SysMLv2GraphicalParser::Binary_connector_declarationContext * /*ctx*/) override { }

  virtual void enterNary_connector_declaration(SysMLv2GraphicalParser::Nary_connector_declarationContext * /*ctx*/) override { }
  virtual void exitNary_connector_declaration(SysMLv2GraphicalParser::Nary_connector_declarationContext * /*ctx*/) override { }

  virtual void enterBinding_connector(SysMLv2GraphicalParser::Binding_connectorContext * /*ctx*/) override { }
  virtual void exitBinding_connector(SysMLv2GraphicalParser::Binding_connectorContext * /*ctx*/) override { }

  virtual void enterBinding_connector_declaration(SysMLv2GraphicalParser::Binding_connector_declarationContext * /*ctx*/) override { }
  virtual void exitBinding_connector_declaration(SysMLv2GraphicalParser::Binding_connector_declarationContext * /*ctx*/) override { }

  virtual void enterSuccession(SysMLv2GraphicalParser::SuccessionContext * /*ctx*/) override { }
  virtual void exitSuccession(SysMLv2GraphicalParser::SuccessionContext * /*ctx*/) override { }

  virtual void enterSuccession_declaration(SysMLv2GraphicalParser::Succession_declarationContext * /*ctx*/) override { }
  virtual void exitSuccession_declaration(SysMLv2GraphicalParser::Succession_declarationContext * /*ctx*/) override { }

  virtual void enterBehavior(SysMLv2GraphicalParser::BehaviorContext * /*ctx*/) override { }
  virtual void exitBehavior(SysMLv2GraphicalParser::BehaviorContext * /*ctx*/) override { }

  virtual void enterStep(SysMLv2GraphicalParser::StepContext * /*ctx*/) override { }
  virtual void exitStep(SysMLv2GraphicalParser::StepContext * /*ctx*/) override { }

  virtual void enterFunction(SysMLv2GraphicalParser::FunctionContext * /*ctx*/) override { }
  virtual void exitFunction(SysMLv2GraphicalParser::FunctionContext * /*ctx*/) override { }

  virtual void enterFunction_body(SysMLv2GraphicalParser::Function_bodyContext * /*ctx*/) override { }
  virtual void exitFunction_body(SysMLv2GraphicalParser::Function_bodyContext * /*ctx*/) override { }

  virtual void enterFunction_body_part(SysMLv2GraphicalParser::Function_body_partContext * /*ctx*/) override { }
  virtual void exitFunction_body_part(SysMLv2GraphicalParser::Function_body_partContext * /*ctx*/) override { }

  virtual void enterReturn_feature_member(SysMLv2GraphicalParser::Return_feature_memberContext * /*ctx*/) override { }
  virtual void exitReturn_feature_member(SysMLv2GraphicalParser::Return_feature_memberContext * /*ctx*/) override { }

  virtual void enterExpression(SysMLv2GraphicalParser::ExpressionContext * /*ctx*/) override { }
  virtual void exitExpression(SysMLv2GraphicalParser::ExpressionContext * /*ctx*/) override { }

  virtual void enterPredicate(SysMLv2GraphicalParser::PredicateContext * /*ctx*/) override { }
  virtual void exitPredicate(SysMLv2GraphicalParser::PredicateContext * /*ctx*/) override { }

  virtual void enterBoolean_expression(SysMLv2GraphicalParser::Boolean_expressionContext * /*ctx*/) override { }
  virtual void exitBoolean_expression(SysMLv2GraphicalParser::Boolean_expressionContext * /*ctx*/) override { }

  virtual void enterInvariant(SysMLv2GraphicalParser::InvariantContext * /*ctx*/) override { }
  virtual void exitInvariant(SysMLv2GraphicalParser::InvariantContext * /*ctx*/) override { }

  virtual void enterOwned_expression_reference_member(SysMLv2GraphicalParser::Owned_expression_reference_memberContext * /*ctx*/) override { }
  virtual void exitOwned_expression_reference_member(SysMLv2GraphicalParser::Owned_expression_reference_memberContext * /*ctx*/) override { }

  virtual void enterOwned_expression_reference(SysMLv2GraphicalParser::Owned_expression_referenceContext * /*ctx*/) override { }
  virtual void exitOwned_expression_reference(SysMLv2GraphicalParser::Owned_expression_referenceContext * /*ctx*/) override { }

  virtual void enterOwned_expression_member(SysMLv2GraphicalParser::Owned_expression_memberContext * /*ctx*/) override { }
  virtual void exitOwned_expression_member(SysMLv2GraphicalParser::Owned_expression_memberContext * /*ctx*/) override { }

  virtual void enterSelectExpr(SysMLv2GraphicalParser::SelectExprContext * /*ctx*/) override { }
  virtual void exitSelectExpr(SysMLv2GraphicalParser::SelectExprContext * /*ctx*/) override { }

  virtual void enterCollectExpr(SysMLv2GraphicalParser::CollectExprContext * /*ctx*/) override { }
  virtual void exitCollectExpr(SysMLv2GraphicalParser::CollectExprContext * /*ctx*/) override { }

  virtual void enterBinaryExpr(SysMLv2GraphicalParser::BinaryExprContext * /*ctx*/) override { }
  virtual void exitBinaryExpr(SysMLv2GraphicalParser::BinaryExprContext * /*ctx*/) override { }

  virtual void enterExtentExpr(SysMLv2GraphicalParser::ExtentExprContext * /*ctx*/) override { }
  virtual void exitExtentExpr(SysMLv2GraphicalParser::ExtentExprContext * /*ctx*/) override { }

  virtual void enterConditionalExpr(SysMLv2GraphicalParser::ConditionalExprContext * /*ctx*/) override { }
  virtual void exitConditionalExpr(SysMLv2GraphicalParser::ConditionalExprContext * /*ctx*/) override { }

  virtual void enterUnaryExpr(SysMLv2GraphicalParser::UnaryExprContext * /*ctx*/) override { }
  virtual void exitUnaryExpr(SysMLv2GraphicalParser::UnaryExprContext * /*ctx*/) override { }

  virtual void enterIndexExpr(SysMLv2GraphicalParser::IndexExprContext * /*ctx*/) override { }
  virtual void exitIndexExpr(SysMLv2GraphicalParser::IndexExprContext * /*ctx*/) override { }

  virtual void enterBaseExpr(SysMLv2GraphicalParser::BaseExprContext * /*ctx*/) override { }
  virtual void exitBaseExpr(SysMLv2GraphicalParser::BaseExprContext * /*ctx*/) override { }

  virtual void enterFeatureChainExpr(SysMLv2GraphicalParser::FeatureChainExprContext * /*ctx*/) override { }
  virtual void exitFeatureChainExpr(SysMLv2GraphicalParser::FeatureChainExprContext * /*ctx*/) override { }

  virtual void enterBracketExpr(SysMLv2GraphicalParser::BracketExprContext * /*ctx*/) override { }
  virtual void exitBracketExpr(SysMLv2GraphicalParser::BracketExprContext * /*ctx*/) override { }

  virtual void enterMetaclassificationExpr(SysMLv2GraphicalParser::MetaclassificationExprContext * /*ctx*/) override { }
  virtual void exitMetaclassificationExpr(SysMLv2GraphicalParser::MetaclassificationExprContext * /*ctx*/) override { }

  virtual void enterClassificationExpr(SysMLv2GraphicalParser::ClassificationExprContext * /*ctx*/) override { }
  virtual void exitClassificationExpr(SysMLv2GraphicalParser::ClassificationExprContext * /*ctx*/) override { }

  virtual void enterSequenceExpr(SysMLv2GraphicalParser::SequenceExprContext * /*ctx*/) override { }
  virtual void exitSequenceExpr(SysMLv2GraphicalParser::SequenceExprContext * /*ctx*/) override { }

  virtual void enterFunctionOperationExpr(SysMLv2GraphicalParser::FunctionOperationExprContext * /*ctx*/) override { }
  virtual void exitFunctionOperationExpr(SysMLv2GraphicalParser::FunctionOperationExprContext * /*ctx*/) override { }

  virtual void enterFunction_operation_arguments(SysMLv2GraphicalParser::Function_operation_argumentsContext * /*ctx*/) override { }
  virtual void exitFunction_operation_arguments(SysMLv2GraphicalParser::Function_operation_argumentsContext * /*ctx*/) override { }

  virtual void enterType_reference_member(SysMLv2GraphicalParser::Type_reference_memberContext * /*ctx*/) override { }
  virtual void exitType_reference_member(SysMLv2GraphicalParser::Type_reference_memberContext * /*ctx*/) override { }

  virtual void enterType_result_member(SysMLv2GraphicalParser::Type_result_memberContext * /*ctx*/) override { }
  virtual void exitType_result_member(SysMLv2GraphicalParser::Type_result_memberContext * /*ctx*/) override { }

  virtual void enterType_reference(SysMLv2GraphicalParser::Type_referenceContext * /*ctx*/) override { }
  virtual void exitType_reference(SysMLv2GraphicalParser::Type_referenceContext * /*ctx*/) override { }

  virtual void enterReference_typing(SysMLv2GraphicalParser::Reference_typingContext * /*ctx*/) override { }
  virtual void exitReference_typing(SysMLv2GraphicalParser::Reference_typingContext * /*ctx*/) override { }

  virtual void enterSequence_expression(SysMLv2GraphicalParser::Sequence_expressionContext * /*ctx*/) override { }
  virtual void exitSequence_expression(SysMLv2GraphicalParser::Sequence_expressionContext * /*ctx*/) override { }

  virtual void enterSequence_expression_list(SysMLv2GraphicalParser::Sequence_expression_listContext * /*ctx*/) override { }
  virtual void exitSequence_expression_list(SysMLv2GraphicalParser::Sequence_expression_listContext * /*ctx*/) override { }

  virtual void enterSequence_expression_list_member(SysMLv2GraphicalParser::Sequence_expression_list_memberContext * /*ctx*/) override { }
  virtual void exitSequence_expression_list_member(SysMLv2GraphicalParser::Sequence_expression_list_memberContext * /*ctx*/) override { }

  virtual void enterFunction_reference(SysMLv2GraphicalParser::Function_referenceContext * /*ctx*/) override { }
  virtual void exitFunction_reference(SysMLv2GraphicalParser::Function_referenceContext * /*ctx*/) override { }

  virtual void enterBase_expression(SysMLv2GraphicalParser::Base_expressionContext * /*ctx*/) override { }
  virtual void exitBase_expression(SysMLv2GraphicalParser::Base_expressionContext * /*ctx*/) override { }

  virtual void enterNull_expression(SysMLv2GraphicalParser::Null_expressionContext * /*ctx*/) override { }
  virtual void exitNull_expression(SysMLv2GraphicalParser::Null_expressionContext * /*ctx*/) override { }

  virtual void enterFeature_reference_expression(SysMLv2GraphicalParser::Feature_reference_expressionContext * /*ctx*/) override { }
  virtual void exitFeature_reference_expression(SysMLv2GraphicalParser::Feature_reference_expressionContext * /*ctx*/) override { }

  virtual void enterFeature_reference_member(SysMLv2GraphicalParser::Feature_reference_memberContext * /*ctx*/) override { }
  virtual void exitFeature_reference_member(SysMLv2GraphicalParser::Feature_reference_memberContext * /*ctx*/) override { }

  virtual void enterFeature_reference(SysMLv2GraphicalParser::Feature_referenceContext * /*ctx*/) override { }
  virtual void exitFeature_reference(SysMLv2GraphicalParser::Feature_referenceContext * /*ctx*/) override { }

  virtual void enterMetadata_access_expression(SysMLv2GraphicalParser::Metadata_access_expressionContext * /*ctx*/) override { }
  virtual void exitMetadata_access_expression(SysMLv2GraphicalParser::Metadata_access_expressionContext * /*ctx*/) override { }

  virtual void enterInvocation_expression(SysMLv2GraphicalParser::Invocation_expressionContext * /*ctx*/) override { }
  virtual void exitInvocation_expression(SysMLv2GraphicalParser::Invocation_expressionContext * /*ctx*/) override { }

  virtual void enterInternal_invocation_expression(SysMLv2GraphicalParser::Internal_invocation_expressionContext * /*ctx*/) override { }
  virtual void exitInternal_invocation_expression(SysMLv2GraphicalParser::Internal_invocation_expressionContext * /*ctx*/) override { }

  virtual void enterConstructor_expression(SysMLv2GraphicalParser::Constructor_expressionContext * /*ctx*/) override { }
  virtual void exitConstructor_expression(SysMLv2GraphicalParser::Constructor_expressionContext * /*ctx*/) override { }

  virtual void enterArgument_list(SysMLv2GraphicalParser::Argument_listContext * /*ctx*/) override { }
  virtual void exitArgument_list(SysMLv2GraphicalParser::Argument_listContext * /*ctx*/) override { }

  virtual void enterPositional_argument_list(SysMLv2GraphicalParser::Positional_argument_listContext * /*ctx*/) override { }
  virtual void exitPositional_argument_list(SysMLv2GraphicalParser::Positional_argument_listContext * /*ctx*/) override { }

  virtual void enterNamed_argument_list(SysMLv2GraphicalParser::Named_argument_listContext * /*ctx*/) override { }
  virtual void exitNamed_argument_list(SysMLv2GraphicalParser::Named_argument_listContext * /*ctx*/) override { }

  virtual void enterNamed_argument_member(SysMLv2GraphicalParser::Named_argument_memberContext * /*ctx*/) override { }
  virtual void exitNamed_argument_member(SysMLv2GraphicalParser::Named_argument_memberContext * /*ctx*/) override { }

  virtual void enterNamed_argument(SysMLv2GraphicalParser::Named_argumentContext * /*ctx*/) override { }
  virtual void exitNamed_argument(SysMLv2GraphicalParser::Named_argumentContext * /*ctx*/) override { }

  virtual void enterParameter_redefinition(SysMLv2GraphicalParser::Parameter_redefinitionContext * /*ctx*/) override { }
  virtual void exitParameter_redefinition(SysMLv2GraphicalParser::Parameter_redefinitionContext * /*ctx*/) override { }

  virtual void enterBody_expression(SysMLv2GraphicalParser::Body_expressionContext * /*ctx*/) override { }
  virtual void exitBody_expression(SysMLv2GraphicalParser::Body_expressionContext * /*ctx*/) override { }

  virtual void enterExpression_body_member(SysMLv2GraphicalParser::Expression_body_memberContext * /*ctx*/) override { }
  virtual void exitExpression_body_member(SysMLv2GraphicalParser::Expression_body_memberContext * /*ctx*/) override { }

  virtual void enterLiteral_expression(SysMLv2GraphicalParser::Literal_expressionContext * /*ctx*/) override { }
  virtual void exitLiteral_expression(SysMLv2GraphicalParser::Literal_expressionContext * /*ctx*/) override { }

  virtual void enterLiteral_boolean(SysMLv2GraphicalParser::Literal_booleanContext * /*ctx*/) override { }
  virtual void exitLiteral_boolean(SysMLv2GraphicalParser::Literal_booleanContext * /*ctx*/) override { }

  virtual void enterBoolean_value(SysMLv2GraphicalParser::Boolean_valueContext * /*ctx*/) override { }
  virtual void exitBoolean_value(SysMLv2GraphicalParser::Boolean_valueContext * /*ctx*/) override { }

  virtual void enterLiteral_string(SysMLv2GraphicalParser::Literal_stringContext * /*ctx*/) override { }
  virtual void exitLiteral_string(SysMLv2GraphicalParser::Literal_stringContext * /*ctx*/) override { }

  virtual void enterLiteral_integer(SysMLv2GraphicalParser::Literal_integerContext * /*ctx*/) override { }
  virtual void exitLiteral_integer(SysMLv2GraphicalParser::Literal_integerContext * /*ctx*/) override { }

  virtual void enterLiteral_real(SysMLv2GraphicalParser::Literal_realContext * /*ctx*/) override { }
  virtual void exitLiteral_real(SysMLv2GraphicalParser::Literal_realContext * /*ctx*/) override { }

  virtual void enterReal_value(SysMLv2GraphicalParser::Real_valueContext * /*ctx*/) override { }
  virtual void exitReal_value(SysMLv2GraphicalParser::Real_valueContext * /*ctx*/) override { }

  virtual void enterLiteral_infinity(SysMLv2GraphicalParser::Literal_infinityContext * /*ctx*/) override { }
  virtual void exitLiteral_infinity(SysMLv2GraphicalParser::Literal_infinityContext * /*ctx*/) override { }

  virtual void enterInteraction(SysMLv2GraphicalParser::InteractionContext * /*ctx*/) override { }
  virtual void exitInteraction(SysMLv2GraphicalParser::InteractionContext * /*ctx*/) override { }

  virtual void enterItem_flow(SysMLv2GraphicalParser::Item_flowContext * /*ctx*/) override { }
  virtual void exitItem_flow(SysMLv2GraphicalParser::Item_flowContext * /*ctx*/) override { }

  virtual void enterSuccession_item_flow(SysMLv2GraphicalParser::Succession_item_flowContext * /*ctx*/) override { }
  virtual void exitSuccession_item_flow(SysMLv2GraphicalParser::Succession_item_flowContext * /*ctx*/) override { }

  virtual void enterItem_flow_declaration(SysMLv2GraphicalParser::Item_flow_declarationContext * /*ctx*/) override { }
  virtual void exitItem_flow_declaration(SysMLv2GraphicalParser::Item_flow_declarationContext * /*ctx*/) override { }

  virtual void enterItem_feature_member(SysMLv2GraphicalParser::Item_feature_memberContext * /*ctx*/) override { }
  virtual void exitItem_feature_member(SysMLv2GraphicalParser::Item_feature_memberContext * /*ctx*/) override { }

  virtual void enterItem_feature(SysMLv2GraphicalParser::Item_featureContext * /*ctx*/) override { }
  virtual void exitItem_feature(SysMLv2GraphicalParser::Item_featureContext * /*ctx*/) override { }

  virtual void enterItem_feature_specialization_part(SysMLv2GraphicalParser::Item_feature_specialization_partContext * /*ctx*/) override { }
  virtual void exitItem_feature_specialization_part(SysMLv2GraphicalParser::Item_feature_specialization_partContext * /*ctx*/) override { }

  virtual void enterItem_flow_end_member(SysMLv2GraphicalParser::Item_flow_end_memberContext * /*ctx*/) override { }
  virtual void exitItem_flow_end_member(SysMLv2GraphicalParser::Item_flow_end_memberContext * /*ctx*/) override { }

  virtual void enterItem_flow_end(SysMLv2GraphicalParser::Item_flow_endContext * /*ctx*/) override { }
  virtual void exitItem_flow_end(SysMLv2GraphicalParser::Item_flow_endContext * /*ctx*/) override { }

  virtual void enterItem_flow_feature_member(SysMLv2GraphicalParser::Item_flow_feature_memberContext * /*ctx*/) override { }
  virtual void exitItem_flow_feature_member(SysMLv2GraphicalParser::Item_flow_feature_memberContext * /*ctx*/) override { }

  virtual void enterItem_flow_feature(SysMLv2GraphicalParser::Item_flow_featureContext * /*ctx*/) override { }
  virtual void exitItem_flow_feature(SysMLv2GraphicalParser::Item_flow_featureContext * /*ctx*/) override { }

  virtual void enterItem_flow_redefinition(SysMLv2GraphicalParser::Item_flow_redefinitionContext * /*ctx*/) override { }
  virtual void exitItem_flow_redefinition(SysMLv2GraphicalParser::Item_flow_redefinitionContext * /*ctx*/) override { }

  virtual void enterValue_part(SysMLv2GraphicalParser::Value_partContext * /*ctx*/) override { }
  virtual void exitValue_part(SysMLv2GraphicalParser::Value_partContext * /*ctx*/) override { }

  virtual void enterFeature_value(SysMLv2GraphicalParser::Feature_valueContext * /*ctx*/) override { }
  virtual void exitFeature_value(SysMLv2GraphicalParser::Feature_valueContext * /*ctx*/) override { }

  virtual void enterFeature_assignment(SysMLv2GraphicalParser::Feature_assignmentContext * /*ctx*/) override { }
  virtual void exitFeature_assignment(SysMLv2GraphicalParser::Feature_assignmentContext * /*ctx*/) override { }

  virtual void enterMultiplicity(SysMLv2GraphicalParser::MultiplicityContext * /*ctx*/) override { }
  virtual void exitMultiplicity(SysMLv2GraphicalParser::MultiplicityContext * /*ctx*/) override { }

  virtual void enterMultiplicity_subset(SysMLv2GraphicalParser::Multiplicity_subsetContext * /*ctx*/) override { }
  virtual void exitMultiplicity_subset(SysMLv2GraphicalParser::Multiplicity_subsetContext * /*ctx*/) override { }

  virtual void enterOwned_multiplicity_range(SysMLv2GraphicalParser::Owned_multiplicity_rangeContext * /*ctx*/) override { }
  virtual void exitOwned_multiplicity_range(SysMLv2GraphicalParser::Owned_multiplicity_rangeContext * /*ctx*/) override { }

  virtual void enterMultiplicity_bounds(SysMLv2GraphicalParser::Multiplicity_boundsContext * /*ctx*/) override { }
  virtual void exitMultiplicity_bounds(SysMLv2GraphicalParser::Multiplicity_boundsContext * /*ctx*/) override { }

  virtual void enterMultiplicity_expression_member(SysMLv2GraphicalParser::Multiplicity_expression_memberContext * /*ctx*/) override { }
  virtual void exitMultiplicity_expression_member(SysMLv2GraphicalParser::Multiplicity_expression_memberContext * /*ctx*/) override { }

  virtual void enterInternal_multiplicity_expression_member(SysMLv2GraphicalParser::Internal_multiplicity_expression_memberContext * /*ctx*/) override { }
  virtual void exitInternal_multiplicity_expression_member(SysMLv2GraphicalParser::Internal_multiplicity_expression_memberContext * /*ctx*/) override { }

  virtual void enterPrefix_metadata_feature(SysMLv2GraphicalParser::Prefix_metadata_featureContext * /*ctx*/) override { }
  virtual void exitPrefix_metadata_feature(SysMLv2GraphicalParser::Prefix_metadata_featureContext * /*ctx*/) override { }

  virtual void enterMetadata_feature(SysMLv2GraphicalParser::Metadata_featureContext * /*ctx*/) override { }
  virtual void exitMetadata_feature(SysMLv2GraphicalParser::Metadata_featureContext * /*ctx*/) override { }

  virtual void enterMetadata_feature_declaration(SysMLv2GraphicalParser::Metadata_feature_declarationContext * /*ctx*/) override { }
  virtual void exitMetadata_feature_declaration(SysMLv2GraphicalParser::Metadata_feature_declarationContext * /*ctx*/) override { }

  virtual void enterMetadata_body_element(SysMLv2GraphicalParser::Metadata_body_elementContext * /*ctx*/) override { }
  virtual void exitMetadata_body_element(SysMLv2GraphicalParser::Metadata_body_elementContext * /*ctx*/) override { }

  virtual void enterMetadata_body_feature_member(SysMLv2GraphicalParser::Metadata_body_feature_memberContext * /*ctx*/) override { }
  virtual void exitMetadata_body_feature_member(SysMLv2GraphicalParser::Metadata_body_feature_memberContext * /*ctx*/) override { }

  virtual void enterMetadata_body_feature(SysMLv2GraphicalParser::Metadata_body_featureContext * /*ctx*/) override { }
  virtual void exitMetadata_body_feature(SysMLv2GraphicalParser::Metadata_body_featureContext * /*ctx*/) override { }

  virtual void enterLibrary_package(SysMLv2GraphicalParser::Library_packageContext * /*ctx*/) override { }
  virtual void exitLibrary_package(SysMLv2GraphicalParser::Library_packageContext * /*ctx*/) override { }

  virtual void enterPackage_declaration(SysMLv2GraphicalParser::Package_declarationContext * /*ctx*/) override { }
  virtual void exitPackage_declaration(SysMLv2GraphicalParser::Package_declarationContext * /*ctx*/) override { }

  virtual void enterElement_filter_member(SysMLv2GraphicalParser::Element_filter_memberContext * /*ctx*/) override { }
  virtual void exitElement_filter_member(SysMLv2GraphicalParser::Element_filter_memberContext * /*ctx*/) override { }

  virtual void enterMeta_assignment(SysMLv2GraphicalParser::Meta_assignmentContext * /*ctx*/) override { }
  virtual void exitMeta_assignment(SysMLv2GraphicalParser::Meta_assignmentContext * /*ctx*/) override { }

  virtual void enterTyped_by_operator(SysMLv2GraphicalParser::Typed_by_operatorContext * /*ctx*/) override { }
  virtual void exitTyped_by_operator(SysMLv2GraphicalParser::Typed_by_operatorContext * /*ctx*/) override { }

  virtual void enterSpecializes_operator(SysMLv2GraphicalParser::Specializes_operatorContext * /*ctx*/) override { }
  virtual void exitSpecializes_operator(SysMLv2GraphicalParser::Specializes_operatorContext * /*ctx*/) override { }

  virtual void enterSubsets_operator(SysMLv2GraphicalParser::Subsets_operatorContext * /*ctx*/) override { }
  virtual void exitSubsets_operator(SysMLv2GraphicalParser::Subsets_operatorContext * /*ctx*/) override { }

  virtual void enterReferences_operator(SysMLv2GraphicalParser::References_operatorContext * /*ctx*/) override { }
  virtual void exitReferences_operator(SysMLv2GraphicalParser::References_operatorContext * /*ctx*/) override { }

  virtual void enterRedefines_operator(SysMLv2GraphicalParser::Redefines_operatorContext * /*ctx*/) override { }
  virtual void exitRedefines_operator(SysMLv2GraphicalParser::Redefines_operatorContext * /*ctx*/) override { }

  virtual void enterConjugates_operator(SysMLv2GraphicalParser::Conjugates_operatorContext * /*ctx*/) override { }
  virtual void exitConjugates_operator(SysMLv2GraphicalParser::Conjugates_operatorContext * /*ctx*/) override { }

  virtual void enterCrosses_operator(SysMLv2GraphicalParser::Crosses_operatorContext * /*ctx*/) override { }
  virtual void exitCrosses_operator(SysMLv2GraphicalParser::Crosses_operatorContext * /*ctx*/) override { }


  virtual void enterEveryRule(antlr4::ParserRuleContext * /*ctx*/) override { }
  virtual void exitEveryRule(antlr4::ParserRuleContext * /*ctx*/) override { }
  virtual void visitTerminal(antlr4::tree::TerminalNode * /*node*/) override { }
  virtual void visitErrorNode(antlr4::tree::ErrorNode * /*node*/) override { }

};

