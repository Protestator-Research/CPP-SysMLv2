
    #include <sysmlv2/sysmlv2file_global.h>


    #include <sysmlv2/sysmlv2file_global.h>


    #include <sysmlv2/sysmlv2file_global.h>


// Generated from filehandling/resources/grammars/SysMLv2Graphical.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"




class SYSMLV2FILE_EXPORT SysMLv2GraphicalParser : public antlr4::Parser {
public:
  enum {
    GKEYWORD_DIAGRAM = 1, GKEYWORD_LAYOUT = 2, GKEYWORD_DEFINITION = 3, 
    GKEYWORD_SUBCLASSIFICATION = 4, GKEYWORD_SUBSETTING = 5, GKEYWORD_ENUMERATION = 6, 
    GKEYWORD_DEFINES = 7, GKEYWORD_SPECIALIZED = 8, GKEYWORD_SUBSETTED = 9, 
    GKEYWORD_PERFORMS = 10, GKEYWORD_PERFORMED = 11, GKEYWORD_ALLOCATED = 12, 
    GKEYWORD_SATISFIED = 13, GKEYWORD_GENERAL_VIEW = 14, GKEYWORD_GENERAL_COMPARTMENT = 15, 
    GKEYWORD_BINARY_DEPENDENCY = 16, GKEYWORD_N_ARY_ASSOCIATION_DOT = 17, 
    GKEYWORD_N_ARY_DEPENDENCY_CLIENT_LINK = 18, GKEYWORD_N_ARY_DEPENDENCY_SUPPLIER_LINK = 19, 
    GKEYWORD_COMMENT_WITHOUT_KEYWORD = 20, GKEYWORD_COMMENT_WITH_KEYWORD = 21, 
    GKEYWORD_DOCUMENTATION_NODE = 22, GKEYWORD_DOCUMENTATION_COMPARTMENT = 23, 
    GKEYWORD_TEXTUAL_REPRESENTATION_NODE = 24, GKEYWORD_ANNOTATION_LINK = 25, 
    GKEYWORD_PACKAGE_WITH_NAME_INSIDE = 26, GKEYWORD_PACKAGE_WITH_NAME_IN_TAB = 27, 
    GKEYWORD_IMPORTED_PACKAGE_WITH_NAME_INSIDE = 28, GKEYWORD_IMPORTED_PACKAGE_WITH_NAME_IN_TAB = 29, 
    GKEYWORD_PACKAGES_COMPARTMENT = 30, GKEYWORD_MEMBERS_COMPARTMENT = 31, 
    GKEYWORD_RELATIONSHIPS_COMPARTMENT = 32, GKEYWORD_TOP_LEVEL_IMPORT = 33, 
    GKEYWORD_RECURSIVE_IMPORT = 34, GKEYWORD_OWNED_MEMBERSHIP = 35, GKEYWORD_UNOWNED_MEMBERSHIP = 36, 
    GKEYWORD_FEATURES_COMPARTMENT = 37, GKEYWORD_VARIANTS_COMPARTMENT = 38, 
    GKEYWORD_VARIANT_ELEMENTUSAGES_COMPARTMENT = 39, GKEYWORD_REFERENCE_SUBSETTING = 40, 
    GKEYWORD_COMPOSITE_FEATURE_MEMBERSHIP = 41, GKEYWORD_NONCOMPOSITE_FEATURE_MEMBERSHIP = 42, 
    GKEYWORD_EXTENDED_DEF = 43, GKEYWORD_EXTENDED_USAGE = 44, GKEYWORD_ATTRIBUTE_DEF = 45, 
    GKEYWORD_ATTRIBUTES_COMPARTMENT = 46, GKEYWORD_ENUMERATION_DEF = 47, 
    GKEYWORD_ENUMS_COMPARTMENT = 48, GKEYWORD_ITEM_DEF = 49, GKEYWORD_ITEM_REF = 50, 
    GKEYWORD_ITEMS_COMPARTMENT = 51, GKEYWORD_PART_DEF = 52, GKEYWORD_PART_REF = 53, 
    GKEYWORD_PARTS_COMPARTMENT = 54, GKEYWORD_DIRECTED_FEATURES_COMPARTMENT = 55, 
    GMALFORMED_KEYWORD = 56, GUILLEMET_OPEN = 57, GUILLEMET_CLOSE = 58, 
    GELLIPSIS = 59, KEYWORD_ACCEPT = 60, KEYWORD_ACTION = 61, KEYWORD_ACTOR = 62, 
    KEYWORD_AFTER = 63, KEYWORD_ALIAS = 64, KEYWORD_ALLOCATE = 65, KEYWORD_ALLOCATION = 66, 
    KEYWORD_ANALYSIS = 67, KEYWORD_ASSIGN = 68, KEYWORD_ASSERT = 69, KEYWORD_ASSUME = 70, 
    KEYWORD_AT = 71, KEYWORD_ATTRIBUTE = 72, KEYWORD_BIND = 73, KEYWORD_CALC = 74, 
    KEYWORD_CASE = 75, KEYWORD_CONCERN = 76, KEYWORD_CONNECT = 77, KEYWORD_CONNECTION = 78, 
    KEYWORD_CONSTRAINT = 79, KEYWORD_DECIDE = 80, KEYWORD_DEF = 81, KEYWORD_DEFINED = 82, 
    KEYWORD_DERIVED = 83, KEYWORD_DO = 84, KEYWORD_ENTRY = 85, KEYWORD_ENUM = 86, 
    KEYWORD_EVENT = 87, KEYWORD_EXHIBIT = 88, KEYWORD_EXIT = 89, KEYWORD_EXPOSE = 90, 
    KEYWORD_FORK = 91, KEYWORD_FRAME = 92, KEYWORD_INCLUDE = 93, KEYWORD_INDIVIDUAL = 94, 
    KEYWORD_INTERFACE = 95, KEYWORD_ITEM = 96, KEYWORD_JOIN = 97, KEYWORD_LOOP = 98, 
    KEYWORD_MERGE = 99, KEYWORD_MESSAGE = 100, KEYWORD_NONUNIQUE = 101, 
    KEYWORD_OBJECTIVE = 102, KEYWORD_OCCURRENCE = 103, KEYWORD_PARALLEL = 104, 
    KEYWORD_PART = 105, KEYWORD_PERFORM = 106, KEYWORD_PORT = 107, KEYWORD_REF = 108, 
    KEYWORD_REFERENCES = 109, KEYWORD_RENDER = 110, KEYWORD_RENDERING = 111, 
    KEYWORD_REQUIRE = 112, KEYWORD_REQUIREMENT = 113, KEYWORD_SATISFY = 114, 
    KEYWORD_SEND = 115, KEYWORD_SNAPSHOT = 116, KEYWORD_STAKEHOLDER = 117, 
    KEYWORD_STATE = 118, KEYWORD_SUBJECT = 119, KEYWORD_TERMINATE = 120, 
    KEYWORD_TIMESLICE = 121, KEYWORD_TRANSITION = 122, KEYWORD_UNTIL = 123, 
    KEYWORD_USE = 124, KEYWORD_VARIANT = 125, KEYWORD_VARIATION = 126, KEYWORD_VERIFICATION = 127, 
    KEYWORD_VERIFY = 128, KEYWORD_VIA = 129, KEYWORD_VIEW = 130, KEYWORD_VIEWPOINT = 131, 
    KEYWORD_WHEN = 132, KEYWORD_WHILE = 133, KEYWORD_ABOUT = 134, KEYWORD_ABSTRACT = 135, 
    KEYWORD_ALL = 136, KEYWORD_AND = 137, KEYWORD_AS = 138, KEYWORD_ASSOC = 139, 
    KEYWORD_BEHAVIOR = 140, KEYWORD_BINDING = 141, KEYWORD_BOOL = 142, KEYWORD_BY = 143, 
    KEYWORD_CHAINS = 144, KEYWORD_CLASS = 145, KEYWORD_CLASSIFIER = 146, 
    KEYWORD_COMMENT = 147, KEYWORD_COMPOSITE = 148, KEYWORD_CONJUGATE = 149, 
    KEYWORD_CONJUGATES = 150, KEYWORD_CONJUGATION = 151, KEYWORD_CONNECTOR = 152, 
    KEYWORD_DATATYPE = 153, KEYWORD_DEFAULT = 154, KEYWORD_DEPENDENCY = 155, 
    KEYWORD_DIFFERENCES = 156, KEYWORD_DISJOINING = 157, KEYWORD_DISJOINT = 158, 
    KEYWORD_DOC = 159, KEYWORD_ELSE = 160, KEYWORD_END = 161, KEYWORD_EXPR = 162, 
    KEYWORD_FALSE = 163, KEYWORD_FEATURE = 164, KEYWORD_FEATURED = 165, 
    KEYWORD_FEATURING = 166, KEYWORD_FILTER = 167, KEYWORD_FIRST = 168, 
    KEYWORD_FLOW = 169, KEYWORD_FOR = 170, KEYWORD_FROM = 171, KEYWORD_FUNCTION = 172, 
    KEYWORD_HASTYPE = 173, KEYWORD_IF = 174, KEYWORD_INTERSECTS = 175, KEYWORD_IMPLIES = 176, 
    KEYWORD_IMPORT = 177, KEYWORD_IN = 178, KEYWORD_INOUT = 179, KEYWORD_INTERACTION = 180, 
    KEYWORD_INV = 181, KEYWORD_INVERSE = 182, KEYWORD_INVERTING = 183, KEYWORD_ISTYPE = 184, 
    KEYWORD_LANGUAGE = 185, KEYWORD_MEMBER = 186, KEYWORD_METACLASS = 187, 
    KEYWORD_METADATA = 188, KEYWORD_MULTIPLICITY = 189, KEYWORD_NAMESPACE = 190, 
    KEYWORD_NOT = 191, KEYWORD_NULL = 192, KEYWORD_OF = 193, KEYWORD_OR = 194, 
    KEYWORD_ORDERED = 195, KEYWORD_OUT = 196, KEYWORD_PACKAGE = 197, KEYWORD_PORTION = 198, 
    KEYWORD_PREDICATE = 199, KEYWORD_PRIVATE = 200, KEYWORD_PROTECTED = 201, 
    KEYWORD_PUBLIC = 202, KEYWORD_READONLY = 203, KEYWORD_REDEFINES = 204, 
    KEYWORD_REDEFINITION = 205, KEYWORD_REP = 206, KEYWORD_RETURN = 207, 
    KEYWORD_SPECIALIZATION = 208, KEYWORD_SPECIALIZES = 209, KEYWORD_STEP = 210, 
    KEYWORD_STRUCT = 211, KEYWORD_SUBCLASSIFIER = 212, KEYWORD_SUBSET = 213, 
    KEYWORD_SUBSETS = 214, KEYWORD_SUBTYPE = 215, KEYWORD_SUCCESSION = 216, 
    KEYWORD_THEN = 217, KEYWORD_TO = 218, KEYWORD_TRUE = 219, KEYWORD_TYPE = 220, 
    KEYWORD_TYPED = 221, KEYWORD_TYPING = 222, KEYWORD_UNIONS = 223, KEYWORD_XOR = 224, 
    KEYWORD_VAR = 225, KEYWORD_LOCALE = 226, KEYWORD_STANDARD = 227, KEYWORD_LIBRARY = 228, 
    KEYWORD_CONST = 229, KEYWORD_CONSTANT = 230, KEYWORD_CROSSES = 231, 
    KEYWORD_META = 232, KEYWORD_NEW = 233, SINGLE_LINE_NOTE = 234, MULTI_LINE_NOTE = 235, 
    REGULAR_COMMENT = 236, SYMBOL_COMMENT_BLOCK_START = 237, SYMBOL_NOTE_BLOCK_START = 238, 
    SYMBOL_COMMENT_BLOCK_END = 239, SYMBOL_STATEMENT_DELIMITER = 240, SYMBOL_STAR = 241, 
    SYMBOL_NAMESPACE_SUBSET = 242, SYMBOL_TYPED_BY = 243, SYMBOL_SPECIALIZES = 244, 
    SYMBOL_REFERENCES = 245, SYMBOL_REDEFINES = 246, SYMBOL_CONJUGATES = 247, 
    SYMBOL_CROSSES = 248, SYMBOL_ROUND_BRACKET_OPEN = 249, SYMBOL_ROUND_BRACKET_CLOSE = 250, 
    SYMBOL_CURLY_BRACKET_OPEN = 251, SYMBOL_CURLY_BRACKET_CLOSE = 252, SYMBOL_SQUARE_BRACKET_OPEN = 253, 
    SYMBOL_SQUARE_BRACKET_CLOSE = 254, SYMBOL_COMMA = 255, SYMBOL_AT = 256, 
    SYMBOL_HASHTAG = 257, SYMBOL_MOD = 258, SYMBOL_AND = 259, SYMBOL_UPPER = 260, 
    SYMBOL_VERTICAL_LINE = 261, SYMBOL_DOUBLE_STAR = 262, SYMBOL_PLUS = 263, 
    SYMBOL_MINUS = 264, SYMBOL_SLASH = 265, SYMBOL_ARROW = 266, SYMBOL_DOT = 267, 
    SYMBOL_DDOT = 268, SYMBOL_SMALLER = 269, SYMBOL_SMALLER_EQUAL = 270, 
    SYMBOL_ASSIGN = 271, SYMBOL_DEF_ASSIGN = 272, SYMBOL_EQUALS = 273, SYMBOL_IFF_EQUALS = 274, 
    SYMBOL_NOT_EQUALS = 275, SYMBOL_IFF_NOT_EQUALS = 276, SYMBOL_GREATER = 277, 
    SYMBOL_GREATER_EQUALS = 278, SYMBOL_QUESTION = 279, SYMBOL_DQUESTION = 280, 
    SYMBOL_DOT_QUESTION = 281, SYMBOL_ATAT = 282, NAME = 283, BASIC_NAME = 284, 
    UNRESTRICTED_NAME = 285, DECIMAL_VALUE = 286, EXPONENTIAL_VALUE = 287, 
    STRING_VALUE = 288, WS = 289
  };

  enum {
    RuleDiagram_file = 0, RuleDiagram = 1, RuleElement_id = 2, RuleLayout_info = 3, 
    RuleLayout_value = 4, RuleEdge_ends = 5, RuleEdge_end = 6, RuleElement_graphical = 7, 
    RuleCompartment = 8, RuleGeneral_compartment = 9, RuleGeneral_view = 10, 
    RuleEllipsis_at_lower_left_corner = 11, RuleGeneral_element = 12, RuleElement_node = 13, 
    RuleRel_name = 14, RuleDependencies_and_annotations_element = 15, RuleDependencies_element = 16, 
    RuleBinary_dependency = 17, RuleN_ary_dependency = 18, RuleN_ary_dependency_client_or_supplier_link = 19, 
    RuleN_ary_association_dot = 20, RuleN_ary_dependency_client_link = 21, 
    RuleN_ary_dependency_supplier_link = 22, RuleAnnotation_node = 23, RuleText_block = 24, 
    RuleComment_node = 25, RuleComment_without_keyword = 26, RuleComment_with_keyword = 27, 
    RuleDocumentation_node = 28, RuleDocumentation_compartment = 29, RuleTextual_representation_node = 30, 
    RuleLanguage_string = 31, RuleAnnotation_link = 32, RuleAnnotated_element = 33, 
    RuleGeneral_node = 34, RuleNamespace_node = 35, RulePackage_node = 36, 
    RulePackage_with_name_inside = 37, RulePackage_with_name_in_tab = 38, 
    RuleImported_package_with_name_inside = 39, RuleImported_package_with_name_in_tab = 40, 
    RulePackage_compartment = 41, RulePackages_compartment = 42, RulePackages_compartment_contents = 43, 
    RulePackages_compartment_element = 44, RuleMembers_compartment = 45, 
    RuleMembers_compartment_contents = 46, RuleMembers_compartment_element = 47, 
    RuleRelationships_compartment = 48, RuleRelationships_compartment_contents = 49, 
    RuleRelationships_compartment_element = 50, RuleRelationship_name = 51, 
    RuleGeneral_relationship = 52, RuleImport_graphical = 53, RuleTop_level_import = 54, 
    RuleRecursive_import = 55, RuleOwned_membership = 56, RuleUnowned_membership = 57, 
    RuleType_node = 58, RuleDefinition_name_with_alias = 59, RuleUsage_name_with_alias = 60, 
    RuleCompartment_stack = 61, RuleFeatures_compartment = 62, RuleFeatures_compartment_contents = 63, 
    RuleFeatures_compartment_element = 64, RuleVariants_compartment = 65, 
    RuleVariants_compartment_contents = 66, RuleVariant_elementusages_compartment = 67, 
    RuleType_relationship = 68, RuleSubclassification_graphical = 69, RuleDefinition_graphical = 70, 
    RuleSubsetting_graphical = 71, RuleReference_subsetting = 72, RuleRedefinition_graphical = 73, 
    RuleComposite_feature_membership = 74, RuleNoncomposite_feature_membership = 75, 
    RuleEl_prefix = 76, RuleUsage_cp = 77, RuleExtended_def = 78, RuleExtended_def_name_compartment = 79, 
    RuleDefinition_node = 80, RuleExtended_usage_graphical = 81, RuleExtended_usage_name_compartment = 82, 
    RuleUsage_node = 83, RuleAttribute_def = 84, RuleAttribute_def_name_compartment = 85, 
    RuleAttribute = 86, RuleAttribute_name_compartment = 87, RuleAttributes_compartment = 88, 
    RuleAttributes_compartment_contents = 89, RuleAttributes_compartment_element = 90, 
    RuleEnumeration_def = 91, RuleEnumeration_def_name_compartment = 92, 
    RuleEnumeration = 93, RuleEnumeration_name_compartment = 94, RuleEnums_compartment = 95, 
    RuleEnums_compartment_contents = 96, RuleEnums_compartment_element = 97, 
    RuleItem_def = 98, RuleItem_def_name_compartment = 99, RuleItem = 100, 
    RuleItem_name_compartment = 101, RuleItem_ref = 102, RuleItems_compartment = 103, 
    RuleItems_compartment_contents = 104, RuleItems_compartment_element = 105, 
    RulePart_def = 106, RulePart_def_name_compartment = 107, RulePart = 108, 
    RulePart_name_compartment = 109, RulePart_ref = 110, RuleParts_compartment = 111, 
    RuleParts_compartment_contents = 112, RuleParts_compartment_element = 113, 
    RuleDirected_features_compartment = 114, RuleDirected_features_compartment_contents = 115, 
    RuleDirected_features_compartment_element = 116, RuleSysml_name = 117, 
    RuleName_or_graphical_keyword = 118, RuleConnector_end = 119, RuleInterface_end = 120, 
    RuleFeature_identification = 121, RuleMetaclass = 122, RuleStart = 123, 
    RuleIdentification = 124, RuleQualified_name = 125, RuleStart_element = 126, 
    RuleStartRule = 127, RuleRelationship_body = 128, RuleDependency = 129, 
    RuleDependency_declaration = 130, RuleAnnotation = 131, RuleOwned_annotation = 132, 
    RuleAnnotating_member = 133, RuleAnnotating_element = 134, RuleComment = 135, 
    RuleDocumentation = 136, RuleTextual_representation = 137, RuleRoot_namespace = 138, 
    RulePackage = 139, RulePackage_body = 140, RulePackage_body_element = 141, 
    RulePackage_member = 142, RuleAlias_member = 143, RuleDefinition_element = 144, 
    RuleUsage_element = 145, RuleBasic_definition_prefix = 146, RuleDefinition_extension_keyword = 147, 
    RuleDefinition_prefix = 148, RuleDefinition = 149, RuleDefinition_declaration = 150, 
    RuleDefinition_body = 151, RuleDefinition_body_item = 152, RuleDefinition_member = 153, 
    RuleVariant_usage_member = 154, RuleNon_occurrence_usage_member = 155, 
    RuleOccurrence_usage_member = 156, RuleKerml_feature_member = 157, RuleKerml_explicit_feature = 158, 
    RuleStructure_usage_member = 159, RuleBehavior_usage_member = 160, RuleFeature_direction = 161, 
    RuleRef_prefix = 162, RuleBasic_usage_prefix = 163, RuleEnd_usage_prefix = 164, 
    RuleOwned_cross_feature_member = 165, RuleOwned_cross_feature = 166, 
    RuleUsage_extention_keyword = 167, RuleUnextended_usage_prefix = 168, 
    RuleUsage_prefix = 169, RuleUsage = 170, RuleUsage_declaration = 171, 
    RuleUsage_completion = 172, RuleUsage_body = 173, RuleDefault_reference_usage = 174, 
    RuleReference_usage = 175, RuleVariant_reference = 176, RuleRedefinition_usage_element = 177, 
    RuleRedefinition_usage = 178, RuleNon_occurrence_usage_element = 179, 
    RuleOccurrence_usage_element = 180, RuleStructure_usage_element = 181, 
    RuleBehavior_usage_element = 182, RuleVariant_usage_element = 183, RuleSubsclassification_part = 184, 
    RuleMultiplicity_part = 185, RuleOwned_multiplicity = 186, RuleMultiplicity_range = 187, 
    RuleAttribute_definition = 188, RuleAttribute_usage = 189, RuleEnumeration_definition = 190, 
    RuleEnumeration_body = 191, RuleEnumeration_usage_member = 192, RuleEnumerated_value = 193, 
    RuleEnumeration_usage = 194, RuleOccurrence_definition_prefix = 195, 
    RuleOccurrence_definition = 196, RuleIndividual_definition = 197, RuleOccurrence_usage_prefix = 198, 
    RuleOccurrence_usage = 199, RuleIndividual_usage = 200, RulePortion_usage = 201, 
    RulePortion_kind = 202, RuleEvent_occurrence_usage = 203, RuleSource_succession_member = 204, 
    RuleSource_succession = 205, RuleSource_end_member = 206, RuleSource_end = 207, 
    RuleItem_definition = 208, RuleItem_usage = 209, RulePart_definition = 210, 
    RulePart_usage = 211, RulePort_definition = 212, RulePort_usage = 213, 
    RuleConjungated_port_typing = 214, RuleFeature_typing_target = 215, 
    RuleTypings = 216, RuleTyped_by = 217, RuleConnection_definition = 218, 
    RuleConnection_usage = 219, RuleConnector_part = 220, RuleBinary_connector_part = 221, 
    RuleNary_connector_part = 222, RuleConnector_end_member = 223, RuleConnecotr_end = 224, 
    RuleOwned_cross_multiplicity_member = 225, RuleOwned_cross_multiplicity = 226, 
    RuleBinding_connector_as_usage = 227, RuleBinding_end_usage_member = 228, 
    RuleSuccession_as_usage = 229, RuleInterface_definition = 230, RuleInterface_body = 231, 
    RuleInterface_body_item = 232, RuleInterface_non_occurrence_usage_member = 233, 
    RuleInterface_non_occurrence_usage_element = 234, RuleInterface_occurrence_usage_member = 235, 
    RuleInterface_occurrence_usage_element = 236, RuleDefault_interface_end = 237, 
    RuleInterface_usage = 238, RuleInterface_usage_declaration = 239, RuleInterface_part = 240, 
    RuleBinary_interface_part = 241, RuleNary_interface_part = 242, RuleInterface_end_member = 243, 
    RuleAllocation_definition = 244, RuleAllocation_usage = 245, RuleAllocation_usage_declaration = 246, 
    RuleFlow_definition = 247, RuleMessage = 248, RuleMessage_declaration = 249, 
    RuleMessage_event_member = 250, RuleMessage_event = 251, RuleFlow_usage = 252, 
    RuleSuccession_flow_usage = 253, RuleFlow_declaration = 254, RuleFlow_payload_feature_member = 255, 
    RuleFlow_payload_feature = 256, RulePayload_feature = 257, RulePayload_feature_specialization_part = 258, 
    RuleFlow_end_member = 259, RuleFlow_end = 260, RuleFlow_end_subsetting = 261, 
    RuleFeature_chain_prefix = 262, RuleFlow_feature_member = 263, RuleFlow_feature = 264, 
    RuleFlow_feature_redefinition = 265, RuleAction_definition = 266, RuleAction_body = 267, 
    RuleAction_body_item = 268, RuleNon_behavior_body_item = 269, RuleAction_behavior_member = 270, 
    RuleInitial_node_member = 271, RuleAction_node_member = 272, RuleAction_target_succession_member = 273, 
    RuleGuarded_succession_member = 274, RuleAction_usage = 275, RuleAction_usage_declaration = 276, 
    RulePerform_action_usage = 277, RulePerform_action_usage_declaration = 278, 
    RuleAction_node = 279, RuleAction_node_usage_declaration = 280, RuleAction_node_prefix = 281, 
    RuleControl_node = 282, RuleControl_node_prefix = 283, RuleMerge_node = 284, 
    RuleDecision_node = 285, RuleJoin_node = 286, RuleFork_node = 287, RuleAccept_node = 288, 
    RuleAccept_node_declaration = 289, RuleAccept_parameter_part = 290, 
    RulePayload_parameter_member = 291, RulePayload_parameter = 292, RuleTrigger_value_part = 293, 
    RuleTrigger_expression = 294, RuleSend_node = 295, RuleSend_node_declaration = 296, 
    RuleSender_receiver_part = 297, RuleNode_parameter_member = 298, RuleNode_parameter = 299, 
    RuleFeature_binding = 300, RuleAssignment_node = 301, RuleAssignment_node_declaration = 302, 
    RuleAssignment_target_member = 303, RuleAssignment_target_parameter = 304, 
    RuleAssignment_target_binding = 305, RuleFeature_chain_member = 306, 
    RuleOwned_feature_chain_member = 307, RuleExpression_body = 308, RuleTerminate_node = 309, 
    RuleIf_node = 310, RuleExpression_parameter_member = 311, RuleAction_body_parameter_member = 312, 
    RuleAction_body_parameter = 313, RuleIf_node_parameter_member = 314, 
    RuleWhile_loop_node = 315, RuleFor_loop_node = 316, RuleFor_variable_declaration_member = 317, 
    RuleFor_variable_declaration = 318, RuleAction_target_succession = 319, 
    RuleTarget_succession = 320, RuleGuarded_target_succession = 321, RuleDefault_target_succession = 322, 
    RuleGuarded_succession = 323, RuleState_definition = 324, RuleState_def_body = 325, 
    RuleState_body_item = 326, RuleEntry_action_member = 327, RuleDo_action_member = 328, 
    RuleExit_action_member = 329, RuleEntry_transition_member = 330, RuleState_action_usage = 331, 
    RuleEmpty_action_usage = 332, RuleState_perform_action_uage = 333, RuleState_accept_action_usage = 334, 
    RuleState_send_action_usage = 335, RuleState_assignment_action_usage = 336, 
    RuleTransition_usage_member = 337, RuleTarget_transition_usage_member = 338, 
    RuleState_usage = 339, RuleState_usage_body = 340, RuleExhibit_state_usage = 341, 
    RuleTransition_usage = 342, RuleTarget_transition_usage = 343, RuleTrigger_action_member = 344, 
    RuleTrigger_action = 345, RuleGuard_expression_member = 346, RuleEffect_behavior_member = 347, 
    RuleEffect_behavior_usage = 348, RuleTransition_perform_action_usage = 349, 
    RuleTransition_accept_action_usage = 350, RuleTransition_send_action_usage = 351, 
    RuleTransition_assignment_action_usage = 352, RuleTransition_succession_member = 353, 
    RuleTransition_succession = 354, RuleCalculation_definition = 355, RuleCalculation_usage = 356, 
    RuleCalculation_body = 357, RuleCalculation_body_part = 358, RuleCalculation_body_item = 359, 
    RuleReturn_parameter_member = 360, RuleResult_expression_member = 361, 
    RuleConstraint_definition = 362, RuleConstraint_usage = 363, RuleAssert_constriant_usage = 364, 
    RuleConstraint_usage_declaration = 365, RuleRequirement_definition = 366, 
    RuleRequirement_body = 367, RuleRequirement_body_item = 368, RuleSubject_member = 369, 
    RuleSubject_usage = 370, RuleRequirement_constraint_member = 371, RuleRequriement_kind = 372, 
    RuleRequirement_constraint_usage = 373, RuleFramed_concern_member = 374, 
    RuleFramed_concern_usage = 375, RuleActor_member = 376, RuleActor_usage = 377, 
    RuleStakeholder_member = 378, RuleStakeholder_usage = 379, RuleRequirement_usage = 380, 
    RuleSatisfy_requirement_usage = 381, RuleSatisfaction_subject_member = 382, 
    RuleSatisfaction_parameter = 383, RuleSatisfaction_feature_value = 384, 
    RuleSatisfaction_reference_expression = 385, RuleConcern_definition = 386, 
    RuleConcern_usage = 387, RuleCase_definition = 388, RuleCase_usage = 389, 
    RuleCase_body = 390, RuleCase_body_item = 391, RuleObjective_member = 392, 
    RuleObjective_requirement_usage = 393, RuleAnalysis_case_definition = 394, 
    RuleAnalysis_case_usage = 395, RuleVerification_case_definition = 396, 
    RuleVerification_case_usage = 397, RuleRequirement_verification_member = 398, 
    RuleRequirement_verification_usage = 399, RuleUse_case_definition = 400, 
    RuleUse_case_usage = 401, RuleInclude_use_case_usage = 402, RuleView_definition = 403, 
    RuleView_definition_body = 404, RuleView_definition_body_item = 405, 
    RuleView_rendering_member = 406, RuleView_rendering_usage = 407, RuleView_usage = 408, 
    RuleView_body = 409, RuleView_body_item = 410, RuleExpose = 411, RuleMembership_expose = 412, 
    RuleNamespace_expose = 413, RuleViewpoint_definition = 414, RuleViewpoint_usage = 415, 
    RuleRendering_definition = 416, RuleRendering_usage = 417, RuleMetadata_definition = 418, 
    RulePrefix_metadata_annotation = 419, RulePrefix_metadata_member = 420, 
    RulePrefix_metadata_usage = 421, RuleMetadata_usage = 422, RuleMetadata_usage_declaration = 423, 
    RuleMetadata_body = 424, RuleMetadata_body_usage_member = 425, RuleMetadata_body_usage = 426, 
    RuleExtended_definition = 427, RuleExtended_usage = 428, RuleDefined_by = 429, 
    RuleElements = 430, RuleRelationship_owned_elements = 431, RuleRelationship_owned_element = 432, 
    RuleOwned_related_element = 433, RuleNamespace = 434, RuleNamespace_declaration = 435, 
    RuleNamespace_body = 436, RuleNamespace_body_elements = 437, RuleNamespace_body_element = 438, 
    RuleMember_prefix = 439, RuleVisibility_indicator = 440, RuleNamespace_member = 441, 
    RuleNon_feature_member = 442, RuleNamespace_feature_member = 443, RuleNamespace_import = 444, 
    RuleImport_declaration = 445, RuleMembership_import = 446, RuleFilter_package = 447, 
    RuleFilter_package_member = 448, RuleElement = 449, RuleNon_feature_element = 450, 
    RuleFeature_element = 451, RuleAdditional_options = 452, RuleType = 453, 
    RuleType_prefix = 454, RuleType_declaration = 455, RuleSpecialization_part = 456, 
    RuleConjugation_part = 457, RuleType_relationship_part = 458, RuleDisjoining_part = 459, 
    RuleUnioning_part = 460, RuleIntersecting_part = 461, RuleDifferencing_part = 462, 
    RuleType_body = 463, RuleType_body_elements = 464, RuleType_body_element = 465, 
    RuleSpecialization = 466, RuleOwned_specialization = 467, RuleSpecific_type = 468, 
    RuleGeneral_type = 469, RuleConjunction = 470, RuleOwned_conjugation = 471, 
    RuleDisjoining = 472, RuleOwned_disjoining = 473, RuleUnioning = 474, 
    RuleIntersecting = 475, RuleDifferencing = 476, RuleFeature_member = 477, 
    RuleType_feature_member = 478, RuleOwned_feature_member = 479, RuleClassifier = 480, 
    RuleClassifier_declaration = 481, RuleSuperclassing_part = 482, RuleSubclassification = 483, 
    RuleOwned_subclassification = 484, RuleFeature = 485, RuleAnonymous_feature = 486, 
    RuleFeature_prefix = 487, RuleEnd_feature_prefix = 488, RuleBasic_feature_prefix = 489, 
    RuleFeature_declaration = 490, RuleFeature_relationship_part = 491, 
    RuleChaining_part = 492, RuleInverting_part = 493, RuleType_featuring_part = 494, 
    RuleFeature_specialization_part = 495, RuleMultiplicity_modifier = 496, 
    RuleFeature_specialization = 497, RuleSubsettings = 498, RuleSubsets = 499, 
    RuleReferences = 500, RuleCrosses = 501, RuleRedefinitions = 502, RuleRedefines = 503, 
    RuleFeature_typing = 504, RuleOwned_feature_typing = 505, RuleSubsetting = 506, 
    RuleOwned_subsetting = 507, RuleOwned_reference_subsetting = 508, RuleOwned_cross_subsetting = 509, 
    RuleRedefinition = 510, RuleOwned_redefinition = 511, RuleOwned_feature_chain = 512, 
    RuleFeature_chain = 513, RuleOwned_feature_chaining = 514, RuleFeature_inverting = 515, 
    RuleOwned_feature_inverting = 516, RuleType_featuring = 517, RuleOwned_type_featuring = 518, 
    RuleData_type = 519, RuleClass = 520, RuleStructure = 521, RuleAssociation = 522, 
    RuleAssociation_structure = 523, RuleConnector = 524, RuleConnector_declaration = 525, 
    RuleBinary_connector_declaration = 526, RuleNary_connector_declaration = 527, 
    RuleBinding_connector = 528, RuleBinding_connector_declaration = 529, 
    RuleSuccession = 530, RuleSuccession_declaration = 531, RuleBehavior = 532, 
    RuleStep = 533, RuleFunction = 534, RuleFunction_body = 535, RuleFunction_body_part = 536, 
    RuleReturn_feature_member = 537, RuleExpression = 538, RulePredicate = 539, 
    RuleBoolean_expression = 540, RuleInvariant = 541, RuleOwned_expression_reference_member = 542, 
    RuleOwned_expression_reference = 543, RuleOwned_expression_member = 544, 
    RuleOwned_expression = 545, RuleFunction_operation_arguments = 546, 
    RuleType_reference_member = 547, RuleType_result_member = 548, RuleType_reference = 549, 
    RuleReference_typing = 550, RuleSequence_expression = 551, RuleSequence_expression_list = 552, 
    RuleSequence_expression_list_member = 553, RuleFunction_reference = 554, 
    RuleBase_expression = 555, RuleNull_expression = 556, RuleFeature_reference_expression = 557, 
    RuleFeature_reference_member = 558, RuleFeature_reference = 559, RuleMetadata_access_expression = 560, 
    RuleInvocation_expression = 561, RuleInternal_invocation_expression = 562, 
    RuleConstructor_expression = 563, RuleArgument_list = 564, RulePositional_argument_list = 565, 
    RuleNamed_argument_list = 566, RuleNamed_argument_member = 567, RuleNamed_argument = 568, 
    RuleParameter_redefinition = 569, RuleBody_expression = 570, RuleExpression_body_member = 571, 
    RuleLiteral_expression = 572, RuleLiteral_boolean = 573, RuleBoolean_value = 574, 
    RuleLiteral_string = 575, RuleLiteral_integer = 576, RuleLiteral_real = 577, 
    RuleReal_value = 578, RuleLiteral_infinity = 579, RuleInteraction = 580, 
    RuleItem_flow = 581, RuleSuccession_item_flow = 582, RuleItem_flow_declaration = 583, 
    RuleItem_feature_member = 584, RuleItem_feature = 585, RuleItem_feature_specialization_part = 586, 
    RuleItem_flow_end_member = 587, RuleItem_flow_end = 588, RuleItem_flow_feature_member = 589, 
    RuleItem_flow_feature = 590, RuleItem_flow_redefinition = 591, RuleValue_part = 592, 
    RuleFeature_value = 593, RuleFeature_assignment = 594, RuleMultiplicity = 595, 
    RuleMultiplicity_subset = 596, RuleOwned_multiplicity_range = 597, RuleMultiplicity_bounds = 598, 
    RuleMultiplicity_expression_member = 599, RuleInternal_multiplicity_expression_member = 600, 
    RulePrefix_metadata_feature = 601, RuleMetadata_feature = 602, RuleMetadata_feature_declaration = 603, 
    RuleMetadata_body_element = 604, RuleMetadata_body_feature_member = 605, 
    RuleMetadata_body_feature = 606, RuleLibrary_package = 607, RulePackage_declaration = 608, 
    RuleElement_filter_member = 609, RuleMeta_assignment = 610, RuleTyped_by_operator = 611, 
    RuleSpecializes_operator = 612, RuleSubsets_operator = 613, RuleReferences_operator = 614, 
    RuleRedefines_operator = 615, RuleConjugates_operator = 616, RuleCrosses_operator = 617
  };

  explicit SysMLv2GraphicalParser(antlr4::TokenStream *input);

  SysMLv2GraphicalParser(antlr4::TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options);

  ~SysMLv2GraphicalParser() override;

  std::string getGrammarFileName() const override;

  const antlr4::atn::ATN& getATN() const override;

  const std::vector<std::string>& getRuleNames() const override;

  const antlr4::dfa::Vocabulary& getVocabulary() const override;

  antlr4::atn::SerializedATNView getSerializedATN() const override;


  class Diagram_fileContext;
  class DiagramContext;
  class Element_idContext;
  class Layout_infoContext;
  class Layout_valueContext;
  class Edge_endsContext;
  class Edge_endContext;
  class Element_graphicalContext;
  class CompartmentContext;
  class General_compartmentContext;
  class General_viewContext;
  class Ellipsis_at_lower_left_cornerContext;
  class General_elementContext;
  class Element_nodeContext;
  class Rel_nameContext;
  class Dependencies_and_annotations_elementContext;
  class Dependencies_elementContext;
  class Binary_dependencyContext;
  class N_ary_dependencyContext;
  class N_ary_dependency_client_or_supplier_linkContext;
  class N_ary_association_dotContext;
  class N_ary_dependency_client_linkContext;
  class N_ary_dependency_supplier_linkContext;
  class Annotation_nodeContext;
  class Text_blockContext;
  class Comment_nodeContext;
  class Comment_without_keywordContext;
  class Comment_with_keywordContext;
  class Documentation_nodeContext;
  class Documentation_compartmentContext;
  class Textual_representation_nodeContext;
  class Language_stringContext;
  class Annotation_linkContext;
  class Annotated_elementContext;
  class General_nodeContext;
  class Namespace_nodeContext;
  class Package_nodeContext;
  class Package_with_name_insideContext;
  class Package_with_name_in_tabContext;
  class Imported_package_with_name_insideContext;
  class Imported_package_with_name_in_tabContext;
  class Package_compartmentContext;
  class Packages_compartmentContext;
  class Packages_compartment_contentsContext;
  class Packages_compartment_elementContext;
  class Members_compartmentContext;
  class Members_compartment_contentsContext;
  class Members_compartment_elementContext;
  class Relationships_compartmentContext;
  class Relationships_compartment_contentsContext;
  class Relationships_compartment_elementContext;
  class Relationship_nameContext;
  class General_relationshipContext;
  class Import_graphicalContext;
  class Top_level_importContext;
  class Recursive_importContext;
  class Owned_membershipContext;
  class Unowned_membershipContext;
  class Type_nodeContext;
  class Definition_name_with_aliasContext;
  class Usage_name_with_aliasContext;
  class Compartment_stackContext;
  class Features_compartmentContext;
  class Features_compartment_contentsContext;
  class Features_compartment_elementContext;
  class Variants_compartmentContext;
  class Variants_compartment_contentsContext;
  class Variant_elementusages_compartmentContext;
  class Type_relationshipContext;
  class Subclassification_graphicalContext;
  class Definition_graphicalContext;
  class Subsetting_graphicalContext;
  class Reference_subsettingContext;
  class Redefinition_graphicalContext;
  class Composite_feature_membershipContext;
  class Noncomposite_feature_membershipContext;
  class El_prefixContext;
  class Usage_cpContext;
  class Extended_defContext;
  class Extended_def_name_compartmentContext;
  class Definition_nodeContext;
  class Extended_usage_graphicalContext;
  class Extended_usage_name_compartmentContext;
  class Usage_nodeContext;
  class Attribute_defContext;
  class Attribute_def_name_compartmentContext;
  class AttributeContext;
  class Attribute_name_compartmentContext;
  class Attributes_compartmentContext;
  class Attributes_compartment_contentsContext;
  class Attributes_compartment_elementContext;
  class Enumeration_defContext;
  class Enumeration_def_name_compartmentContext;
  class EnumerationContext;
  class Enumeration_name_compartmentContext;
  class Enums_compartmentContext;
  class Enums_compartment_contentsContext;
  class Enums_compartment_elementContext;
  class Item_defContext;
  class Item_def_name_compartmentContext;
  class ItemContext;
  class Item_name_compartmentContext;
  class Item_refContext;
  class Items_compartmentContext;
  class Items_compartment_contentsContext;
  class Items_compartment_elementContext;
  class Part_defContext;
  class Part_def_name_compartmentContext;
  class PartContext;
  class Part_name_compartmentContext;
  class Part_refContext;
  class Parts_compartmentContext;
  class Parts_compartment_contentsContext;
  class Parts_compartment_elementContext;
  class Directed_features_compartmentContext;
  class Directed_features_compartment_contentsContext;
  class Directed_features_compartment_elementContext;
  class Sysml_nameContext;
  class Name_or_graphical_keywordContext;
  class Connector_endContext;
  class Interface_endContext;
  class Feature_identificationContext;
  class MetaclassContext;
  class StartContext;
  class IdentificationContext;
  class Qualified_nameContext;
  class Start_elementContext;
  class StartRuleContext;
  class Relationship_bodyContext;
  class DependencyContext;
  class Dependency_declarationContext;
  class AnnotationContext;
  class Owned_annotationContext;
  class Annotating_memberContext;
  class Annotating_elementContext;
  class CommentContext;
  class DocumentationContext;
  class Textual_representationContext;
  class Root_namespaceContext;
  class PackageContext;
  class Package_bodyContext;
  class Package_body_elementContext;
  class Package_memberContext;
  class Alias_memberContext;
  class Definition_elementContext;
  class Usage_elementContext;
  class Basic_definition_prefixContext;
  class Definition_extension_keywordContext;
  class Definition_prefixContext;
  class DefinitionContext;
  class Definition_declarationContext;
  class Definition_bodyContext;
  class Definition_body_itemContext;
  class Definition_memberContext;
  class Variant_usage_memberContext;
  class Non_occurrence_usage_memberContext;
  class Occurrence_usage_memberContext;
  class Kerml_feature_memberContext;
  class Kerml_explicit_featureContext;
  class Structure_usage_memberContext;
  class Behavior_usage_memberContext;
  class Feature_directionContext;
  class Ref_prefixContext;
  class Basic_usage_prefixContext;
  class End_usage_prefixContext;
  class Owned_cross_feature_memberContext;
  class Owned_cross_featureContext;
  class Usage_extention_keywordContext;
  class Unextended_usage_prefixContext;
  class Usage_prefixContext;
  class UsageContext;
  class Usage_declarationContext;
  class Usage_completionContext;
  class Usage_bodyContext;
  class Default_reference_usageContext;
  class Reference_usageContext;
  class Variant_referenceContext;
  class Redefinition_usage_elementContext;
  class Redefinition_usageContext;
  class Non_occurrence_usage_elementContext;
  class Occurrence_usage_elementContext;
  class Structure_usage_elementContext;
  class Behavior_usage_elementContext;
  class Variant_usage_elementContext;
  class Subsclassification_partContext;
  class Multiplicity_partContext;
  class Owned_multiplicityContext;
  class Multiplicity_rangeContext;
  class Attribute_definitionContext;
  class Attribute_usageContext;
  class Enumeration_definitionContext;
  class Enumeration_bodyContext;
  class Enumeration_usage_memberContext;
  class Enumerated_valueContext;
  class Enumeration_usageContext;
  class Occurrence_definition_prefixContext;
  class Occurrence_definitionContext;
  class Individual_definitionContext;
  class Occurrence_usage_prefixContext;
  class Occurrence_usageContext;
  class Individual_usageContext;
  class Portion_usageContext;
  class Portion_kindContext;
  class Event_occurrence_usageContext;
  class Source_succession_memberContext;
  class Source_successionContext;
  class Source_end_memberContext;
  class Source_endContext;
  class Item_definitionContext;
  class Item_usageContext;
  class Part_definitionContext;
  class Part_usageContext;
  class Port_definitionContext;
  class Port_usageContext;
  class Conjungated_port_typingContext;
  class Feature_typing_targetContext;
  class TypingsContext;
  class Typed_byContext;
  class Connection_definitionContext;
  class Connection_usageContext;
  class Connector_partContext;
  class Binary_connector_partContext;
  class Nary_connector_partContext;
  class Connector_end_memberContext;
  class Connecotr_endContext;
  class Owned_cross_multiplicity_memberContext;
  class Owned_cross_multiplicityContext;
  class Binding_connector_as_usageContext;
  class Binding_end_usage_memberContext;
  class Succession_as_usageContext;
  class Interface_definitionContext;
  class Interface_bodyContext;
  class Interface_body_itemContext;
  class Interface_non_occurrence_usage_memberContext;
  class Interface_non_occurrence_usage_elementContext;
  class Interface_occurrence_usage_memberContext;
  class Interface_occurrence_usage_elementContext;
  class Default_interface_endContext;
  class Interface_usageContext;
  class Interface_usage_declarationContext;
  class Interface_partContext;
  class Binary_interface_partContext;
  class Nary_interface_partContext;
  class Interface_end_memberContext;
  class Allocation_definitionContext;
  class Allocation_usageContext;
  class Allocation_usage_declarationContext;
  class Flow_definitionContext;
  class MessageContext;
  class Message_declarationContext;
  class Message_event_memberContext;
  class Message_eventContext;
  class Flow_usageContext;
  class Succession_flow_usageContext;
  class Flow_declarationContext;
  class Flow_payload_feature_memberContext;
  class Flow_payload_featureContext;
  class Payload_featureContext;
  class Payload_feature_specialization_partContext;
  class Flow_end_memberContext;
  class Flow_endContext;
  class Flow_end_subsettingContext;
  class Feature_chain_prefixContext;
  class Flow_feature_memberContext;
  class Flow_featureContext;
  class Flow_feature_redefinitionContext;
  class Action_definitionContext;
  class Action_bodyContext;
  class Action_body_itemContext;
  class Non_behavior_body_itemContext;
  class Action_behavior_memberContext;
  class Initial_node_memberContext;
  class Action_node_memberContext;
  class Action_target_succession_memberContext;
  class Guarded_succession_memberContext;
  class Action_usageContext;
  class Action_usage_declarationContext;
  class Perform_action_usageContext;
  class Perform_action_usage_declarationContext;
  class Action_nodeContext;
  class Action_node_usage_declarationContext;
  class Action_node_prefixContext;
  class Control_nodeContext;
  class Control_node_prefixContext;
  class Merge_nodeContext;
  class Decision_nodeContext;
  class Join_nodeContext;
  class Fork_nodeContext;
  class Accept_nodeContext;
  class Accept_node_declarationContext;
  class Accept_parameter_partContext;
  class Payload_parameter_memberContext;
  class Payload_parameterContext;
  class Trigger_value_partContext;
  class Trigger_expressionContext;
  class Send_nodeContext;
  class Send_node_declarationContext;
  class Sender_receiver_partContext;
  class Node_parameter_memberContext;
  class Node_parameterContext;
  class Feature_bindingContext;
  class Assignment_nodeContext;
  class Assignment_node_declarationContext;
  class Assignment_target_memberContext;
  class Assignment_target_parameterContext;
  class Assignment_target_bindingContext;
  class Feature_chain_memberContext;
  class Owned_feature_chain_memberContext;
  class Expression_bodyContext;
  class Terminate_nodeContext;
  class If_nodeContext;
  class Expression_parameter_memberContext;
  class Action_body_parameter_memberContext;
  class Action_body_parameterContext;
  class If_node_parameter_memberContext;
  class While_loop_nodeContext;
  class For_loop_nodeContext;
  class For_variable_declaration_memberContext;
  class For_variable_declarationContext;
  class Action_target_successionContext;
  class Target_successionContext;
  class Guarded_target_successionContext;
  class Default_target_successionContext;
  class Guarded_successionContext;
  class State_definitionContext;
  class State_def_bodyContext;
  class State_body_itemContext;
  class Entry_action_memberContext;
  class Do_action_memberContext;
  class Exit_action_memberContext;
  class Entry_transition_memberContext;
  class State_action_usageContext;
  class Empty_action_usageContext;
  class State_perform_action_uageContext;
  class State_accept_action_usageContext;
  class State_send_action_usageContext;
  class State_assignment_action_usageContext;
  class Transition_usage_memberContext;
  class Target_transition_usage_memberContext;
  class State_usageContext;
  class State_usage_bodyContext;
  class Exhibit_state_usageContext;
  class Transition_usageContext;
  class Target_transition_usageContext;
  class Trigger_action_memberContext;
  class Trigger_actionContext;
  class Guard_expression_memberContext;
  class Effect_behavior_memberContext;
  class Effect_behavior_usageContext;
  class Transition_perform_action_usageContext;
  class Transition_accept_action_usageContext;
  class Transition_send_action_usageContext;
  class Transition_assignment_action_usageContext;
  class Transition_succession_memberContext;
  class Transition_successionContext;
  class Calculation_definitionContext;
  class Calculation_usageContext;
  class Calculation_bodyContext;
  class Calculation_body_partContext;
  class Calculation_body_itemContext;
  class Return_parameter_memberContext;
  class Result_expression_memberContext;
  class Constraint_definitionContext;
  class Constraint_usageContext;
  class Assert_constriant_usageContext;
  class Constraint_usage_declarationContext;
  class Requirement_definitionContext;
  class Requirement_bodyContext;
  class Requirement_body_itemContext;
  class Subject_memberContext;
  class Subject_usageContext;
  class Requirement_constraint_memberContext;
  class Requriement_kindContext;
  class Requirement_constraint_usageContext;
  class Framed_concern_memberContext;
  class Framed_concern_usageContext;
  class Actor_memberContext;
  class Actor_usageContext;
  class Stakeholder_memberContext;
  class Stakeholder_usageContext;
  class Requirement_usageContext;
  class Satisfy_requirement_usageContext;
  class Satisfaction_subject_memberContext;
  class Satisfaction_parameterContext;
  class Satisfaction_feature_valueContext;
  class Satisfaction_reference_expressionContext;
  class Concern_definitionContext;
  class Concern_usageContext;
  class Case_definitionContext;
  class Case_usageContext;
  class Case_bodyContext;
  class Case_body_itemContext;
  class Objective_memberContext;
  class Objective_requirement_usageContext;
  class Analysis_case_definitionContext;
  class Analysis_case_usageContext;
  class Verification_case_definitionContext;
  class Verification_case_usageContext;
  class Requirement_verification_memberContext;
  class Requirement_verification_usageContext;
  class Use_case_definitionContext;
  class Use_case_usageContext;
  class Include_use_case_usageContext;
  class View_definitionContext;
  class View_definition_bodyContext;
  class View_definition_body_itemContext;
  class View_rendering_memberContext;
  class View_rendering_usageContext;
  class View_usageContext;
  class View_bodyContext;
  class View_body_itemContext;
  class ExposeContext;
  class Membership_exposeContext;
  class Namespace_exposeContext;
  class Viewpoint_definitionContext;
  class Viewpoint_usageContext;
  class Rendering_definitionContext;
  class Rendering_usageContext;
  class Metadata_definitionContext;
  class Prefix_metadata_annotationContext;
  class Prefix_metadata_memberContext;
  class Prefix_metadata_usageContext;
  class Metadata_usageContext;
  class Metadata_usage_declarationContext;
  class Metadata_bodyContext;
  class Metadata_body_usage_memberContext;
  class Metadata_body_usageContext;
  class Extended_definitionContext;
  class Extended_usageContext;
  class Defined_byContext;
  class ElementsContext;
  class Relationship_owned_elementsContext;
  class Relationship_owned_elementContext;
  class Owned_related_elementContext;
  class NamespaceContext;
  class Namespace_declarationContext;
  class Namespace_bodyContext;
  class Namespace_body_elementsContext;
  class Namespace_body_elementContext;
  class Member_prefixContext;
  class Visibility_indicatorContext;
  class Namespace_memberContext;
  class Non_feature_memberContext;
  class Namespace_feature_memberContext;
  class Namespace_importContext;
  class Import_declarationContext;
  class Membership_importContext;
  class Filter_packageContext;
  class Filter_package_memberContext;
  class ElementContext;
  class Non_feature_elementContext;
  class Feature_elementContext;
  class Additional_optionsContext;
  class TypeContext;
  class Type_prefixContext;
  class Type_declarationContext;
  class Specialization_partContext;
  class Conjugation_partContext;
  class Type_relationship_partContext;
  class Disjoining_partContext;
  class Unioning_partContext;
  class Intersecting_partContext;
  class Differencing_partContext;
  class Type_bodyContext;
  class Type_body_elementsContext;
  class Type_body_elementContext;
  class SpecializationContext;
  class Owned_specializationContext;
  class Specific_typeContext;
  class General_typeContext;
  class ConjunctionContext;
  class Owned_conjugationContext;
  class DisjoiningContext;
  class Owned_disjoiningContext;
  class UnioningContext;
  class IntersectingContext;
  class DifferencingContext;
  class Feature_memberContext;
  class Type_feature_memberContext;
  class Owned_feature_memberContext;
  class ClassifierContext;
  class Classifier_declarationContext;
  class Superclassing_partContext;
  class SubclassificationContext;
  class Owned_subclassificationContext;
  class FeatureContext;
  class Anonymous_featureContext;
  class Feature_prefixContext;
  class End_feature_prefixContext;
  class Basic_feature_prefixContext;
  class Feature_declarationContext;
  class Feature_relationship_partContext;
  class Chaining_partContext;
  class Inverting_partContext;
  class Type_featuring_partContext;
  class Feature_specialization_partContext;
  class Multiplicity_modifierContext;
  class Feature_specializationContext;
  class SubsettingsContext;
  class SubsetsContext;
  class ReferencesContext;
  class CrossesContext;
  class RedefinitionsContext;
  class RedefinesContext;
  class Feature_typingContext;
  class Owned_feature_typingContext;
  class SubsettingContext;
  class Owned_subsettingContext;
  class Owned_reference_subsettingContext;
  class Owned_cross_subsettingContext;
  class RedefinitionContext;
  class Owned_redefinitionContext;
  class Owned_feature_chainContext;
  class Feature_chainContext;
  class Owned_feature_chainingContext;
  class Feature_invertingContext;
  class Owned_feature_invertingContext;
  class Type_featuringContext;
  class Owned_type_featuringContext;
  class Data_typeContext;
  class ClassContext;
  class StructureContext;
  class AssociationContext;
  class Association_structureContext;
  class ConnectorContext;
  class Connector_declarationContext;
  class Binary_connector_declarationContext;
  class Nary_connector_declarationContext;
  class Binding_connectorContext;
  class Binding_connector_declarationContext;
  class SuccessionContext;
  class Succession_declarationContext;
  class BehaviorContext;
  class StepContext;
  class FunctionContext;
  class Function_bodyContext;
  class Function_body_partContext;
  class Return_feature_memberContext;
  class ExpressionContext;
  class PredicateContext;
  class Boolean_expressionContext;
  class InvariantContext;
  class Owned_expression_reference_memberContext;
  class Owned_expression_referenceContext;
  class Owned_expression_memberContext;
  class Owned_expressionContext;
  class Function_operation_argumentsContext;
  class Type_reference_memberContext;
  class Type_result_memberContext;
  class Type_referenceContext;
  class Reference_typingContext;
  class Sequence_expressionContext;
  class Sequence_expression_listContext;
  class Sequence_expression_list_memberContext;
  class Function_referenceContext;
  class Base_expressionContext;
  class Null_expressionContext;
  class Feature_reference_expressionContext;
  class Feature_reference_memberContext;
  class Feature_referenceContext;
  class Metadata_access_expressionContext;
  class Invocation_expressionContext;
  class Internal_invocation_expressionContext;
  class Constructor_expressionContext;
  class Argument_listContext;
  class Positional_argument_listContext;
  class Named_argument_listContext;
  class Named_argument_memberContext;
  class Named_argumentContext;
  class Parameter_redefinitionContext;
  class Body_expressionContext;
  class Expression_body_memberContext;
  class Literal_expressionContext;
  class Literal_booleanContext;
  class Boolean_valueContext;
  class Literal_stringContext;
  class Literal_integerContext;
  class Literal_realContext;
  class Real_valueContext;
  class Literal_infinityContext;
  class InteractionContext;
  class Item_flowContext;
  class Succession_item_flowContext;
  class Item_flow_declarationContext;
  class Item_feature_memberContext;
  class Item_featureContext;
  class Item_feature_specialization_partContext;
  class Item_flow_end_memberContext;
  class Item_flow_endContext;
  class Item_flow_feature_memberContext;
  class Item_flow_featureContext;
  class Item_flow_redefinitionContext;
  class Value_partContext;
  class Feature_valueContext;
  class Feature_assignmentContext;
  class MultiplicityContext;
  class Multiplicity_subsetContext;
  class Owned_multiplicity_rangeContext;
  class Multiplicity_boundsContext;
  class Multiplicity_expression_memberContext;
  class Internal_multiplicity_expression_memberContext;
  class Prefix_metadata_featureContext;
  class Metadata_featureContext;
  class Metadata_feature_declarationContext;
  class Metadata_body_elementContext;
  class Metadata_body_feature_memberContext;
  class Metadata_body_featureContext;
  class Library_packageContext;
  class Package_declarationContext;
  class Element_filter_memberContext;
  class Meta_assignmentContext;
  class Typed_by_operatorContext;
  class Specializes_operatorContext;
  class Subsets_operatorContext;
  class References_operatorContext;
  class Redefines_operatorContext;
  class Conjugates_operatorContext;
  class Crosses_operatorContext; 

  class SYSMLV2FILE_EXPORT Diagram_fileContext : public antlr4::ParserRuleContext {
  public:
    Diagram_fileContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *EOF();
    std::vector<DiagramContext *> diagram();
    DiagramContext* diagram(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Diagram_fileContext* diagram_file();

  class SYSMLV2FILE_EXPORT DiagramContext : public antlr4::ParserRuleContext {
  public:
    DiagramContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_DIAGRAM();
    antlr4::tree::TerminalNode *GKEYWORD_GENERAL_VIEW();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    General_viewContext *general_view();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  DiagramContext* diagram();

  class SYSMLV2FILE_EXPORT Element_idContext : public antlr4::ParserRuleContext {
  public:
    Element_idContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Sysml_nameContext *sysml_name();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Element_idContext* element_id();

  class SYSMLV2FILE_EXPORT Layout_infoContext : public antlr4::ParserRuleContext {
  public:
    Layout_infoContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_LAYOUT();
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_OPEN();
    std::vector<Layout_valueContext *> layout_value();
    Layout_valueContext* layout_value(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Layout_infoContext* layout_info();

  class SYSMLV2FILE_EXPORT Layout_valueContext : public antlr4::ParserRuleContext {
  public:
    Layout_valueContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Literal_integerContext *literal_integer();
    Literal_realContext *literal_real();
    antlr4::tree::TerminalNode *SYMBOL_MINUS();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Layout_valueContext* layout_value();

  class SYSMLV2FILE_EXPORT Edge_endsContext : public antlr4::ParserRuleContext {
  public:
    Edge_endsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_OPEN();
    std::vector<Edge_endContext *> edge_end();
    Edge_endContext* edge_end(size_t i);
    antlr4::tree::TerminalNode *SYMBOL_ARROW();
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Edge_endsContext* edge_ends();

  class SYSMLV2FILE_EXPORT Edge_endContext : public antlr4::ParserRuleContext {
  public:
    Edge_endContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Element_idContext *element_id();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Edge_endContext* edge_end();

  class SYSMLV2FILE_EXPORT Element_graphicalContext : public antlr4::ParserRuleContext {
  public:
    Element_graphicalContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Dependencies_and_annotations_elementContext *dependencies_and_annotations_element();
    General_elementContext *general_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Element_graphicalContext* element_graphical();

  class SYSMLV2FILE_EXPORT CompartmentContext : public antlr4::ParserRuleContext {
  public:
    CompartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Package_compartmentContext *package_compartment();
    Features_compartmentContext *features_compartment();
    Variants_compartmentContext *variants_compartment();
    Variant_elementusages_compartmentContext *variant_elementusages_compartment();
    Attributes_compartmentContext *attributes_compartment();
    Enums_compartmentContext *enums_compartment();
    Items_compartmentContext *items_compartment();
    Parts_compartmentContext *parts_compartment();
    Directed_features_compartmentContext *directed_features_compartment();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  CompartmentContext* compartment();

  class SYSMLV2FILE_EXPORT General_compartmentContext : public antlr4::ParserRuleContext {
  public:
    General_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_GENERAL_COMPARTMENT();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    General_viewContext *general_view();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  General_compartmentContext* general_compartment();

  class SYSMLV2FILE_EXPORT General_viewContext : public antlr4::ParserRuleContext {
  public:
    General_viewContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<General_elementContext *> general_element();
    General_elementContext* general_element(size_t i);
    std::vector<Dependencies_and_annotations_elementContext *> dependencies_and_annotations_element();
    Dependencies_and_annotations_elementContext* dependencies_and_annotations_element(size_t i);
    Ellipsis_at_lower_left_cornerContext *ellipsis_at_lower_left_corner();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  General_viewContext* general_view();

  class SYSMLV2FILE_EXPORT Ellipsis_at_lower_left_cornerContext : public antlr4::ParserRuleContext {
  public:
    Ellipsis_at_lower_left_cornerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GELLIPSIS();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Ellipsis_at_lower_left_cornerContext* ellipsis_at_lower_left_corner();

  class SYSMLV2FILE_EXPORT General_elementContext : public antlr4::ParserRuleContext {
  public:
    General_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    General_nodeContext *general_node();
    General_relationshipContext *general_relationship();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  General_elementContext* general_element();

  class SYSMLV2FILE_EXPORT Element_nodeContext : public antlr4::ParserRuleContext {
  public:
    Element_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_nodeContext *usage_node();
    Definition_nodeContext *definition_node();
    Annotation_nodeContext *annotation_node();
    Namespace_nodeContext *namespace_node();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Element_nodeContext* element_node();

  class SYSMLV2FILE_EXPORT Rel_nameContext : public antlr4::ParserRuleContext {
  public:
    Rel_nameContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    IdentificationContext *identification();
    std::vector<Sysml_nameContext *> sysml_name();
    Sysml_nameContext* sysml_name(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_NAMESPACE_SUBSET();
    antlr4::tree::TerminalNode* SYMBOL_NAMESPACE_SUBSET(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Rel_nameContext* rel_name();

  class SYSMLV2FILE_EXPORT Dependencies_and_annotations_elementContext : public antlr4::ParserRuleContext {
  public:
    Dependencies_and_annotations_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Dependencies_elementContext *dependencies_element();
    Annotation_nodeContext *annotation_node();
    Annotation_linkContext *annotation_link();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Dependencies_and_annotations_elementContext* dependencies_and_annotations_element();

  class SYSMLV2FILE_EXPORT Dependencies_elementContext : public antlr4::ParserRuleContext {
  public:
    Dependencies_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Binary_dependencyContext *binary_dependency();
    N_ary_dependencyContext *n_ary_dependency();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Dependencies_elementContext* dependencies_element();

  class SYSMLV2FILE_EXPORT Binary_dependencyContext : public antlr4::ParserRuleContext {
  public:
    Binary_dependencyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_BINARY_DEPENDENCY();
    Edge_endsContext *edge_ends();
    Element_idContext *element_id();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Rel_nameContext *rel_name();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Binary_dependencyContext* binary_dependency();

  class SYSMLV2FILE_EXPORT N_ary_dependencyContext : public antlr4::ParserRuleContext {
  public:
    N_ary_dependencyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    N_ary_association_dotContext *n_ary_association_dot();
    N_ary_dependency_client_or_supplier_linkContext *n_ary_dependency_client_or_supplier_link();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  N_ary_dependencyContext* n_ary_dependency();

  class SYSMLV2FILE_EXPORT N_ary_dependency_client_or_supplier_linkContext : public antlr4::ParserRuleContext {
  public:
    N_ary_dependency_client_or_supplier_linkContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    N_ary_dependency_client_linkContext *n_ary_dependency_client_link();
    N_ary_dependency_supplier_linkContext *n_ary_dependency_supplier_link();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  N_ary_dependency_client_or_supplier_linkContext* n_ary_dependency_client_or_supplier_link();

  class SYSMLV2FILE_EXPORT N_ary_association_dotContext : public antlr4::ParserRuleContext {
  public:
    N_ary_association_dotContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_N_ARY_ASSOCIATION_DOT();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Rel_nameContext *rel_name();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  N_ary_association_dotContext* n_ary_association_dot();

  class SYSMLV2FILE_EXPORT N_ary_dependency_client_linkContext : public antlr4::ParserRuleContext {
  public:
    N_ary_dependency_client_linkContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_N_ARY_DEPENDENCY_CLIENT_LINK();
    Edge_endsContext *edge_ends();
    Element_idContext *element_id();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  N_ary_dependency_client_linkContext* n_ary_dependency_client_link();

  class SYSMLV2FILE_EXPORT N_ary_dependency_supplier_linkContext : public antlr4::ParserRuleContext {
  public:
    N_ary_dependency_supplier_linkContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_N_ARY_DEPENDENCY_SUPPLIER_LINK();
    Edge_endsContext *edge_ends();
    Element_idContext *element_id();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  N_ary_dependency_supplier_linkContext* n_ary_dependency_supplier_link();

  class SYSMLV2FILE_EXPORT Annotation_nodeContext : public antlr4::ParserRuleContext {
  public:
    Annotation_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Comment_nodeContext *comment_node();
    Documentation_nodeContext *documentation_node();
    Textual_representation_nodeContext *textual_representation_node();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Annotation_nodeContext* annotation_node();

  class SYSMLV2FILE_EXPORT Text_blockContext : public antlr4::ParserRuleContext {
  public:
    Text_blockContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *REGULAR_COMMENT();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Text_blockContext* text_block();

  class SYSMLV2FILE_EXPORT Comment_nodeContext : public antlr4::ParserRuleContext {
  public:
    Comment_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Comment_without_keywordContext *comment_without_keyword();
    Comment_with_keywordContext *comment_with_keyword();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Comment_nodeContext* comment_node();

  class SYSMLV2FILE_EXPORT Comment_without_keywordContext : public antlr4::ParserRuleContext {
  public:
    Comment_without_keywordContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_COMMENT_WITHOUT_KEYWORD();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Text_blockContext *text_block();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Comment_without_keywordContext* comment_without_keyword();

  class SYSMLV2FILE_EXPORT Comment_with_keywordContext : public antlr4::ParserRuleContext {
  public:
    Comment_with_keywordContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_COMMENT_WITH_KEYWORD();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    antlr4::tree::TerminalNode *KEYWORD_COMMENT();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    Text_blockContext *text_block();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();
    IdentificationContext *identification();
    antlr4::tree::TerminalNode *KEYWORD_LOCALE();
    antlr4::tree::TerminalNode *STRING_VALUE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Comment_with_keywordContext* comment_with_keyword();

  class SYSMLV2FILE_EXPORT Documentation_nodeContext : public antlr4::ParserRuleContext {
  public:
    Documentation_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_DOCUMENTATION_NODE();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    antlr4::tree::TerminalNode *KEYWORD_DOC();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    Text_blockContext *text_block();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();
    IdentificationContext *identification();
    antlr4::tree::TerminalNode *KEYWORD_LOCALE();
    antlr4::tree::TerminalNode *STRING_VALUE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Documentation_nodeContext* documentation_node();

  class SYSMLV2FILE_EXPORT Documentation_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Documentation_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_DOCUMENTATION_COMPARTMENT();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Text_blockContext *text_block();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    IdentificationContext *identification();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Documentation_compartmentContext* documentation_compartment();

  class SYSMLV2FILE_EXPORT Textual_representation_nodeContext : public antlr4::ParserRuleContext {
  public:
    Textual_representation_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_TEXTUAL_REPRESENTATION_NODE();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    antlr4::tree::TerminalNode *KEYWORD_REP();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    Language_stringContext *language_string();
    Text_blockContext *text_block();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();
    IdentificationContext *identification();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Textual_representation_nodeContext* textual_representation_node();

  class SYSMLV2FILE_EXPORT Language_stringContext : public antlr4::ParserRuleContext {
  public:
    Language_stringContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_LANGUAGE();
    antlr4::tree::TerminalNode *STRING_VALUE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Language_stringContext* language_string();

  class SYSMLV2FILE_EXPORT Annotation_linkContext : public antlr4::ParserRuleContext {
  public:
    Annotation_linkContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_ANNOTATION_LINK();
    Edge_endsContext *edge_ends();
    Element_idContext *element_id();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Rel_nameContext *rel_name();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Annotation_linkContext* annotation_link();

  class SYSMLV2FILE_EXPORT Annotated_elementContext : public antlr4::ParserRuleContext {
  public:
    Annotated_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Element_graphicalContext *element_graphical();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Annotated_elementContext* annotated_element();

  class SYSMLV2FILE_EXPORT General_nodeContext : public antlr4::ParserRuleContext {
  public:
    General_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Namespace_nodeContext *namespace_node();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  General_nodeContext* general_node();

  class SYSMLV2FILE_EXPORT Namespace_nodeContext : public antlr4::ParserRuleContext {
  public:
    Namespace_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Package_nodeContext *package_node();
    Type_nodeContext *type_node();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Namespace_nodeContext* namespace_node();

  class SYSMLV2FILE_EXPORT Package_nodeContext : public antlr4::ParserRuleContext {
  public:
    Package_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Package_with_name_insideContext *package_with_name_inside();
    Package_with_name_in_tabContext *package_with_name_in_tab();
    Imported_package_with_name_insideContext *imported_package_with_name_inside();
    Imported_package_with_name_in_tabContext *imported_package_with_name_in_tab();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Package_nodeContext* package_node();

  class SYSMLV2FILE_EXPORT Package_with_name_insideContext : public antlr4::ParserRuleContext {
  public:
    Package_with_name_insideContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_PACKAGE_WITH_NAME_INSIDE();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();
    IdentificationContext *identification();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Package_with_name_insideContext* package_with_name_inside();

  class SYSMLV2FILE_EXPORT Package_with_name_in_tabContext : public antlr4::ParserRuleContext {
  public:
    Package_with_name_in_tabContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_PACKAGE_WITH_NAME_IN_TAB();
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode* SYMBOL_CURLY_BRACKET_OPEN(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_CURLY_BRACKET_CLOSE();
    antlr4::tree::TerminalNode* SYMBOL_CURLY_BRACKET_CLOSE(size_t i);
    Element_idContext *element_id();
    Layout_infoContext *layout_info();
    IdentificationContext *identification();
    antlr4::tree::TerminalNode *GKEYWORD_GENERAL_VIEW();
    General_viewContext *general_view();
    std::vector<Package_compartmentContext *> package_compartment();
    Package_compartmentContext* package_compartment(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Package_with_name_in_tabContext* package_with_name_in_tab();

  class SYSMLV2FILE_EXPORT Imported_package_with_name_insideContext : public antlr4::ParserRuleContext {
  public:
    Imported_package_with_name_insideContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_IMPORTED_PACKAGE_WITH_NAME_INSIDE();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();
    IdentificationContext *identification();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Imported_package_with_name_insideContext* imported_package_with_name_inside();

  class SYSMLV2FILE_EXPORT Imported_package_with_name_in_tabContext : public antlr4::ParserRuleContext {
  public:
    Imported_package_with_name_in_tabContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_IMPORTED_PACKAGE_WITH_NAME_IN_TAB();
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode* SYMBOL_CURLY_BRACKET_OPEN(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_CURLY_BRACKET_CLOSE();
    antlr4::tree::TerminalNode* SYMBOL_CURLY_BRACKET_CLOSE(size_t i);
    Element_idContext *element_id();
    Layout_infoContext *layout_info();
    IdentificationContext *identification();
    antlr4::tree::TerminalNode *GKEYWORD_GENERAL_VIEW();
    General_viewContext *general_view();
    std::vector<Package_compartmentContext *> package_compartment();
    Package_compartmentContext* package_compartment(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Imported_package_with_name_in_tabContext* imported_package_with_name_in_tab();

  class SYSMLV2FILE_EXPORT Package_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Package_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    General_compartmentContext *general_compartment();
    Documentation_compartmentContext *documentation_compartment();
    Packages_compartmentContext *packages_compartment();
    Members_compartmentContext *members_compartment();
    Relationships_compartmentContext *relationships_compartment();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Package_compartmentContext* package_compartment();

  class SYSMLV2FILE_EXPORT Packages_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Packages_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_PACKAGES_COMPARTMENT();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Packages_compartment_contentsContext *packages_compartment_contents();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Packages_compartmentContext* packages_compartment();

  class SYSMLV2FILE_EXPORT Packages_compartment_contentsContext : public antlr4::ParserRuleContext {
  public:
    Packages_compartment_contentsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Packages_compartment_elementContext *> packages_compartment_element();
    Packages_compartment_elementContext* packages_compartment_element(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode* SYMBOL_STATEMENT_DELIMITER(size_t i);
    antlr4::tree::TerminalNode *GELLIPSIS();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Packages_compartment_contentsContext* packages_compartment_contents();

  class SYSMLV2FILE_EXPORT Packages_compartment_elementContext : public antlr4::ParserRuleContext {
  public:
    Packages_compartment_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    IdentificationContext *identification();
    El_prefixContext *el_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Packages_compartment_elementContext* packages_compartment_element();

  class SYSMLV2FILE_EXPORT Members_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Members_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_MEMBERS_COMPARTMENT();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Members_compartment_contentsContext *members_compartment_contents();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Members_compartmentContext* members_compartment();

  class SYSMLV2FILE_EXPORT Members_compartment_contentsContext : public antlr4::ParserRuleContext {
  public:
    Members_compartment_contentsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Members_compartment_elementContext *> members_compartment_element();
    Members_compartment_elementContext* members_compartment_element(size_t i);
    antlr4::tree::TerminalNode *GELLIPSIS();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Members_compartment_contentsContext* members_compartment_contents();

  class SYSMLV2FILE_EXPORT Members_compartment_elementContext : public antlr4::ParserRuleContext {
  public:
    Members_compartment_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_elementContext *usage_element();
    Definition_elementContext *definition_element();
    El_prefixContext *el_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Members_compartment_elementContext* members_compartment_element();

  class SYSMLV2FILE_EXPORT Relationships_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Relationships_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_RELATIONSHIPS_COMPARTMENT();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Relationships_compartment_contentsContext *relationships_compartment_contents();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Relationships_compartmentContext* relationships_compartment();

  class SYSMLV2FILE_EXPORT Relationships_compartment_contentsContext : public antlr4::ParserRuleContext {
  public:
    Relationships_compartment_contentsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Relationships_compartment_elementContext *> relationships_compartment_element();
    Relationships_compartment_elementContext* relationships_compartment_element(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode* SYMBOL_STATEMENT_DELIMITER(size_t i);
    antlr4::tree::TerminalNode *GELLIPSIS();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Relationships_compartment_contentsContext* relationships_compartment_contents();

  class SYSMLV2FILE_EXPORT Relationships_compartment_elementContext : public antlr4::ParserRuleContext {
  public:
    Relationships_compartment_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Relationship_nameContext *relationship_name();
    Qualified_nameContext *qualified_name();
    El_prefixContext *el_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Relationships_compartment_elementContext* relationships_compartment_element();

  class SYSMLV2FILE_EXPORT Relationship_nameContext : public antlr4::ParserRuleContext {
  public:
    Relationship_nameContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_DEFINES();
    antlr4::tree::TerminalNode *KEYWORD_DEFINED();
    antlr4::tree::TerminalNode *KEYWORD_BY();
    antlr4::tree::TerminalNode *KEYWORD_SPECIALIZES();
    antlr4::tree::TerminalNode *GKEYWORD_SPECIALIZED();
    antlr4::tree::TerminalNode *KEYWORD_CONNECT();
    antlr4::tree::TerminalNode *KEYWORD_TO();
    antlr4::tree::TerminalNode *KEYWORD_SUBSETS();
    antlr4::tree::TerminalNode *GKEYWORD_SUBSETTED();
    antlr4::tree::TerminalNode *GKEYWORD_PERFORMS();
    antlr4::tree::TerminalNode *GKEYWORD_PERFORMED();
    antlr4::tree::TerminalNode *GKEYWORD_ALLOCATED();
    antlr4::tree::TerminalNode *KEYWORD_SATISFY();
    antlr4::tree::TerminalNode *GKEYWORD_SATISFIED();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Relationship_nameContext* relationship_name();

  class SYSMLV2FILE_EXPORT General_relationshipContext : public antlr4::ParserRuleContext {
  public:
    General_relationshipContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Import_graphicalContext *import_graphical();
    Top_level_importContext *top_level_import();
    Recursive_importContext *recursive_import();
    Owned_membershipContext *owned_membership();
    Unowned_membershipContext *unowned_membership();
    Type_relationshipContext *type_relationship();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  General_relationshipContext* general_relationship();

  class SYSMLV2FILE_EXPORT Import_graphicalContext : public antlr4::ParserRuleContext {
  public:
    Import_graphicalContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> KEYWORD_IMPORT();
    antlr4::tree::TerminalNode* KEYWORD_IMPORT(size_t i);
    Edge_endsContext *edge_ends();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Visibility_indicatorContext *visibility_indicator();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Import_graphicalContext* import_graphical();

  class SYSMLV2FILE_EXPORT Top_level_importContext : public antlr4::ParserRuleContext {
  public:
    Top_level_importContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_TOP_LEVEL_IMPORT();
    Edge_endsContext *edge_ends();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    antlr4::tree::TerminalNode *KEYWORD_IMPORT();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    antlr4::tree::TerminalNode *SYMBOL_STAR();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Visibility_indicatorContext *visibility_indicator();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Top_level_importContext* top_level_import();

  class SYSMLV2FILE_EXPORT Recursive_importContext : public antlr4::ParserRuleContext {
  public:
    Recursive_importContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_RECURSIVE_IMPORT();
    Edge_endsContext *edge_ends();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    antlr4::tree::TerminalNode *KEYWORD_IMPORT();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    antlr4::tree::TerminalNode *SYMBOL_DOUBLE_STAR();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Visibility_indicatorContext *visibility_indicator();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Recursive_importContext* recursive_import();

  class SYSMLV2FILE_EXPORT Owned_membershipContext : public antlr4::ParserRuleContext {
  public:
    Owned_membershipContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_OWNED_MEMBERSHIP();
    Edge_endsContext *edge_ends();
    Element_idContext *element_id();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_membershipContext* owned_membership();

  class SYSMLV2FILE_EXPORT Unowned_membershipContext : public antlr4::ParserRuleContext {
  public:
    Unowned_membershipContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_UNOWNED_MEMBERSHIP();
    Edge_endsContext *edge_ends();
    Element_idContext *element_id();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Unowned_membershipContext* unowned_membership();

  class SYSMLV2FILE_EXPORT Type_nodeContext : public antlr4::ParserRuleContext {
  public:
    Type_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Definition_nodeContext *definition_node();
    Usage_nodeContext *usage_node();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Type_nodeContext* type_node();

  class SYSMLV2FILE_EXPORT Definition_name_with_aliasContext : public antlr4::ParserRuleContext {
  public:
    Definition_name_with_aliasContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Definition_declarationContext *definition_declaration();
    Subsclassification_partContext *subsclassification_part();
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    antlr4::tree::TerminalNode *KEYWORD_ALIAS();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    std::vector<Qualified_nameContext *> qualified_name();
    Qualified_nameContext* qualified_name(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Definition_name_with_aliasContext* definition_name_with_alias();

  class SYSMLV2FILE_EXPORT Usage_name_with_aliasContext : public antlr4::ParserRuleContext {
  public:
    Usage_name_with_aliasContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_UPPER();
    Usage_declarationContext *usage_declaration();
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    antlr4::tree::TerminalNode *KEYWORD_ALIAS();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    std::vector<Qualified_nameContext *> qualified_name();
    Qualified_nameContext* qualified_name(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Usage_name_with_aliasContext* usage_name_with_alias();

  class SYSMLV2FILE_EXPORT Compartment_stackContext : public antlr4::ParserRuleContext {
  public:
    Compartment_stackContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<CompartmentContext *> compartment();
    CompartmentContext* compartment(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Compartment_stackContext* compartment_stack();

  class SYSMLV2FILE_EXPORT Features_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Features_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_FEATURES_COMPARTMENT();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Features_compartment_contentsContext *features_compartment_contents();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Features_compartmentContext* features_compartment();

  class SYSMLV2FILE_EXPORT Features_compartment_contentsContext : public antlr4::ParserRuleContext {
  public:
    Features_compartment_contentsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Features_compartment_elementContext *> features_compartment_element();
    Features_compartment_elementContext* features_compartment_element(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode* SYMBOL_STATEMENT_DELIMITER(size_t i);
    antlr4::tree::TerminalNode *GELLIPSIS();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Features_compartment_contentsContext* features_compartment_contents();

  class SYSMLV2FILE_EXPORT Features_compartment_elementContext : public antlr4::ParserRuleContext {
  public:
    Features_compartment_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_prefixContext *usage_prefix();
    Usage_cpContext *usage_cp();
    El_prefixContext *el_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Features_compartment_elementContext* features_compartment_element();

  class SYSMLV2FILE_EXPORT Variants_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Variants_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_VARIANTS_COMPARTMENT();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Variants_compartment_contentsContext *variants_compartment_contents();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Variants_compartmentContext* variants_compartment();

  class SYSMLV2FILE_EXPORT Variants_compartment_contentsContext : public antlr4::ParserRuleContext {
  public:
    Variants_compartment_contentsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Members_compartment_contentsContext *members_compartment_contents();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Variants_compartment_contentsContext* variants_compartment_contents();

  class SYSMLV2FILE_EXPORT Variant_elementusages_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Variant_elementusages_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_VARIANT_ELEMENTUSAGES_COMPARTMENT();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Variants_compartment_contentsContext *variants_compartment_contents();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Variant_elementusages_compartmentContext* variant_elementusages_compartment();

  class SYSMLV2FILE_EXPORT Type_relationshipContext : public antlr4::ParserRuleContext {
  public:
    Type_relationshipContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Subclassification_graphicalContext *subclassification_graphical();
    Subsetting_graphicalContext *subsetting_graphical();
    Reference_subsettingContext *reference_subsetting();
    Definition_graphicalContext *definition_graphical();
    Redefinition_graphicalContext *redefinition_graphical();
    Composite_feature_membershipContext *composite_feature_membership();
    Noncomposite_feature_membershipContext *noncomposite_feature_membership();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Type_relationshipContext* type_relationship();

  class SYSMLV2FILE_EXPORT Subclassification_graphicalContext : public antlr4::ParserRuleContext {
  public:
    Subclassification_graphicalContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_SUBCLASSIFICATION();
    Edge_endsContext *edge_ends();
    Element_idContext *element_id();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Subclassification_graphicalContext* subclassification_graphical();

  class SYSMLV2FILE_EXPORT Definition_graphicalContext : public antlr4::ParserRuleContext {
  public:
    Definition_graphicalContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_DEFINITION();
    Edge_endsContext *edge_ends();
    Element_idContext *element_id();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Definition_graphicalContext* definition_graphical();

  class SYSMLV2FILE_EXPORT Subsetting_graphicalContext : public antlr4::ParserRuleContext {
  public:
    Subsetting_graphicalContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_SUBSETTING();
    Edge_endsContext *edge_ends();
    Element_idContext *element_id();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Subsetting_graphicalContext* subsetting_graphical();

  class SYSMLV2FILE_EXPORT Reference_subsettingContext : public antlr4::ParserRuleContext {
  public:
    Reference_subsettingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_REFERENCE_SUBSETTING();
    Edge_endsContext *edge_ends();
    Element_idContext *element_id();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Reference_subsettingContext* reference_subsetting();

  class SYSMLV2FILE_EXPORT Redefinition_graphicalContext : public antlr4::ParserRuleContext {
  public:
    Redefinition_graphicalContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_REDEFINITION();
    Edge_endsContext *edge_ends();
    Element_idContext *element_id();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Redefinition_graphicalContext* redefinition_graphical();

  class SYSMLV2FILE_EXPORT Composite_feature_membershipContext : public antlr4::ParserRuleContext {
  public:
    Composite_feature_membershipContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_COMPOSITE_FEATURE_MEMBERSHIP();
    Edge_endsContext *edge_ends();
    Element_idContext *element_id();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Composite_feature_membershipContext* composite_feature_membership();

  class SYSMLV2FILE_EXPORT Noncomposite_feature_membershipContext : public antlr4::ParserRuleContext {
  public:
    Noncomposite_feature_membershipContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_NONCOMPOSITE_FEATURE_MEMBERSHIP();
    Edge_endsContext *edge_ends();
    Element_idContext *element_id();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Noncomposite_feature_membershipContext* noncomposite_feature_membership();

  class SYSMLV2FILE_EXPORT El_prefixContext : public antlr4::ParserRuleContext {
  public:
    El_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_UPPER();
    antlr4::tree::TerminalNode *SYMBOL_SLASH();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  El_prefixContext* el_prefix();

  class SYSMLV2FILE_EXPORT Usage_cpContext : public antlr4::ParserRuleContext {
  public:
    Usage_cpContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_declarationContext *usage_declaration();
    Value_partContext *value_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Usage_cpContext* usage_cp();

  class SYSMLV2FILE_EXPORT Extended_defContext : public antlr4::ParserRuleContext {
  public:
    Extended_defContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_EXTENDED_DEF();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Extended_def_name_compartmentContext *extended_def_name_compartment();
    Compartment_stackContext *compartment_stack();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Extended_defContext* extended_def();

  class SYSMLV2FILE_EXPORT Extended_def_name_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Extended_def_name_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    Definition_name_with_aliasContext *definition_name_with_alias();
    Basic_definition_prefixContext *basic_definition_prefix();
    std::vector<Definition_extension_keywordContext *> definition_extension_keyword();
    Definition_extension_keywordContext* definition_extension_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Extended_def_name_compartmentContext* extended_def_name_compartment();

  class SYSMLV2FILE_EXPORT Definition_nodeContext : public antlr4::ParserRuleContext {
  public:
    Definition_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Extended_defContext *extended_def();
    Attribute_defContext *attribute_def();
    Enumeration_defContext *enumeration_def();
    Item_defContext *item_def();
    Part_defContext *part_def();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Definition_nodeContext* definition_node();

  class SYSMLV2FILE_EXPORT Extended_usage_graphicalContext : public antlr4::ParserRuleContext {
  public:
    Extended_usage_graphicalContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_EXTENDED_USAGE();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Extended_usage_name_compartmentContext *extended_usage_name_compartment();
    Compartment_stackContext *compartment_stack();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Extended_usage_graphicalContext* extended_usage_graphical();

  class SYSMLV2FILE_EXPORT Extended_usage_name_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Extended_usage_name_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    Basic_usage_prefixContext *basic_usage_prefix();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    Usage_name_with_aliasContext *usage_name_with_alias();
    std::vector<Usage_extention_keywordContext *> usage_extention_keyword();
    Usage_extention_keywordContext* usage_extention_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Extended_usage_name_compartmentContext* extended_usage_name_compartment();

  class SYSMLV2FILE_EXPORT Usage_nodeContext : public antlr4::ParserRuleContext {
  public:
    Usage_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Extended_usage_graphicalContext *extended_usage_graphical();
    AttributeContext *attribute();
    EnumerationContext *enumeration();
    ItemContext *item();
    Item_refContext *item_ref();
    PartContext *part();
    Part_refContext *part_ref();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Usage_nodeContext* usage_node();

  class SYSMLV2FILE_EXPORT Attribute_defContext : public antlr4::ParserRuleContext {
  public:
    Attribute_defContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_ATTRIBUTE_DEF();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Attribute_def_name_compartmentContext *attribute_def_name_compartment();
    Compartment_stackContext *compartment_stack();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Attribute_defContext* attribute_def();

  class SYSMLV2FILE_EXPORT Attribute_def_name_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Attribute_def_name_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    Definition_prefixContext *definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ATTRIBUTE();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    Definition_name_with_aliasContext *definition_name_with_alias();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Attribute_def_name_compartmentContext* attribute_def_name_compartment();

  class SYSMLV2FILE_EXPORT AttributeContext : public antlr4::ParserRuleContext {
  public:
    AttributeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_ATTRIBUTE();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Attribute_name_compartmentContext *attribute_name_compartment();
    Compartment_stackContext *compartment_stack();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  AttributeContext* attribute();

  class SYSMLV2FILE_EXPORT Attribute_name_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Attribute_name_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    Usage_prefixContext *usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ATTRIBUTE();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    Usage_name_with_aliasContext *usage_name_with_alias();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Attribute_name_compartmentContext* attribute_name_compartment();

  class SYSMLV2FILE_EXPORT Attributes_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Attributes_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_ATTRIBUTES_COMPARTMENT();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Attributes_compartment_contentsContext *attributes_compartment_contents();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Attributes_compartmentContext* attributes_compartment();

  class SYSMLV2FILE_EXPORT Attributes_compartment_contentsContext : public antlr4::ParserRuleContext {
  public:
    Attributes_compartment_contentsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Attributes_compartment_elementContext *> attributes_compartment_element();
    Attributes_compartment_elementContext* attributes_compartment_element(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode* SYMBOL_STATEMENT_DELIMITER(size_t i);
    antlr4::tree::TerminalNode *GELLIPSIS();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Attributes_compartment_contentsContext* attributes_compartment_contents();

  class SYSMLV2FILE_EXPORT Attributes_compartment_elementContext : public antlr4::ParserRuleContext {
  public:
    Attributes_compartment_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_prefixContext *usage_prefix();
    Usage_cpContext *usage_cp();
    El_prefixContext *el_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Attributes_compartment_elementContext* attributes_compartment_element();

  class SYSMLV2FILE_EXPORT Enumeration_defContext : public antlr4::ParserRuleContext {
  public:
    Enumeration_defContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_ENUMERATION_DEF();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Enumeration_def_name_compartmentContext *enumeration_def_name_compartment();
    Compartment_stackContext *compartment_stack();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Enumeration_defContext* enumeration_def();

  class SYSMLV2FILE_EXPORT Enumeration_def_name_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Enumeration_def_name_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    Definition_prefixContext *definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ENUM();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    Definition_name_with_aliasContext *definition_name_with_alias();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Enumeration_def_name_compartmentContext* enumeration_def_name_compartment();

  class SYSMLV2FILE_EXPORT EnumerationContext : public antlr4::ParserRuleContext {
  public:
    EnumerationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_ENUMERATION();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Enumeration_name_compartmentContext *enumeration_name_compartment();
    Compartment_stackContext *compartment_stack();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  EnumerationContext* enumeration();

  class SYSMLV2FILE_EXPORT Enumeration_name_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Enumeration_name_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    Usage_prefixContext *usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ENUM();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    Usage_name_with_aliasContext *usage_name_with_alias();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Enumeration_name_compartmentContext* enumeration_name_compartment();

  class SYSMLV2FILE_EXPORT Enums_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Enums_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_ENUMS_COMPARTMENT();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Enums_compartment_contentsContext *enums_compartment_contents();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Enums_compartmentContext* enums_compartment();

  class SYSMLV2FILE_EXPORT Enums_compartment_contentsContext : public antlr4::ParserRuleContext {
  public:
    Enums_compartment_contentsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Enums_compartment_elementContext *> enums_compartment_element();
    Enums_compartment_elementContext* enums_compartment_element(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode* SYMBOL_STATEMENT_DELIMITER(size_t i);
    antlr4::tree::TerminalNode *GELLIPSIS();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Enums_compartment_contentsContext* enums_compartment_contents();

  class SYSMLV2FILE_EXPORT Enums_compartment_elementContext : public antlr4::ParserRuleContext {
  public:
    Enums_compartment_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_prefixContext *usage_prefix();
    Usage_cpContext *usage_cp();
    El_prefixContext *el_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Enums_compartment_elementContext* enums_compartment_element();

  class SYSMLV2FILE_EXPORT Item_defContext : public antlr4::ParserRuleContext {
  public:
    Item_defContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_ITEM_DEF();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Item_def_name_compartmentContext *item_def_name_compartment();
    Compartment_stackContext *compartment_stack();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Item_defContext* item_def();

  class SYSMLV2FILE_EXPORT Item_def_name_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Item_def_name_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    Definition_prefixContext *definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ITEM();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    Definition_name_with_aliasContext *definition_name_with_alias();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Item_def_name_compartmentContext* item_def_name_compartment();

  class SYSMLV2FILE_EXPORT ItemContext : public antlr4::ParserRuleContext {
  public:
    ItemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_ITEM();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Item_name_compartmentContext *item_name_compartment();
    Compartment_stackContext *compartment_stack();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ItemContext* item();

  class SYSMLV2FILE_EXPORT Item_name_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Item_name_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ITEM();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    Usage_name_with_aliasContext *usage_name_with_alias();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Item_name_compartmentContext* item_name_compartment();

  class SYSMLV2FILE_EXPORT Item_refContext : public antlr4::ParserRuleContext {
  public:
    Item_refContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_ITEM_REF();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Item_name_compartmentContext *item_name_compartment();
    Compartment_stackContext *compartment_stack();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Item_refContext* item_ref();

  class SYSMLV2FILE_EXPORT Items_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Items_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_ITEMS_COMPARTMENT();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Items_compartment_contentsContext *items_compartment_contents();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Items_compartmentContext* items_compartment();

  class SYSMLV2FILE_EXPORT Items_compartment_contentsContext : public antlr4::ParserRuleContext {
  public:
    Items_compartment_contentsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Items_compartment_elementContext *> items_compartment_element();
    Items_compartment_elementContext* items_compartment_element(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode* SYMBOL_STATEMENT_DELIMITER(size_t i);
    antlr4::tree::TerminalNode *GELLIPSIS();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Items_compartment_contentsContext* items_compartment_contents();

  class SYSMLV2FILE_EXPORT Items_compartment_elementContext : public antlr4::ParserRuleContext {
  public:
    Items_compartment_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    Usage_cpContext *usage_cp();
    El_prefixContext *el_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Items_compartment_elementContext* items_compartment_element();

  class SYSMLV2FILE_EXPORT Part_defContext : public antlr4::ParserRuleContext {
  public:
    Part_defContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_PART_DEF();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Part_def_name_compartmentContext *part_def_name_compartment();
    Compartment_stackContext *compartment_stack();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Part_defContext* part_def();

  class SYSMLV2FILE_EXPORT Part_def_name_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Part_def_name_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    Definition_prefixContext *definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_PART();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    Definition_name_with_aliasContext *definition_name_with_alias();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Part_def_name_compartmentContext* part_def_name_compartment();

  class SYSMLV2FILE_EXPORT PartContext : public antlr4::ParserRuleContext {
  public:
    PartContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_PART();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Part_name_compartmentContext *part_name_compartment();
    Compartment_stackContext *compartment_stack();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  PartContext* part();

  class SYSMLV2FILE_EXPORT Part_name_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Part_name_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GUILLEMET_OPEN();
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_PART();
    antlr4::tree::TerminalNode *GUILLEMET_CLOSE();
    Usage_name_with_aliasContext *usage_name_with_alias();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Part_name_compartmentContext* part_name_compartment();

  class SYSMLV2FILE_EXPORT Part_refContext : public antlr4::ParserRuleContext {
  public:
    Part_refContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_PART_REF();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Part_name_compartmentContext *part_name_compartment();
    Compartment_stackContext *compartment_stack();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    Element_idContext *element_id();
    Layout_infoContext *layout_info();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Part_refContext* part_ref();

  class SYSMLV2FILE_EXPORT Parts_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Parts_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_PARTS_COMPARTMENT();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Parts_compartment_contentsContext *parts_compartment_contents();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Parts_compartmentContext* parts_compartment();

  class SYSMLV2FILE_EXPORT Parts_compartment_contentsContext : public antlr4::ParserRuleContext {
  public:
    Parts_compartment_contentsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Parts_compartment_elementContext *> parts_compartment_element();
    Parts_compartment_elementContext* parts_compartment_element(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode* SYMBOL_STATEMENT_DELIMITER(size_t i);
    antlr4::tree::TerminalNode *GELLIPSIS();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Parts_compartment_contentsContext* parts_compartment_contents();

  class SYSMLV2FILE_EXPORT Parts_compartment_elementContext : public antlr4::ParserRuleContext {
  public:
    Parts_compartment_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    Usage_cpContext *usage_cp();
    El_prefixContext *el_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Parts_compartment_elementContext* parts_compartment_element();

  class SYSMLV2FILE_EXPORT Directed_features_compartmentContext : public antlr4::ParserRuleContext {
  public:
    Directed_features_compartmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GKEYWORD_DIRECTED_FEATURES_COMPARTMENT();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Directed_features_compartment_contentsContext *directed_features_compartment_contents();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Directed_features_compartmentContext* directed_features_compartment();

  class SYSMLV2FILE_EXPORT Directed_features_compartment_contentsContext : public antlr4::ParserRuleContext {
  public:
    Directed_features_compartment_contentsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Directed_features_compartment_elementContext *> directed_features_compartment_element();
    Directed_features_compartment_elementContext* directed_features_compartment_element(size_t i);
    antlr4::tree::TerminalNode *GELLIPSIS();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Directed_features_compartment_contentsContext* directed_features_compartment_contents();

  class SYSMLV2FILE_EXPORT Directed_features_compartment_elementContext : public antlr4::ParserRuleContext {
  public:
    Directed_features_compartment_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_directionContext *feature_direction();
    Definition_body_itemContext *definition_body_item();
    El_prefixContext *el_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Directed_features_compartment_elementContext* directed_features_compartment_element();

  class SYSMLV2FILE_EXPORT Sysml_nameContext : public antlr4::ParserRuleContext {
  public:
    Sysml_nameContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *NAME();
    antlr4::tree::TerminalNode *KEYWORD_VAR();
    antlr4::tree::TerminalNode *KEYWORD_CONST();
    antlr4::tree::TerminalNode *KEYWORD_ASSOC();
    antlr4::tree::TerminalNode *KEYWORD_BEHAVIOR();
    antlr4::tree::TerminalNode *KEYWORD_BOOL();
    antlr4::tree::TerminalNode *KEYWORD_CHAINS();
    antlr4::tree::TerminalNode *KEYWORD_CLASS();
    antlr4::tree::TerminalNode *KEYWORD_CLASSIFIER();
    antlr4::tree::TerminalNode *KEYWORD_COMPOSITE();
    antlr4::tree::TerminalNode *KEYWORD_CONJUGATE();
    antlr4::tree::TerminalNode *KEYWORD_CONJUGATES();
    antlr4::tree::TerminalNode *KEYWORD_CONJUGATION();
    antlr4::tree::TerminalNode *KEYWORD_CONNECTOR();
    antlr4::tree::TerminalNode *KEYWORD_DATATYPE();
    antlr4::tree::TerminalNode *KEYWORD_DIFFERENCES();
    antlr4::tree::TerminalNode *KEYWORD_DISJOINING();
    antlr4::tree::TerminalNode *KEYWORD_DISJOINT();
    antlr4::tree::TerminalNode *KEYWORD_EXPR();
    antlr4::tree::TerminalNode *KEYWORD_FEATURE();
    antlr4::tree::TerminalNode *KEYWORD_FEATURED();
    antlr4::tree::TerminalNode *KEYWORD_FEATURING();
    antlr4::tree::TerminalNode *KEYWORD_FUNCTION();
    antlr4::tree::TerminalNode *KEYWORD_INTERACTION();
    antlr4::tree::TerminalNode *KEYWORD_INTERSECTS();
    antlr4::tree::TerminalNode *KEYWORD_INV();
    antlr4::tree::TerminalNode *KEYWORD_INVERSE();
    antlr4::tree::TerminalNode *KEYWORD_INVERTING();
    antlr4::tree::TerminalNode *KEYWORD_MEMBER();
    antlr4::tree::TerminalNode *KEYWORD_METACLASS();
    antlr4::tree::TerminalNode *KEYWORD_MULTIPLICITY();
    antlr4::tree::TerminalNode *KEYWORD_NAMESPACE();
    antlr4::tree::TerminalNode *KEYWORD_PORTION();
    antlr4::tree::TerminalNode *KEYWORD_PREDICATE();
    antlr4::tree::TerminalNode *KEYWORD_REDEFINITION();
    antlr4::tree::TerminalNode *KEYWORD_SPECIALIZATION();
    antlr4::tree::TerminalNode *KEYWORD_STEP();
    antlr4::tree::TerminalNode *KEYWORD_STRUCT();
    antlr4::tree::TerminalNode *KEYWORD_SUBCLASSIFIER();
    antlr4::tree::TerminalNode *KEYWORD_SUBSET();
    antlr4::tree::TerminalNode *KEYWORD_SUBTYPE();
    antlr4::tree::TerminalNode *KEYWORD_TYPE();
    antlr4::tree::TerminalNode *KEYWORD_TYPED();
    antlr4::tree::TerminalNode *KEYWORD_TYPING();
    antlr4::tree::TerminalNode *KEYWORD_UNIONS();
    antlr4::tree::TerminalNode *GKEYWORD_DIAGRAM();
    antlr4::tree::TerminalNode *GKEYWORD_LAYOUT();
    antlr4::tree::TerminalNode *GKEYWORD_DEFINITION();
    antlr4::tree::TerminalNode *GKEYWORD_SUBCLASSIFICATION();
    antlr4::tree::TerminalNode *GKEYWORD_SUBSETTING();
    antlr4::tree::TerminalNode *GKEYWORD_ENUMERATION();
    antlr4::tree::TerminalNode *GKEYWORD_DEFINES();
    antlr4::tree::TerminalNode *GKEYWORD_SPECIALIZED();
    antlr4::tree::TerminalNode *GKEYWORD_SUBSETTED();
    antlr4::tree::TerminalNode *GKEYWORD_PERFORMS();
    antlr4::tree::TerminalNode *GKEYWORD_PERFORMED();
    antlr4::tree::TerminalNode *GKEYWORD_ALLOCATED();
    antlr4::tree::TerminalNode *GKEYWORD_SATISFIED();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Sysml_nameContext* sysml_name();

  class SYSMLV2FILE_EXPORT Name_or_graphical_keywordContext : public antlr4::ParserRuleContext {
  public:
    Name_or_graphical_keywordContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *NAME();
    antlr4::tree::TerminalNode *GKEYWORD_DIAGRAM();
    antlr4::tree::TerminalNode *GKEYWORD_LAYOUT();
    antlr4::tree::TerminalNode *GKEYWORD_DEFINITION();
    antlr4::tree::TerminalNode *GKEYWORD_SUBCLASSIFICATION();
    antlr4::tree::TerminalNode *GKEYWORD_SUBSETTING();
    antlr4::tree::TerminalNode *GKEYWORD_ENUMERATION();
    antlr4::tree::TerminalNode *GKEYWORD_DEFINES();
    antlr4::tree::TerminalNode *GKEYWORD_SPECIALIZED();
    antlr4::tree::TerminalNode *GKEYWORD_SUBSETTED();
    antlr4::tree::TerminalNode *GKEYWORD_PERFORMS();
    antlr4::tree::TerminalNode *GKEYWORD_PERFORMED();
    antlr4::tree::TerminalNode *GKEYWORD_ALLOCATED();
    antlr4::tree::TerminalNode *GKEYWORD_SATISFIED();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Name_or_graphical_keywordContext* name_or_graphical_keyword();

  class SYSMLV2FILE_EXPORT Connector_endContext : public antlr4::ParserRuleContext {
  public:
    Connector_endContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_reference_subsettingContext *owned_reference_subsetting();
    Owned_cross_multiplicity_memberContext *owned_cross_multiplicity_member();
    Name_or_graphical_keywordContext *name_or_graphical_keyword();
    References_operatorContext *references_operator();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Connector_endContext* connector_end();

  class SYSMLV2FILE_EXPORT Interface_endContext : public antlr4::ParserRuleContext {
  public:
    SysMLv2GraphicalParser::Name_or_graphical_keywordContext *declared_name = nullptr;
    Interface_endContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_reference_subsettingContext *owned_reference_subsetting();
    Owned_cross_multiplicity_memberContext *owned_cross_multiplicity_member();
    References_operatorContext *references_operator();
    Name_or_graphical_keywordContext *name_or_graphical_keyword();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Interface_endContext* interface_end();

  class SYSMLV2FILE_EXPORT Feature_identificationContext : public antlr4::ParserRuleContext {
  public:
    Feature_identificationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_SMALLER();
    std::vector<Name_or_graphical_keywordContext *> name_or_graphical_keyword();
    Name_or_graphical_keywordContext* name_or_graphical_keyword(size_t i);
    antlr4::tree::TerminalNode *SYMBOL_GREATER();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_identificationContext* feature_identification();

  class SYSMLV2FILE_EXPORT MetaclassContext : public antlr4::ParserRuleContext {
  public:
    MetaclassContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_METACLASS();
    Type_bodyContext *type_body();
    IdentificationContext *identification();
    Classifier_declarationContext *classifier_declaration();
    Type_prefixContext *type_prefix();
    std::vector<Name_or_graphical_keywordContext *> name_or_graphical_keyword();
    Name_or_graphical_keywordContext* name_or_graphical_keyword(size_t i);
    Specializes_operatorContext *specializes_operator();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  MetaclassContext* metaclass();

  class SYSMLV2FILE_EXPORT StartContext : public antlr4::ParserRuleContext {
  public:
    StartContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *EOF();
    std::vector<Start_elementContext *> start_element();
    Start_elementContext* start_element(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  StartContext* start();

  class SYSMLV2FILE_EXPORT IdentificationContext : public antlr4::ParserRuleContext {
  public:
    IdentificationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Sysml_nameContext *> sysml_name();
    Sysml_nameContext* sysml_name(size_t i);
    antlr4::tree::TerminalNode *SYMBOL_SMALLER();
    antlr4::tree::TerminalNode *SYMBOL_GREATER();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  IdentificationContext* identification();

  class SYSMLV2FILE_EXPORT Qualified_nameContext : public antlr4::ParserRuleContext {
  public:
    Qualified_nameContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Sysml_nameContext *> sysml_name();
    Sysml_nameContext* sysml_name(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_NAMESPACE_SUBSET();
    antlr4::tree::TerminalNode* SYMBOL_NAMESPACE_SUBSET(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Qualified_nameContext* qualified_name();

  class SYSMLV2FILE_EXPORT Start_elementContext : public antlr4::ParserRuleContext {
  public:
    Start_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Definition_elementContext *definition_element();
    Usage_elementContext *usage_element();
    Additional_optionsContext *additional_options();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Start_elementContext* start_element();

  class SYSMLV2FILE_EXPORT StartRuleContext : public antlr4::ParserRuleContext {
  public:
    StartRuleContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    StartContext *start();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  StartRuleContext* startRule();

  class SYSMLV2FILE_EXPORT Relationship_bodyContext : public antlr4::ParserRuleContext {
  public:
    Relationship_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Owned_annotationContext *owned_annotation();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Relationship_bodyContext* relationship_body();

  class SYSMLV2FILE_EXPORT DependencyContext : public antlr4::ParserRuleContext {
  public:
    DependencyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_DEPENDENCY();
    Dependency_declarationContext *dependency_declaration();
    Relationship_bodyContext *relationship_body();
    std::vector<Prefix_metadata_annotationContext *> prefix_metadata_annotation();
    Prefix_metadata_annotationContext* prefix_metadata_annotation(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  DependencyContext* dependency();

  class SYSMLV2FILE_EXPORT Dependency_declarationContext : public antlr4::ParserRuleContext {
  public:
    Dependency_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Qualified_nameContext *> qualified_name();
    Qualified_nameContext* qualified_name(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_TO();
    IdentificationContext *identification();
    antlr4::tree::TerminalNode *KEYWORD_FROM();
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Dependency_declarationContext* dependency_declaration();

  class SYSMLV2FILE_EXPORT AnnotationContext : public antlr4::ParserRuleContext {
  public:
    AnnotationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  AnnotationContext* annotation();

  class SYSMLV2FILE_EXPORT Owned_annotationContext : public antlr4::ParserRuleContext {
  public:
    Owned_annotationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Annotating_elementContext *annotating_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_annotationContext* owned_annotation();

  class SYSMLV2FILE_EXPORT Annotating_memberContext : public antlr4::ParserRuleContext {
  public:
    Annotating_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Annotating_elementContext *annotating_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Annotating_memberContext* annotating_member();

  class SYSMLV2FILE_EXPORT Annotating_elementContext : public antlr4::ParserRuleContext {
  public:
    Annotating_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    CommentContext *comment();
    DocumentationContext *documentation();
    Textual_representationContext *textual_representation();
    Metadata_usageContext *metadata_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Annotating_elementContext* annotating_element();

  class SYSMLV2FILE_EXPORT CommentContext : public antlr4::ParserRuleContext {
  public:
    CommentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *REGULAR_COMMENT();
    antlr4::tree::TerminalNode *KEYWORD_COMMENT();
    IdentificationContext *identification();
    antlr4::tree::TerminalNode *KEYWORD_LOCALE();
    antlr4::tree::TerminalNode *STRING_VALUE();
    antlr4::tree::TerminalNode *KEYWORD_ABOUT();
    std::vector<AnnotationContext *> annotation();
    AnnotationContext* annotation(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  CommentContext* comment();

  class SYSMLV2FILE_EXPORT DocumentationContext : public antlr4::ParserRuleContext {
  public:
    DocumentationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_DOC();
    antlr4::tree::TerminalNode *REGULAR_COMMENT();
    IdentificationContext *identification();
    antlr4::tree::TerminalNode *KEYWORD_LOCALE();
    antlr4::tree::TerminalNode *STRING_VALUE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  DocumentationContext* documentation();

  class SYSMLV2FILE_EXPORT Textual_representationContext : public antlr4::ParserRuleContext {
  public:
    Textual_representationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_LANGUAGE();
    antlr4::tree::TerminalNode *STRING_VALUE();
    antlr4::tree::TerminalNode *REGULAR_COMMENT();
    antlr4::tree::TerminalNode *KEYWORD_REP();
    IdentificationContext *identification();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Textual_representationContext* textual_representation();

  class SYSMLV2FILE_EXPORT Root_namespaceContext : public antlr4::ParserRuleContext {
  public:
    Root_namespaceContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Package_body_elementContext *> package_body_element();
    Package_body_elementContext* package_body_element(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Root_namespaceContext* root_namespace();

  class SYSMLV2FILE_EXPORT PackageContext : public antlr4::ParserRuleContext {
  public:
    PackageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Package_declarationContext *package_declaration();
    Package_bodyContext *package_body();
    std::vector<Prefix_metadata_memberContext *> prefix_metadata_member();
    Prefix_metadata_memberContext* prefix_metadata_member(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  PackageContext* package();

  class SYSMLV2FILE_EXPORT Package_bodyContext : public antlr4::ParserRuleContext {
  public:
    Package_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    std::vector<Package_body_elementContext *> package_body_element();
    Package_body_elementContext* package_body_element(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Package_bodyContext* package_body();

  class SYSMLV2FILE_EXPORT Package_body_elementContext : public antlr4::ParserRuleContext {
  public:
    Package_body_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Package_memberContext *package_member();
    Element_filter_memberContext *element_filter_member();
    Alias_memberContext *alias_member();
    Namespace_importContext *namespace_import();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Package_body_elementContext* package_body_element();

  class SYSMLV2FILE_EXPORT Package_memberContext : public antlr4::ParserRuleContext {
  public:
    Package_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Usage_elementContext *usage_element();
    Definition_elementContext *definition_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Package_memberContext* package_member();

  class SYSMLV2FILE_EXPORT Alias_memberContext : public antlr4::ParserRuleContext {
  public:
    Alias_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ALIAS();
    antlr4::tree::TerminalNode *KEYWORD_FOR();
    Qualified_nameContext *qualified_name();
    Relationship_bodyContext *relationship_body();
    antlr4::tree::TerminalNode *SYMBOL_SMALLER();
    std::vector<Sysml_nameContext *> sysml_name();
    Sysml_nameContext* sysml_name(size_t i);
    antlr4::tree::TerminalNode *SYMBOL_GREATER();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Alias_memberContext* alias_member();

  class SYSMLV2FILE_EXPORT Definition_elementContext : public antlr4::ParserRuleContext {
  public:
    Definition_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Annotating_elementContext *annotating_element();
    Attribute_definitionContext *attribute_definition();
    Enumeration_definitionContext *enumeration_definition();
    Occurrence_definitionContext *occurrence_definition();
    Individual_definitionContext *individual_definition();
    Item_definitionContext *item_definition();
    Part_definitionContext *part_definition();
    Connection_definitionContext *connection_definition();
    Flow_definitionContext *flow_definition();
    Interface_definitionContext *interface_definition();
    Port_definitionContext *port_definition();
    Allocation_definitionContext *allocation_definition();
    Action_definitionContext *action_definition();
    Calculation_definitionContext *calculation_definition();
    State_definitionContext *state_definition();
    Constraint_definitionContext *constraint_definition();
    Requirement_definitionContext *requirement_definition();
    Concern_definitionContext *concern_definition();
    Case_definitionContext *case_definition();
    Analysis_case_definitionContext *analysis_case_definition();
    Verification_case_definitionContext *verification_case_definition();
    Use_case_definitionContext *use_case_definition();
    View_definitionContext *view_definition();
    Viewpoint_definitionContext *viewpoint_definition();
    Rendering_definitionContext *rendering_definition();
    Metadata_definitionContext *metadata_definition();
    Extended_definitionContext *extended_definition();
    Non_feature_elementContext *non_feature_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Definition_elementContext* definition_element();

  class SYSMLV2FILE_EXPORT Usage_elementContext : public antlr4::ParserRuleContext {
  public:
    Usage_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Non_occurrence_usage_elementContext *non_occurrence_usage_element();
    Occurrence_usage_elementContext *occurrence_usage_element();
    Feature_elementContext *feature_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Usage_elementContext* usage_element();

  class SYSMLV2FILE_EXPORT Basic_definition_prefixContext : public antlr4::ParserRuleContext {
  public:
    Basic_definition_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_ABSTRACT();
    antlr4::tree::TerminalNode *KEYWORD_VARIATION();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Basic_definition_prefixContext* basic_definition_prefix();

  class SYSMLV2FILE_EXPORT Definition_extension_keywordContext : public antlr4::ParserRuleContext {
  public:
    Definition_extension_keywordContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Prefix_metadata_memberContext *prefix_metadata_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Definition_extension_keywordContext* definition_extension_keyword();

  class SYSMLV2FILE_EXPORT Definition_prefixContext : public antlr4::ParserRuleContext {
  public:
    Definition_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Basic_definition_prefixContext *basic_definition_prefix();
    std::vector<Definition_extension_keywordContext *> definition_extension_keyword();
    Definition_extension_keywordContext* definition_extension_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Definition_prefixContext* definition_prefix();

  class SYSMLV2FILE_EXPORT DefinitionContext : public antlr4::ParserRuleContext {
  public:
    DefinitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Definition_declarationContext *definition_declaration();
    Definition_bodyContext *definition_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  DefinitionContext* definition();

  class SYSMLV2FILE_EXPORT Definition_declarationContext : public antlr4::ParserRuleContext {
  public:
    Definition_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    IdentificationContext *identification();
    Subsclassification_partContext *subsclassification_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Definition_declarationContext* definition_declaration();

  class SYSMLV2FILE_EXPORT Definition_bodyContext : public antlr4::ParserRuleContext {
  public:
    Definition_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    std::vector<Definition_body_itemContext *> definition_body_item();
    Definition_body_itemContext* definition_body_item(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Definition_bodyContext* definition_body();

  class SYSMLV2FILE_EXPORT Definition_body_itemContext : public antlr4::ParserRuleContext {
  public:
    Definition_body_itemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Definition_memberContext *definition_member();
    Variant_usage_memberContext *variant_usage_member();
    Non_occurrence_usage_memberContext *non_occurrence_usage_member();
    Occurrence_usage_memberContext *occurrence_usage_member();
    Source_succession_memberContext *source_succession_member();
    Alias_memberContext *alias_member();
    Namespace_importContext *namespace_import();
    Kerml_feature_memberContext *kerml_feature_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Definition_body_itemContext* definition_body_item();

  class SYSMLV2FILE_EXPORT Definition_memberContext : public antlr4::ParserRuleContext {
  public:
    Definition_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Definition_elementContext *definition_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Definition_memberContext* definition_member();

  class SYSMLV2FILE_EXPORT Variant_usage_memberContext : public antlr4::ParserRuleContext {
  public:
    Variant_usage_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    antlr4::tree::TerminalNode *KEYWORD_VARIANT();
    Variant_usage_elementContext *variant_usage_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Variant_usage_memberContext* variant_usage_member();

  class SYSMLV2FILE_EXPORT Non_occurrence_usage_memberContext : public antlr4::ParserRuleContext {
  public:
    Non_occurrence_usage_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Non_occurrence_usage_elementContext *non_occurrence_usage_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Non_occurrence_usage_memberContext* non_occurrence_usage_member();

  class SYSMLV2FILE_EXPORT Occurrence_usage_memberContext : public antlr4::ParserRuleContext {
  public:
    Occurrence_usage_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Occurrence_usage_elementContext *occurrence_usage_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Occurrence_usage_memberContext* occurrence_usage_member();

  class SYSMLV2FILE_EXPORT Kerml_feature_memberContext : public antlr4::ParserRuleContext {
  public:
    Kerml_feature_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Kerml_explicit_featureContext *kerml_explicit_feature();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Kerml_feature_memberContext* kerml_feature_member();

  class SYSMLV2FILE_EXPORT Kerml_explicit_featureContext : public antlr4::ParserRuleContext {
  public:
    Kerml_explicit_featureContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_prefixContext *feature_prefix();
    antlr4::tree::TerminalNode *KEYWORD_FEATURE();
    Type_bodyContext *type_body();
    Feature_declarationContext *feature_declaration();
    Value_partContext *value_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Kerml_explicit_featureContext* kerml_explicit_feature();

  class SYSMLV2FILE_EXPORT Structure_usage_memberContext : public antlr4::ParserRuleContext {
  public:
    Structure_usage_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Structure_usage_elementContext *structure_usage_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Structure_usage_memberContext* structure_usage_member();

  class SYSMLV2FILE_EXPORT Behavior_usage_memberContext : public antlr4::ParserRuleContext {
  public:
    Behavior_usage_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Behavior_usage_elementContext *behavior_usage_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Behavior_usage_memberContext* behavior_usage_member();

  class SYSMLV2FILE_EXPORT Feature_directionContext : public antlr4::ParserRuleContext {
  public:
    Feature_directionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_IN();
    antlr4::tree::TerminalNode *KEYWORD_OUT();
    antlr4::tree::TerminalNode *KEYWORD_INOUT();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_directionContext* feature_direction();

  class SYSMLV2FILE_EXPORT Ref_prefixContext : public antlr4::ParserRuleContext {
  public:
    Ref_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_directionContext *feature_direction();
    antlr4::tree::TerminalNode *KEYWORD_DERIVED();
    antlr4::tree::TerminalNode *KEYWORD_CONSTANT();
    antlr4::tree::TerminalNode *KEYWORD_ABSTRACT();
    antlr4::tree::TerminalNode *KEYWORD_VARIATION();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Ref_prefixContext* ref_prefix();

  class SYSMLV2FILE_EXPORT Basic_usage_prefixContext : public antlr4::ParserRuleContext {
  public:
    Basic_usage_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Ref_prefixContext *ref_prefix();
    antlr4::tree::TerminalNode *KEYWORD_REF();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Basic_usage_prefixContext* basic_usage_prefix();

  class SYSMLV2FILE_EXPORT End_usage_prefixContext : public antlr4::ParserRuleContext {
  public:
    End_usage_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_END();
    Owned_cross_feature_memberContext *owned_cross_feature_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  End_usage_prefixContext* end_usage_prefix();

  class SYSMLV2FILE_EXPORT Owned_cross_feature_memberContext : public antlr4::ParserRuleContext {
  public:
    Owned_cross_feature_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_cross_featureContext *owned_cross_feature();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_cross_feature_memberContext* owned_cross_feature_member();

  class SYSMLV2FILE_EXPORT Owned_cross_featureContext : public antlr4::ParserRuleContext {
  public:
    Owned_cross_featureContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Basic_usage_prefixContext *basic_usage_prefix();
    Usage_declarationContext *usage_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_cross_featureContext* owned_cross_feature();

  class SYSMLV2FILE_EXPORT Usage_extention_keywordContext : public antlr4::ParserRuleContext {
  public:
    Usage_extention_keywordContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Prefix_metadata_memberContext *prefix_metadata_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Usage_extention_keywordContext* usage_extention_keyword();

  class SYSMLV2FILE_EXPORT Unextended_usage_prefixContext : public antlr4::ParserRuleContext {
  public:
    Unextended_usage_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    End_usage_prefixContext *end_usage_prefix();
    Basic_usage_prefixContext *basic_usage_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Unextended_usage_prefixContext* unextended_usage_prefix();

  class SYSMLV2FILE_EXPORT Usage_prefixContext : public antlr4::ParserRuleContext {
  public:
    Usage_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Unextended_usage_prefixContext *unextended_usage_prefix();
    std::vector<Usage_extention_keywordContext *> usage_extention_keyword();
    Usage_extention_keywordContext* usage_extention_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Usage_prefixContext* usage_prefix();

  class SYSMLV2FILE_EXPORT UsageContext : public antlr4::ParserRuleContext {
  public:
    UsageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_declarationContext *usage_declaration();
    Usage_completionContext *usage_completion();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  UsageContext* usage();

  class SYSMLV2FILE_EXPORT Usage_declarationContext : public antlr4::ParserRuleContext {
  public:
    Usage_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    IdentificationContext *identification();
    Feature_specialization_partContext *feature_specialization_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Usage_declarationContext* usage_declaration();

  class SYSMLV2FILE_EXPORT Usage_completionContext : public antlr4::ParserRuleContext {
  public:
    Usage_completionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_bodyContext *usage_body();
    Value_partContext *value_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Usage_completionContext* usage_completion();

  class SYSMLV2FILE_EXPORT Usage_bodyContext : public antlr4::ParserRuleContext {
  public:
    Usage_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Definition_bodyContext *definition_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Usage_bodyContext* usage_body();

  class SYSMLV2FILE_EXPORT Default_reference_usageContext : public antlr4::ParserRuleContext {
  public:
    Default_reference_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Ref_prefixContext *ref_prefix();
    UsageContext *usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Default_reference_usageContext* default_reference_usage();

  class SYSMLV2FILE_EXPORT Reference_usageContext : public antlr4::ParserRuleContext {
  public:
    Reference_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_REF();
    UsageContext *usage();
    End_usage_prefixContext *end_usage_prefix();
    Ref_prefixContext *ref_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Reference_usageContext* reference_usage();

  class SYSMLV2FILE_EXPORT Variant_referenceContext : public antlr4::ParserRuleContext {
  public:
    Variant_referenceContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_reference_subsettingContext *owned_reference_subsetting();
    Usage_bodyContext *usage_body();
    std::vector<Feature_specializationContext *> feature_specialization();
    Feature_specializationContext* feature_specialization(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Variant_referenceContext* variant_reference();

  class SYSMLV2FILE_EXPORT Redefinition_usage_elementContext : public antlr4::ParserRuleContext {
  public:
    Redefinition_usage_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Redefinition_usageContext *redefinition_usage();
    Usage_prefixContext *usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ATTRIBUTE();
    antlr4::tree::TerminalNode *KEYWORD_PART();
    antlr4::tree::TerminalNode *KEYWORD_ITEM();
    antlr4::tree::TerminalNode *KEYWORD_PORT();
    antlr4::tree::TerminalNode *KEYWORD_ACTION();
    antlr4::tree::TerminalNode *KEYWORD_CALC();
    antlr4::tree::TerminalNode *KEYWORD_CONSTRAINT();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Redefinition_usage_elementContext* redefinition_usage_element();

  class SYSMLV2FILE_EXPORT Redefinition_usageContext : public antlr4::ParserRuleContext {
  public:
    Redefinition_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Redefines_operatorContext *redefines_operator();
    std::vector<Qualified_nameContext *> qualified_name();
    Qualified_nameContext* qualified_name(size_t i);
    Usage_bodyContext *usage_body();
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);
    Feature_specialization_partContext *feature_specialization_part();
    Value_partContext *value_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Redefinition_usageContext* redefinition_usage();

  class SYSMLV2FILE_EXPORT Non_occurrence_usage_elementContext : public antlr4::ParserRuleContext {
  public:
    Non_occurrence_usage_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Default_reference_usageContext *default_reference_usage();
    Reference_usageContext *reference_usage();
    Attribute_usageContext *attribute_usage();
    Redefinition_usage_elementContext *redefinition_usage_element();
    Enumeration_usageContext *enumeration_usage();
    Binding_connector_as_usageContext *binding_connector_as_usage();
    Succession_as_usageContext *succession_as_usage();
    Extended_usageContext *extended_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Non_occurrence_usage_elementContext* non_occurrence_usage_element();

  class SYSMLV2FILE_EXPORT Occurrence_usage_elementContext : public antlr4::ParserRuleContext {
  public:
    Occurrence_usage_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Structure_usage_elementContext *structure_usage_element();
    Behavior_usage_elementContext *behavior_usage_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Occurrence_usage_elementContext* occurrence_usage_element();

  class SYSMLV2FILE_EXPORT Structure_usage_elementContext : public antlr4::ParserRuleContext {
  public:
    Structure_usage_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usageContext *occurrence_usage();
    Individual_usageContext *individual_usage();
    Portion_usageContext *portion_usage();
    Event_occurrence_usageContext *event_occurrence_usage();
    Item_usageContext *item_usage();
    Part_usageContext *part_usage();
    View_usageContext *view_usage();
    Rendering_usageContext *rendering_usage();
    Port_usageContext *port_usage();
    Connection_usageContext *connection_usage();
    Interface_usageContext *interface_usage();
    Allocation_usageContext *allocation_usage();
    MessageContext *message();
    Flow_usageContext *flow_usage();
    Succession_flow_usageContext *succession_flow_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Structure_usage_elementContext* structure_usage_element();

  class SYSMLV2FILE_EXPORT Behavior_usage_elementContext : public antlr4::ParserRuleContext {
  public:
    Behavior_usage_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Action_usageContext *action_usage();
    Calculation_usageContext *calculation_usage();
    State_usageContext *state_usage();
    Constraint_usageContext *constraint_usage();
    Requirement_usageContext *requirement_usage();
    Concern_usageContext *concern_usage();
    Case_usageContext *case_usage();
    Analysis_case_usageContext *analysis_case_usage();
    Verification_case_usageContext *verification_case_usage();
    Use_case_usageContext *use_case_usage();
    Viewpoint_usageContext *viewpoint_usage();
    Perform_action_usageContext *perform_action_usage();
    Exhibit_state_usageContext *exhibit_state_usage();
    Include_use_case_usageContext *include_use_case_usage();
    Assert_constriant_usageContext *assert_constriant_usage();
    Satisfy_requirement_usageContext *satisfy_requirement_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Behavior_usage_elementContext* behavior_usage_element();

  class SYSMLV2FILE_EXPORT Variant_usage_elementContext : public antlr4::ParserRuleContext {
  public:
    Variant_usage_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Variant_referenceContext *variant_reference();
    Reference_usageContext *reference_usage();
    Attribute_usageContext *attribute_usage();
    Binding_connector_as_usageContext *binding_connector_as_usage();
    Succession_as_usageContext *succession_as_usage();
    Occurrence_usageContext *occurrence_usage();
    Individual_usageContext *individual_usage();
    Portion_usageContext *portion_usage();
    Event_occurrence_usageContext *event_occurrence_usage();
    Item_usageContext *item_usage();
    Part_usageContext *part_usage();
    View_usageContext *view_usage();
    Rendering_usageContext *rendering_usage();
    Port_usageContext *port_usage();
    Connection_usageContext *connection_usage();
    Interface_usageContext *interface_usage();
    Allocation_usageContext *allocation_usage();
    MessageContext *message();
    Flow_usageContext *flow_usage();
    Succession_flow_usageContext *succession_flow_usage();
    Behavior_usage_elementContext *behavior_usage_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Variant_usage_elementContext* variant_usage_element();

  class SYSMLV2FILE_EXPORT Subsclassification_partContext : public antlr4::ParserRuleContext {
  public:
    Subsclassification_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Specializes_operatorContext *specializes_operator();
    std::vector<Owned_subclassificationContext *> owned_subclassification();
    Owned_subclassificationContext* owned_subclassification(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Subsclassification_partContext* subsclassification_part();

  class SYSMLV2FILE_EXPORT Multiplicity_partContext : public antlr4::ParserRuleContext {
  public:
    Multiplicity_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_multiplicityContext *owned_multiplicity();
    antlr4::tree::TerminalNode *KEYWORD_ORDERED();
    antlr4::tree::TerminalNode *KEYWORD_NONUNIQUE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Multiplicity_partContext* multiplicity_part();

  class SYSMLV2FILE_EXPORT Owned_multiplicityContext : public antlr4::ParserRuleContext {
  public:
    Owned_multiplicityContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Multiplicity_rangeContext *multiplicity_range();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_multiplicityContext* owned_multiplicity();

  class SYSMLV2FILE_EXPORT Multiplicity_rangeContext : public antlr4::ParserRuleContext {
  public:
    Multiplicity_rangeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_SQUARE_BRACKET_OPEN();
    std::vector<Multiplicity_expression_memberContext *> multiplicity_expression_member();
    Multiplicity_expression_memberContext* multiplicity_expression_member(size_t i);
    antlr4::tree::TerminalNode *SYMBOL_SQUARE_BRACKET_CLOSE();
    antlr4::tree::TerminalNode *SYMBOL_DDOT();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Multiplicity_rangeContext* multiplicity_range();

  class SYSMLV2FILE_EXPORT Attribute_definitionContext : public antlr4::ParserRuleContext {
  public:
    Attribute_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Definition_prefixContext *definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ATTRIBUTE();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    DefinitionContext *definition();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Attribute_definitionContext* attribute_definition();

  class SYSMLV2FILE_EXPORT Attribute_usageContext : public antlr4::ParserRuleContext {
  public:
    Attribute_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_prefixContext *usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ATTRIBUTE();
    UsageContext *usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Attribute_usageContext* attribute_usage();

  class SYSMLV2FILE_EXPORT Enumeration_definitionContext : public antlr4::ParserRuleContext {
  public:
    Enumeration_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_ENUM();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    Definition_declarationContext *definition_declaration();
    Enumeration_bodyContext *enumeration_body();
    std::vector<Definition_extension_keywordContext *> definition_extension_keyword();
    Definition_extension_keywordContext* definition_extension_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Enumeration_definitionContext* enumeration_definition();

  class SYSMLV2FILE_EXPORT Enumeration_bodyContext : public antlr4::ParserRuleContext {
  public:
    Enumeration_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    std::vector<Annotating_memberContext *> annotating_member();
    Annotating_memberContext* annotating_member(size_t i);
    std::vector<Enumeration_usage_memberContext *> enumeration_usage_member();
    Enumeration_usage_memberContext* enumeration_usage_member(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Enumeration_bodyContext* enumeration_body();

  class SYSMLV2FILE_EXPORT Enumeration_usage_memberContext : public antlr4::ParserRuleContext {
  public:
    Enumeration_usage_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Enumerated_valueContext *enumerated_value();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Enumeration_usage_memberContext* enumeration_usage_member();

  class SYSMLV2FILE_EXPORT Enumerated_valueContext : public antlr4::ParserRuleContext {
  public:
    Enumerated_valueContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    UsageContext *usage();
    antlr4::tree::TerminalNode *KEYWORD_ENUM();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Enumerated_valueContext* enumerated_value();

  class SYSMLV2FILE_EXPORT Enumeration_usageContext : public antlr4::ParserRuleContext {
  public:
    Enumeration_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_prefixContext *usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ENUM();
    UsageContext *usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Enumeration_usageContext* enumeration_usage();

  class SYSMLV2FILE_EXPORT Occurrence_definition_prefixContext : public antlr4::ParserRuleContext {
  public:
    Occurrence_definition_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Basic_definition_prefixContext *basic_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_INDIVIDUAL();
    std::vector<Definition_extension_keywordContext *> definition_extension_keyword();
    Definition_extension_keywordContext* definition_extension_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Occurrence_definition_prefixContext* occurrence_definition_prefix();

  class SYSMLV2FILE_EXPORT Occurrence_definitionContext : public antlr4::ParserRuleContext {
  public:
    Occurrence_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_OCCURRENCE();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    DefinitionContext *definition();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Occurrence_definitionContext* occurrence_definition();

  class SYSMLV2FILE_EXPORT Individual_definitionContext : public antlr4::ParserRuleContext {
  public:
    Individual_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_INDIVIDUAL();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    DefinitionContext *definition();
    Basic_definition_prefixContext *basic_definition_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Individual_definitionContext* individual_definition();

  class SYSMLV2FILE_EXPORT Occurrence_usage_prefixContext : public antlr4::ParserRuleContext {
  public:
    Occurrence_usage_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    End_usage_prefixContext *end_usage_prefix();
    Basic_usage_prefixContext *basic_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_INDIVIDUAL();
    Portion_kindContext *portion_kind();
    std::vector<Usage_extention_keywordContext *> usage_extention_keyword();
    Usage_extention_keywordContext* usage_extention_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Occurrence_usage_prefixContext* occurrence_usage_prefix();

  class SYSMLV2FILE_EXPORT Occurrence_usageContext : public antlr4::ParserRuleContext {
  public:
    Occurrence_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_OCCURRENCE();
    UsageContext *usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Occurrence_usageContext* occurrence_usage();

  class SYSMLV2FILE_EXPORT Individual_usageContext : public antlr4::ParserRuleContext {
  public:
    Individual_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Basic_usage_prefixContext *basic_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_INDIVIDUAL();
    UsageContext *usage();
    Portion_kindContext *portion_kind();
    std::vector<Usage_extention_keywordContext *> usage_extention_keyword();
    Usage_extention_keywordContext* usage_extention_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Individual_usageContext* individual_usage();

  class SYSMLV2FILE_EXPORT Portion_usageContext : public antlr4::ParserRuleContext {
  public:
    Portion_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Basic_usage_prefixContext *basic_usage_prefix();
    Portion_kindContext *portion_kind();
    UsageContext *usage();
    antlr4::tree::TerminalNode *KEYWORD_INDIVIDUAL();
    std::vector<Usage_extention_keywordContext *> usage_extention_keyword();
    Usage_extention_keywordContext* usage_extention_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Portion_usageContext* portion_usage();

  class SYSMLV2FILE_EXPORT Portion_kindContext : public antlr4::ParserRuleContext {
  public:
    Portion_kindContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_SNAPSHOT();
    antlr4::tree::TerminalNode *KEYWORD_TIMESLICE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Portion_kindContext* portion_kind();

  class SYSMLV2FILE_EXPORT Event_occurrence_usageContext : public antlr4::ParserRuleContext {
  public:
    Event_occurrence_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_EVENT();
    Usage_completionContext *usage_completion();
    Owned_reference_subsettingContext *owned_reference_subsetting();
    antlr4::tree::TerminalNode *KEYWORD_OCCURRENCE();
    Usage_declarationContext *usage_declaration();
    Feature_specialization_partContext *feature_specialization_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Event_occurrence_usageContext* event_occurrence_usage();

  class SYSMLV2FILE_EXPORT Source_succession_memberContext : public antlr4::ParserRuleContext {
  public:
    Source_succession_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_THEN();
    Source_successionContext *source_succession();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Source_succession_memberContext* source_succession_member();

  class SYSMLV2FILE_EXPORT Source_successionContext : public antlr4::ParserRuleContext {
  public:
    Source_successionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Source_end_memberContext *source_end_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Source_successionContext* source_succession();

  class SYSMLV2FILE_EXPORT Source_end_memberContext : public antlr4::ParserRuleContext {
  public:
    Source_end_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Source_endContext *source_end();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Source_end_memberContext* source_end_member();

  class SYSMLV2FILE_EXPORT Source_endContext : public antlr4::ParserRuleContext {
  public:
    Source_endContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_multiplicityContext *owned_multiplicity();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Source_endContext* source_end();

  class SYSMLV2FILE_EXPORT Item_definitionContext : public antlr4::ParserRuleContext {
  public:
    Item_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ITEM();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    DefinitionContext *definition();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Item_definitionContext* item_definition();

  class SYSMLV2FILE_EXPORT Item_usageContext : public antlr4::ParserRuleContext {
  public:
    Item_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ITEM();
    UsageContext *usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Item_usageContext* item_usage();

  class SYSMLV2FILE_EXPORT Part_definitionContext : public antlr4::ParserRuleContext {
  public:
    Part_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_PART();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    DefinitionContext *definition();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Part_definitionContext* part_definition();

  class SYSMLV2FILE_EXPORT Part_usageContext : public antlr4::ParserRuleContext {
  public:
    Part_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_PART();
    UsageContext *usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Part_usageContext* part_usage();

  class SYSMLV2FILE_EXPORT Port_definitionContext : public antlr4::ParserRuleContext {
  public:
    Port_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Definition_prefixContext *definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_PORT();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    DefinitionContext *definition();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Port_definitionContext* port_definition();

  class SYSMLV2FILE_EXPORT Port_usageContext : public antlr4::ParserRuleContext {
  public:
    Port_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_PORT();
    UsageContext *usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Port_usageContext* port_usage();

  class SYSMLV2FILE_EXPORT Conjungated_port_typingContext : public antlr4::ParserRuleContext {
  public:
    Conjungated_port_typingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_CONJUGATES();
    Qualified_nameContext *qualified_name();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Conjungated_port_typingContext* conjungated_port_typing();

  class SYSMLV2FILE_EXPORT Feature_typing_targetContext : public antlr4::ParserRuleContext {
  public:
    Feature_typing_targetContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_feature_typingContext *owned_feature_typing();
    Conjungated_port_typingContext *conjungated_port_typing();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_typing_targetContext* feature_typing_target();

  class SYSMLV2FILE_EXPORT TypingsContext : public antlr4::ParserRuleContext {
  public:
    TypingsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Typed_byContext *typed_by();
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);
    std::vector<Feature_typing_targetContext *> feature_typing_target();
    Feature_typing_targetContext* feature_typing_target(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  TypingsContext* typings();

  class SYSMLV2FILE_EXPORT Typed_byContext : public antlr4::ParserRuleContext {
  public:
    Typed_byContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Typed_by_operatorContext *typed_by_operator();
    Feature_typing_targetContext *feature_typing_target();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Typed_byContext* typed_by();

  class SYSMLV2FILE_EXPORT Connection_definitionContext : public antlr4::ParserRuleContext {
  public:
    Connection_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_CONNECTION();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    DefinitionContext *definition();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Connection_definitionContext* connection_definition();

  class SYSMLV2FILE_EXPORT Connection_usageContext : public antlr4::ParserRuleContext {
  public:
    Connection_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    Usage_bodyContext *usage_body();
    antlr4::tree::TerminalNode *KEYWORD_CONNECTION();
    Usage_declarationContext *usage_declaration();
    antlr4::tree::TerminalNode *KEYWORD_CONNECT();
    Connector_partContext *connector_part();
    Value_partContext *value_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Connection_usageContext* connection_usage();

  class SYSMLV2FILE_EXPORT Connector_partContext : public antlr4::ParserRuleContext {
  public:
    Connector_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Binary_connector_partContext *binary_connector_part();
    Nary_connector_partContext *nary_connector_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Connector_partContext* connector_part();

  class SYSMLV2FILE_EXPORT Binary_connector_partContext : public antlr4::ParserRuleContext {
  public:
    Binary_connector_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Connector_end_memberContext *> connector_end_member();
    Connector_end_memberContext* connector_end_member(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_TO();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Binary_connector_partContext* binary_connector_part();

  class SYSMLV2FILE_EXPORT Nary_connector_partContext : public antlr4::ParserRuleContext {
  public:
    Nary_connector_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_OPEN();
    std::vector<Connector_end_memberContext *> connector_end_member();
    Connector_end_memberContext* connector_end_member(size_t i);
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_CLOSE();
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Nary_connector_partContext* nary_connector_part();

  class SYSMLV2FILE_EXPORT Connector_end_memberContext : public antlr4::ParserRuleContext {
  public:
    Connector_end_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Connector_endContext *connector_end();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Connector_end_memberContext* connector_end_member();

  class SYSMLV2FILE_EXPORT Connecotr_endContext : public antlr4::ParserRuleContext {
  public:
    antlr4::Token *declared_name = nullptr;
    Connecotr_endContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_reference_subsettingContext *owned_reference_subsetting();
    Owned_cross_multiplicity_memberContext *owned_cross_multiplicity_member();
    References_operatorContext *references_operator();
    antlr4::tree::TerminalNode *NAME();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Connecotr_endContext* connecotr_end();

  class SYSMLV2FILE_EXPORT Owned_cross_multiplicity_memberContext : public antlr4::ParserRuleContext {
  public:
    Owned_cross_multiplicity_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_cross_multiplicityContext *owned_cross_multiplicity();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_cross_multiplicity_memberContext* owned_cross_multiplicity_member();

  class SYSMLV2FILE_EXPORT Owned_cross_multiplicityContext : public antlr4::ParserRuleContext {
  public:
    Owned_cross_multiplicityContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_multiplicityContext *owned_multiplicity();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_cross_multiplicityContext* owned_cross_multiplicity();

  class SYSMLV2FILE_EXPORT Binding_connector_as_usageContext : public antlr4::ParserRuleContext {
  public:
    Binding_connector_as_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_prefixContext *usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_BIND();
    Connector_end_memberContext *connector_end_member();
    Binding_end_usage_memberContext *binding_end_usage_member();
    antlr4::tree::TerminalNode *KEYWORD_BINDING();
    Usage_declarationContext *usage_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Binding_connector_as_usageContext* binding_connector_as_usage();

  class SYSMLV2FILE_EXPORT Binding_end_usage_memberContext : public antlr4::ParserRuleContext {
  public:
    Binding_end_usage_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_ASSIGN();
    Connector_end_memberContext *connector_end_member();
    Usage_bodyContext *usage_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Binding_end_usage_memberContext* binding_end_usage_member();

  class SYSMLV2FILE_EXPORT Succession_as_usageContext : public antlr4::ParserRuleContext {
  public:
    Succession_as_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_prefixContext *usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_FIRST();
    std::vector<Connector_end_memberContext *> connector_end_member();
    Connector_end_memberContext* connector_end_member(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_THEN();
    Usage_bodyContext *usage_body();
    antlr4::tree::TerminalNode *KEYWORD_SUCCESSION();
    Usage_declarationContext *usage_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Succession_as_usageContext* succession_as_usage();

  class SYSMLV2FILE_EXPORT Interface_definitionContext : public antlr4::ParserRuleContext {
  public:
    Interface_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_INTERFACE();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    Definition_declarationContext *definition_declaration();
    Interface_bodyContext *interface_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Interface_definitionContext* interface_definition();

  class SYSMLV2FILE_EXPORT Interface_bodyContext : public antlr4::ParserRuleContext {
  public:
    Interface_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    std::vector<Interface_body_itemContext *> interface_body_item();
    Interface_body_itemContext* interface_body_item(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Interface_bodyContext* interface_body();

  class SYSMLV2FILE_EXPORT Interface_body_itemContext : public antlr4::ParserRuleContext {
  public:
    Interface_body_itemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Definition_memberContext *definition_member();
    Variant_usage_memberContext *variant_usage_member();
    Interface_non_occurrence_usage_memberContext *interface_non_occurrence_usage_member();
    Source_succession_memberContext *source_succession_member();
    Interface_occurrence_usage_memberContext *interface_occurrence_usage_member();
    Alias_memberContext *alias_member();
    Namespace_importContext *namespace_import();
    Kerml_feature_memberContext *kerml_feature_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Interface_body_itemContext* interface_body_item();

  class SYSMLV2FILE_EXPORT Interface_non_occurrence_usage_memberContext : public antlr4::ParserRuleContext {
  public:
    Interface_non_occurrence_usage_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Interface_non_occurrence_usage_elementContext *interface_non_occurrence_usage_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Interface_non_occurrence_usage_memberContext* interface_non_occurrence_usage_member();

  class SYSMLV2FILE_EXPORT Interface_non_occurrence_usage_elementContext : public antlr4::ParserRuleContext {
  public:
    Interface_non_occurrence_usage_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Reference_usageContext *reference_usage();
    Attribute_usageContext *attribute_usage();
    Enumeration_usageContext *enumeration_usage();
    Binding_connector_as_usageContext *binding_connector_as_usage();
    Succession_as_usageContext *succession_as_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Interface_non_occurrence_usage_elementContext* interface_non_occurrence_usage_element();

  class SYSMLV2FILE_EXPORT Interface_occurrence_usage_memberContext : public antlr4::ParserRuleContext {
  public:
    Interface_occurrence_usage_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Interface_occurrence_usage_elementContext *interface_occurrence_usage_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Interface_occurrence_usage_memberContext* interface_occurrence_usage_member();

  class SYSMLV2FILE_EXPORT Interface_occurrence_usage_elementContext : public antlr4::ParserRuleContext {
  public:
    Interface_occurrence_usage_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Default_interface_endContext *default_interface_end();
    Structure_usage_elementContext *structure_usage_element();
    Behavior_usage_elementContext *behavior_usage_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Interface_occurrence_usage_elementContext* interface_occurrence_usage_element();

  class SYSMLV2FILE_EXPORT Default_interface_endContext : public antlr4::ParserRuleContext {
  public:
    Default_interface_endContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_END();
    UsageContext *usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Default_interface_endContext* default_interface_end();

  class SYSMLV2FILE_EXPORT Interface_usageContext : public antlr4::ParserRuleContext {
  public:
    Interface_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_INTERFACE();
    Interface_usage_declarationContext *interface_usage_declaration();
    Interface_bodyContext *interface_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Interface_usageContext* interface_usage();

  class SYSMLV2FILE_EXPORT Interface_usage_declarationContext : public antlr4::ParserRuleContext {
  public:
    Interface_usage_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_declarationContext *usage_declaration();
    Value_partContext *value_part();
    antlr4::tree::TerminalNode *KEYWORD_CONNECT();
    Interface_partContext *interface_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Interface_usage_declarationContext* interface_usage_declaration();

  class SYSMLV2FILE_EXPORT Interface_partContext : public antlr4::ParserRuleContext {
  public:
    Interface_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Binary_interface_partContext *binary_interface_part();
    Nary_interface_partContext *nary_interface_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Interface_partContext* interface_part();

  class SYSMLV2FILE_EXPORT Binary_interface_partContext : public antlr4::ParserRuleContext {
  public:
    Binary_interface_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Interface_end_memberContext *> interface_end_member();
    Interface_end_memberContext* interface_end_member(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_TO();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Binary_interface_partContext* binary_interface_part();

  class SYSMLV2FILE_EXPORT Nary_interface_partContext : public antlr4::ParserRuleContext {
  public:
    Nary_interface_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_OPEN();
    std::vector<Interface_end_memberContext *> interface_end_member();
    Interface_end_memberContext* interface_end_member(size_t i);
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_CLOSE();
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Nary_interface_partContext* nary_interface_part();

  class SYSMLV2FILE_EXPORT Interface_end_memberContext : public antlr4::ParserRuleContext {
  public:
    Interface_end_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Interface_endContext *interface_end();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Interface_end_memberContext* interface_end_member();

  class SYSMLV2FILE_EXPORT Allocation_definitionContext : public antlr4::ParserRuleContext {
  public:
    Allocation_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ALLOCATION();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    DefinitionContext *definition();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Allocation_definitionContext* allocation_definition();

  class SYSMLV2FILE_EXPORT Allocation_usageContext : public antlr4::ParserRuleContext {
  public:
    Allocation_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    Allocation_usage_declarationContext *allocation_usage_declaration();
    Usage_bodyContext *usage_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Allocation_usageContext* allocation_usage();

  class SYSMLV2FILE_EXPORT Allocation_usage_declarationContext : public antlr4::ParserRuleContext {
  public:
    Allocation_usage_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> KEYWORD_ALLOCATION();
    antlr4::tree::TerminalNode* KEYWORD_ALLOCATION(size_t i);
    Usage_declarationContext *usage_declaration();
    Connector_partContext *connector_part();
    antlr4::tree::TerminalNode *KEYWORD_ALLOCATE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Allocation_usage_declarationContext* allocation_usage_declaration();

  class SYSMLV2FILE_EXPORT Flow_definitionContext : public antlr4::ParserRuleContext {
  public:
    Flow_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_FLOW();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    DefinitionContext *definition();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Flow_definitionContext* flow_definition();

  class SYSMLV2FILE_EXPORT MessageContext : public antlr4::ParserRuleContext {
  public:
    MessageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_MESSAGE();
    Message_declarationContext *message_declaration();
    Definition_bodyContext *definition_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  MessageContext* message();

  class SYSMLV2FILE_EXPORT Message_declarationContext : public antlr4::ParserRuleContext {
  public:
    Message_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_declarationContext *usage_declaration();
    Value_partContext *value_part();
    antlr4::tree::TerminalNode *KEYWORD_OF();
    Flow_payload_feature_memberContext *flow_payload_feature_member();
    antlr4::tree::TerminalNode *KEYWORD_FROM();
    std::vector<Message_event_memberContext *> message_event_member();
    Message_event_memberContext* message_event_member(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_TO();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Message_declarationContext* message_declaration();

  class SYSMLV2FILE_EXPORT Message_event_memberContext : public antlr4::ParserRuleContext {
  public:
    Message_event_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Message_eventContext *message_event();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Message_event_memberContext* message_event_member();

  class SYSMLV2FILE_EXPORT Message_eventContext : public antlr4::ParserRuleContext {
  public:
    Message_eventContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_reference_subsettingContext *owned_reference_subsetting();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Message_eventContext* message_event();

  class SYSMLV2FILE_EXPORT Flow_usageContext : public antlr4::ParserRuleContext {
  public:
    Flow_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_FLOW();
    Flow_declarationContext *flow_declaration();
    Definition_bodyContext *definition_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Flow_usageContext* flow_usage();

  class SYSMLV2FILE_EXPORT Succession_flow_usageContext : public antlr4::ParserRuleContext {
  public:
    Succession_flow_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_SUCCESSION();
    antlr4::tree::TerminalNode *KEYWORD_FLOW();
    Flow_declarationContext *flow_declaration();
    Definition_bodyContext *definition_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Succession_flow_usageContext* succession_flow_usage();

  class SYSMLV2FILE_EXPORT Flow_declarationContext : public antlr4::ParserRuleContext {
  public:
    Flow_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_declarationContext *usage_declaration();
    Value_partContext *value_part();
    antlr4::tree::TerminalNode *KEYWORD_OF();
    Flow_payload_feature_memberContext *flow_payload_feature_member();
    antlr4::tree::TerminalNode *KEYWORD_FROM();
    std::vector<Flow_end_memberContext *> flow_end_member();
    Flow_end_memberContext* flow_end_member(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_TO();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Flow_declarationContext* flow_declaration();

  class SYSMLV2FILE_EXPORT Flow_payload_feature_memberContext : public antlr4::ParserRuleContext {
  public:
    Flow_payload_feature_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Flow_payload_featureContext *flow_payload_feature();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Flow_payload_feature_memberContext* flow_payload_feature_member();

  class SYSMLV2FILE_EXPORT Flow_payload_featureContext : public antlr4::ParserRuleContext {
  public:
    Flow_payload_featureContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Payload_featureContext *payload_feature();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Flow_payload_featureContext* flow_payload_feature();

  class SYSMLV2FILE_EXPORT Payload_featureContext : public antlr4::ParserRuleContext {
  public:
    Payload_featureContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Payload_feature_specialization_partContext *payload_feature_specialization_part();
    IdentificationContext *identification();
    Value_partContext *value_part();
    Owned_feature_typingContext *owned_feature_typing();
    Owned_multiplicityContext *owned_multiplicity();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Payload_featureContext* payload_feature();

  class SYSMLV2FILE_EXPORT Payload_feature_specialization_partContext : public antlr4::ParserRuleContext {
  public:
    Payload_feature_specialization_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Feature_specializationContext *> feature_specialization();
    Feature_specializationContext* feature_specialization(size_t i);
    Multiplicity_partContext *multiplicity_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Payload_feature_specialization_partContext* payload_feature_specialization_part();

  class SYSMLV2FILE_EXPORT Flow_end_memberContext : public antlr4::ParserRuleContext {
  public:
    Flow_end_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Flow_endContext *flow_end();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Flow_end_memberContext* flow_end_member();

  class SYSMLV2FILE_EXPORT Flow_endContext : public antlr4::ParserRuleContext {
  public:
    Flow_endContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Flow_feature_memberContext *flow_feature_member();
    Flow_end_subsettingContext *flow_end_subsetting();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Flow_endContext* flow_end();

  class SYSMLV2FILE_EXPORT Flow_end_subsettingContext : public antlr4::ParserRuleContext {
  public:
    Flow_end_subsettingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();
    antlr4::tree::TerminalNode *SYMBOL_DOT();
    Feature_chain_prefixContext *feature_chain_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Flow_end_subsettingContext* flow_end_subsetting();

  class SYSMLV2FILE_EXPORT Feature_chain_prefixContext : public antlr4::ParserRuleContext {
  public:
    Feature_chain_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Owned_feature_chainingContext *> owned_feature_chaining();
    Owned_feature_chainingContext* owned_feature_chaining(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_DOT();
    antlr4::tree::TerminalNode* SYMBOL_DOT(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_chain_prefixContext* feature_chain_prefix();

  class SYSMLV2FILE_EXPORT Flow_feature_memberContext : public antlr4::ParserRuleContext {
  public:
    Flow_feature_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Flow_featureContext *flow_feature();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Flow_feature_memberContext* flow_feature_member();

  class SYSMLV2FILE_EXPORT Flow_featureContext : public antlr4::ParserRuleContext {
  public:
    Flow_featureContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Flow_feature_redefinitionContext *flow_feature_redefinition();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Flow_featureContext* flow_feature();

  class SYSMLV2FILE_EXPORT Flow_feature_redefinitionContext : public antlr4::ParserRuleContext {
  public:
    Flow_feature_redefinitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Flow_feature_redefinitionContext* flow_feature_redefinition();

  class SYSMLV2FILE_EXPORT Action_definitionContext : public antlr4::ParserRuleContext {
  public:
    Action_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ACTION();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    Definition_declarationContext *definition_declaration();
    Action_bodyContext *action_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Action_definitionContext* action_definition();

  class SYSMLV2FILE_EXPORT Action_bodyContext : public antlr4::ParserRuleContext {
  public:
    Action_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    std::vector<Action_body_itemContext *> action_body_item();
    Action_body_itemContext* action_body_item(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Action_bodyContext* action_body();

  class SYSMLV2FILE_EXPORT Action_body_itemContext : public antlr4::ParserRuleContext {
  public:
    Action_body_itemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Non_behavior_body_itemContext *non_behavior_body_item();
    Initial_node_memberContext *initial_node_member();
    std::vector<Action_target_succession_memberContext *> action_target_succession_member();
    Action_target_succession_memberContext* action_target_succession_member(size_t i);
    Action_behavior_memberContext *action_behavior_member();
    Source_succession_memberContext *source_succession_member();
    Guarded_succession_memberContext *guarded_succession_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Action_body_itemContext* action_body_item();

  class SYSMLV2FILE_EXPORT Non_behavior_body_itemContext : public antlr4::ParserRuleContext {
  public:
    Non_behavior_body_itemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Namespace_importContext *namespace_import();
    Alias_memberContext *alias_member();
    Definition_memberContext *definition_member();
    Variant_usage_memberContext *variant_usage_member();
    Non_occurrence_usage_memberContext *non_occurrence_usage_member();
    Structure_usage_memberContext *structure_usage_member();
    Source_succession_memberContext *source_succession_member();
    Kerml_feature_memberContext *kerml_feature_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Non_behavior_body_itemContext* non_behavior_body_item();

  class SYSMLV2FILE_EXPORT Action_behavior_memberContext : public antlr4::ParserRuleContext {
  public:
    Action_behavior_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Behavior_usage_memberContext *behavior_usage_member();
    Action_node_memberContext *action_node_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Action_behavior_memberContext* action_behavior_member();

  class SYSMLV2FILE_EXPORT Initial_node_memberContext : public antlr4::ParserRuleContext {
  public:
    Initial_node_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    antlr4::tree::TerminalNode *KEYWORD_FIRST();
    Qualified_nameContext *qualified_name();
    Relationship_bodyContext *relationship_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Initial_node_memberContext* initial_node_member();

  class SYSMLV2FILE_EXPORT Action_node_memberContext : public antlr4::ParserRuleContext {
  public:
    Action_node_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Action_nodeContext *action_node();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Action_node_memberContext* action_node_member();

  class SYSMLV2FILE_EXPORT Action_target_succession_memberContext : public antlr4::ParserRuleContext {
  public:
    Action_target_succession_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Action_target_successionContext *action_target_succession();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Action_target_succession_memberContext* action_target_succession_member();

  class SYSMLV2FILE_EXPORT Guarded_succession_memberContext : public antlr4::ParserRuleContext {
  public:
    Guarded_succession_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Guarded_successionContext *guarded_succession();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Guarded_succession_memberContext* guarded_succession_member();

  class SYSMLV2FILE_EXPORT Action_usageContext : public antlr4::ParserRuleContext {
  public:
    Action_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ACTION();
    Action_usage_declarationContext *action_usage_declaration();
    Action_bodyContext *action_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Action_usageContext* action_usage();

  class SYSMLV2FILE_EXPORT Action_usage_declarationContext : public antlr4::ParserRuleContext {
  public:
    Action_usage_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_declarationContext *usage_declaration();
    Value_partContext *value_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Action_usage_declarationContext* action_usage_declaration();

  class SYSMLV2FILE_EXPORT Perform_action_usageContext : public antlr4::ParserRuleContext {
  public:
    Perform_action_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_PERFORM();
    Perform_action_usage_declarationContext *perform_action_usage_declaration();
    Action_bodyContext *action_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Perform_action_usageContext* perform_action_usage();

  class SYSMLV2FILE_EXPORT Perform_action_usage_declarationContext : public antlr4::ParserRuleContext {
  public:
    Perform_action_usage_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_reference_subsettingContext *owned_reference_subsetting();
    Feature_specialization_partContext *feature_specialization_part();
    antlr4::tree::TerminalNode *KEYWORD_ACTION();
    Usage_declarationContext *usage_declaration();
    Value_partContext *value_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Perform_action_usage_declarationContext* perform_action_usage_declaration();

  class SYSMLV2FILE_EXPORT Action_nodeContext : public antlr4::ParserRuleContext {
  public:
    Action_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Control_nodeContext *control_node();
    Send_nodeContext *send_node();
    Accept_nodeContext *accept_node();
    Assignment_nodeContext *assignment_node();
    Terminate_nodeContext *terminate_node();
    If_nodeContext *if_node();
    While_loop_nodeContext *while_loop_node();
    For_loop_nodeContext *for_loop_node();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Action_nodeContext* action_node();

  class SYSMLV2FILE_EXPORT Action_node_usage_declarationContext : public antlr4::ParserRuleContext {
  public:
    Action_node_usage_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_ACTION();
    Usage_declarationContext *usage_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Action_node_usage_declarationContext* action_node_usage_declaration();

  class SYSMLV2FILE_EXPORT Action_node_prefixContext : public antlr4::ParserRuleContext {
  public:
    Action_node_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    Action_node_usage_declarationContext *action_node_usage_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Action_node_prefixContext* action_node_prefix();

  class SYSMLV2FILE_EXPORT Control_nodeContext : public antlr4::ParserRuleContext {
  public:
    Control_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Merge_nodeContext *merge_node();
    Decision_nodeContext *decision_node();
    Join_nodeContext *join_node();
    Fork_nodeContext *fork_node();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Control_nodeContext* control_node();

  class SYSMLV2FILE_EXPORT Control_node_prefixContext : public antlr4::ParserRuleContext {
  public:
    Control_node_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Ref_prefixContext *ref_prefix();
    antlr4::tree::TerminalNode *KEYWORD_INDIVIDUAL();
    Portion_kindContext *portion_kind();
    std::vector<Usage_extention_keywordContext *> usage_extention_keyword();
    Usage_extention_keywordContext* usage_extention_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Control_node_prefixContext* control_node_prefix();

  class SYSMLV2FILE_EXPORT Merge_nodeContext : public antlr4::ParserRuleContext {
  public:
    Merge_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Control_node_prefixContext *control_node_prefix();
    antlr4::tree::TerminalNode *KEYWORD_MERGE();
    Action_bodyContext *action_body();
    Usage_declarationContext *usage_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Merge_nodeContext* merge_node();

  class SYSMLV2FILE_EXPORT Decision_nodeContext : public antlr4::ParserRuleContext {
  public:
    Decision_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Control_node_prefixContext *control_node_prefix();
    antlr4::tree::TerminalNode *KEYWORD_DECIDE();
    Action_bodyContext *action_body();
    Usage_declarationContext *usage_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Decision_nodeContext* decision_node();

  class SYSMLV2FILE_EXPORT Join_nodeContext : public antlr4::ParserRuleContext {
  public:
    Join_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Control_node_prefixContext *control_node_prefix();
    antlr4::tree::TerminalNode *KEYWORD_JOIN();
    Action_bodyContext *action_body();
    Usage_declarationContext *usage_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Join_nodeContext* join_node();

  class SYSMLV2FILE_EXPORT Fork_nodeContext : public antlr4::ParserRuleContext {
  public:
    Fork_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Control_node_prefixContext *control_node_prefix();
    antlr4::tree::TerminalNode *KEYWORD_FORK();
    Action_bodyContext *action_body();
    Usage_declarationContext *usage_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Fork_nodeContext* fork_node();

  class SYSMLV2FILE_EXPORT Accept_nodeContext : public antlr4::ParserRuleContext {
  public:
    Accept_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    Accept_node_declarationContext *accept_node_declaration();
    Action_bodyContext *action_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Accept_nodeContext* accept_node();

  class SYSMLV2FILE_EXPORT Accept_node_declarationContext : public antlr4::ParserRuleContext {
  public:
    Accept_node_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_ACCEPT();
    Accept_parameter_partContext *accept_parameter_part();
    Action_node_usage_declarationContext *action_node_usage_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Accept_node_declarationContext* accept_node_declaration();

  class SYSMLV2FILE_EXPORT Accept_parameter_partContext : public antlr4::ParserRuleContext {
  public:
    Accept_parameter_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Payload_parameter_memberContext *payload_parameter_member();
    antlr4::tree::TerminalNode *KEYWORD_VIA();
    Node_parameter_memberContext *node_parameter_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Accept_parameter_partContext* accept_parameter_part();

  class SYSMLV2FILE_EXPORT Payload_parameter_memberContext : public antlr4::ParserRuleContext {
  public:
    Payload_parameter_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Payload_parameterContext *payload_parameter();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Payload_parameter_memberContext* payload_parameter_member();

  class SYSMLV2FILE_EXPORT Payload_parameterContext : public antlr4::ParserRuleContext {
  public:
    Payload_parameterContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Payload_featureContext *payload_feature();
    IdentificationContext *identification();
    Trigger_value_partContext *trigger_value_part();
    Payload_feature_specialization_partContext *payload_feature_specialization_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Payload_parameterContext* payload_parameter();

  class SYSMLV2FILE_EXPORT Trigger_value_partContext : public antlr4::ParserRuleContext {
  public:
    Trigger_value_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Trigger_expressionContext *trigger_expression();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Trigger_value_partContext* trigger_value_part();

  class SYSMLV2FILE_EXPORT Trigger_expressionContext : public antlr4::ParserRuleContext {
  public:
    antlr4::Token *kind = nullptr;
    Trigger_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_expressionContext *owned_expression();
    antlr4::tree::TerminalNode *KEYWORD_AT();
    antlr4::tree::TerminalNode *KEYWORD_AFTER();
    antlr4::tree::TerminalNode *KEYWORD_WHEN();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Trigger_expressionContext* trigger_expression();

  class SYSMLV2FILE_EXPORT Send_nodeContext : public antlr4::ParserRuleContext {
  public:
    Send_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_SEND();
    Action_bodyContext *action_body();
    Action_usage_declarationContext *action_usage_declaration();
    Node_parameter_memberContext *node_parameter_member();
    Sender_receiver_partContext *sender_receiver_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Send_nodeContext* send_node();

  class SYSMLV2FILE_EXPORT Send_node_declarationContext : public antlr4::ParserRuleContext {
  public:
    Send_node_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_SEND();
    Node_parameter_memberContext *node_parameter_member();
    Action_node_usage_declarationContext *action_node_usage_declaration();
    Sender_receiver_partContext *sender_receiver_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Send_node_declarationContext* send_node_declaration();

  class SYSMLV2FILE_EXPORT Sender_receiver_partContext : public antlr4::ParserRuleContext {
  public:
    Sender_receiver_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_VIA();
    std::vector<Node_parameter_memberContext *> node_parameter_member();
    Node_parameter_memberContext* node_parameter_member(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_TO();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Sender_receiver_partContext* sender_receiver_part();

  class SYSMLV2FILE_EXPORT Node_parameter_memberContext : public antlr4::ParserRuleContext {
  public:
    Node_parameter_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Node_parameterContext *node_parameter();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Node_parameter_memberContext* node_parameter_member();

  class SYSMLV2FILE_EXPORT Node_parameterContext : public antlr4::ParserRuleContext {
  public:
    Node_parameterContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_bindingContext *feature_binding();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Node_parameterContext* node_parameter();

  class SYSMLV2FILE_EXPORT Feature_bindingContext : public antlr4::ParserRuleContext {
  public:
    Feature_bindingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_expressionContext *owned_expression();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_bindingContext* feature_binding();

  class SYSMLV2FILE_EXPORT Assignment_nodeContext : public antlr4::ParserRuleContext {
  public:
    Assignment_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    Assignment_node_declarationContext *assignment_node_declaration();
    Action_bodyContext *action_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Assignment_nodeContext* assignment_node();

  class SYSMLV2FILE_EXPORT Assignment_node_declarationContext : public antlr4::ParserRuleContext {
  public:
    Assignment_node_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_ASSIGN();
    Assignment_target_memberContext *assignment_target_member();
    Feature_chain_memberContext *feature_chain_member();
    antlr4::tree::TerminalNode *SYMBOL_DEF_ASSIGN();
    Node_parameter_memberContext *node_parameter_member();
    Action_node_usage_declarationContext *action_node_usage_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Assignment_node_declarationContext* assignment_node_declaration();

  class SYSMLV2FILE_EXPORT Assignment_target_memberContext : public antlr4::ParserRuleContext {
  public:
    Assignment_target_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Assignment_target_parameterContext *assignment_target_parameter();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Assignment_target_memberContext* assignment_target_member();

  class SYSMLV2FILE_EXPORT Assignment_target_parameterContext : public antlr4::ParserRuleContext {
  public:
    Assignment_target_parameterContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Assignment_target_bindingContext *assignment_target_binding();
    antlr4::tree::TerminalNode *SYMBOL_DOT();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Assignment_target_parameterContext* assignment_target_parameter();

  class SYSMLV2FILE_EXPORT Assignment_target_bindingContext : public antlr4::ParserRuleContext {
  public:
    Assignment_target_bindingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Base_expressionContext *base_expression();
    Sequence_expressionContext *sequence_expression();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Assignment_target_bindingContext* assignment_target_binding();

  class SYSMLV2FILE_EXPORT Feature_chain_memberContext : public antlr4::ParserRuleContext {
  public:
    SysMLv2GraphicalParser::Qualified_nameContext *memberElement = nullptr;
    Feature_chain_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();
    Owned_feature_chainContext *owned_feature_chain();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_chain_memberContext* feature_chain_member();

  class SYSMLV2FILE_EXPORT Owned_feature_chain_memberContext : public antlr4::ParserRuleContext {
  public:
    Owned_feature_chain_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_feature_chainContext *owned_feature_chain();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_feature_chain_memberContext* owned_feature_chain_member();

  class SYSMLV2FILE_EXPORT Expression_bodyContext : public antlr4::ParserRuleContext {
  public:
    Expression_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Calculation_body_partContext *calculation_body_part();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Expression_bodyContext* expression_body();

  class SYSMLV2FILE_EXPORT Terminate_nodeContext : public antlr4::ParserRuleContext {
  public:
    Terminate_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_TERMINATE();
    Action_bodyContext *action_body();
    Action_node_usage_declarationContext *action_node_usage_declaration();
    Node_parameter_memberContext *node_parameter_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Terminate_nodeContext* terminate_node();

  class SYSMLV2FILE_EXPORT If_nodeContext : public antlr4::ParserRuleContext {
  public:
    If_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Action_node_prefixContext *action_node_prefix();
    antlr4::tree::TerminalNode *KEYWORD_IF();
    Expression_parameter_memberContext *expression_parameter_member();
    std::vector<Action_body_parameter_memberContext *> action_body_parameter_member();
    Action_body_parameter_memberContext* action_body_parameter_member(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_ELSE();
    If_node_parameter_memberContext *if_node_parameter_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  If_nodeContext* if_node();

  class SYSMLV2FILE_EXPORT Expression_parameter_memberContext : public antlr4::ParserRuleContext {
  public:
    Expression_parameter_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_expressionContext *owned_expression();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Expression_parameter_memberContext* expression_parameter_member();

  class SYSMLV2FILE_EXPORT Action_body_parameter_memberContext : public antlr4::ParserRuleContext {
  public:
    Action_body_parameter_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Action_body_parameterContext *action_body_parameter();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Action_body_parameter_memberContext* action_body_parameter_member();

  class SYSMLV2FILE_EXPORT Action_body_parameterContext : public antlr4::ParserRuleContext {
  public:
    Action_body_parameterContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    antlr4::tree::TerminalNode *KEYWORD_ACTION();
    std::vector<Action_body_itemContext *> action_body_item();
    Action_body_itemContext* action_body_item(size_t i);
    Usage_declarationContext *usage_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Action_body_parameterContext* action_body_parameter();

  class SYSMLV2FILE_EXPORT If_node_parameter_memberContext : public antlr4::ParserRuleContext {
  public:
    If_node_parameter_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    If_nodeContext *if_node();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  If_node_parameter_memberContext* if_node_parameter_member();

  class SYSMLV2FILE_EXPORT While_loop_nodeContext : public antlr4::ParserRuleContext {
  public:
    While_loop_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Action_node_prefixContext *action_node_prefix();
    Action_body_parameter_memberContext *action_body_parameter_member();
    antlr4::tree::TerminalNode *KEYWORD_WHILE();
    std::vector<Expression_parameter_memberContext *> expression_parameter_member();
    Expression_parameter_memberContext* expression_parameter_member(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_LOOP();
    antlr4::tree::TerminalNode *KEYWORD_UNTIL();
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  While_loop_nodeContext* while_loop_node();

  class SYSMLV2FILE_EXPORT For_loop_nodeContext : public antlr4::ParserRuleContext {
  public:
    For_loop_nodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Action_node_prefixContext *action_node_prefix();
    antlr4::tree::TerminalNode *KEYWORD_FOR();
    For_variable_declaration_memberContext *for_variable_declaration_member();
    antlr4::tree::TerminalNode *KEYWORD_IN();
    Node_parameter_memberContext *node_parameter_member();
    Action_body_parameter_memberContext *action_body_parameter_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  For_loop_nodeContext* for_loop_node();

  class SYSMLV2FILE_EXPORT For_variable_declaration_memberContext : public antlr4::ParserRuleContext {
  public:
    For_variable_declaration_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_declarationContext *usage_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  For_variable_declaration_memberContext* for_variable_declaration_member();

  class SYSMLV2FILE_EXPORT For_variable_declarationContext : public antlr4::ParserRuleContext {
  public:
    For_variable_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_declarationContext *usage_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  For_variable_declarationContext* for_variable_declaration();

  class SYSMLV2FILE_EXPORT Action_target_successionContext : public antlr4::ParserRuleContext {
  public:
    Action_target_successionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_bodyContext *usage_body();
    Target_successionContext *target_succession();
    Guarded_target_successionContext *guarded_target_succession();
    Default_target_successionContext *default_target_succession();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Action_target_successionContext* action_target_succession();

  class SYSMLV2FILE_EXPORT Target_successionContext : public antlr4::ParserRuleContext {
  public:
    Target_successionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Source_end_memberContext *source_end_member();
    antlr4::tree::TerminalNode *KEYWORD_THEN();
    Connector_end_memberContext *connector_end_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Target_successionContext* target_succession();

  class SYSMLV2FILE_EXPORT Guarded_target_successionContext : public antlr4::ParserRuleContext {
  public:
    Guarded_target_successionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Guard_expression_memberContext *guard_expression_member();
    antlr4::tree::TerminalNode *KEYWORD_THEN();
    Transition_succession_memberContext *transition_succession_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Guarded_target_successionContext* guarded_target_succession();

  class SYSMLV2FILE_EXPORT Default_target_successionContext : public antlr4::ParserRuleContext {
  public:
    Default_target_successionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_ELSE();
    Transition_succession_memberContext *transition_succession_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Default_target_successionContext* default_target_succession();

  class SYSMLV2FILE_EXPORT Guarded_successionContext : public antlr4::ParserRuleContext {
  public:
    Guarded_successionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_FIRST();
    Feature_chain_memberContext *feature_chain_member();
    Guard_expression_memberContext *guard_expression_member();
    antlr4::tree::TerminalNode *KEYWORD_THEN();
    Transition_succession_memberContext *transition_succession_member();
    Usage_bodyContext *usage_body();
    antlr4::tree::TerminalNode *KEYWORD_SUCCESSION();
    Usage_declarationContext *usage_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Guarded_successionContext* guarded_succession();

  class SYSMLV2FILE_EXPORT State_definitionContext : public antlr4::ParserRuleContext {
  public:
    State_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_STATE();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    Definition_declarationContext *definition_declaration();
    State_def_bodyContext *state_def_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  State_definitionContext* state_definition();

  class SYSMLV2FILE_EXPORT State_def_bodyContext : public antlr4::ParserRuleContext {
  public:
    State_def_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    antlr4::tree::TerminalNode *KEYWORD_PARALLEL();
    std::vector<State_body_itemContext *> state_body_item();
    State_body_itemContext* state_body_item(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  State_def_bodyContext* state_def_body();

  class SYSMLV2FILE_EXPORT State_body_itemContext : public antlr4::ParserRuleContext {
  public:
    State_body_itemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Non_behavior_body_itemContext *non_behavior_body_item();
    Behavior_usage_memberContext *behavior_usage_member();
    Source_succession_memberContext *source_succession_member();
    std::vector<Target_transition_usage_memberContext *> target_transition_usage_member();
    Target_transition_usage_memberContext* target_transition_usage_member(size_t i);
    Transition_usage_memberContext *transition_usage_member();
    Entry_action_memberContext *entry_action_member();
    std::vector<Entry_transition_memberContext *> entry_transition_member();
    Entry_transition_memberContext* entry_transition_member(size_t i);
    Do_action_memberContext *do_action_member();
    Exit_action_memberContext *exit_action_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  State_body_itemContext* state_body_item();

  class SYSMLV2FILE_EXPORT Entry_action_memberContext : public antlr4::ParserRuleContext {
  public:
    Entry_action_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ENTRY();
    State_action_usageContext *state_action_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Entry_action_memberContext* entry_action_member();

  class SYSMLV2FILE_EXPORT Do_action_memberContext : public antlr4::ParserRuleContext {
  public:
    Do_action_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    antlr4::tree::TerminalNode *KEYWORD_DO();
    State_action_usageContext *state_action_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Do_action_memberContext* do_action_member();

  class SYSMLV2FILE_EXPORT Exit_action_memberContext : public antlr4::ParserRuleContext {
  public:
    Exit_action_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    antlr4::tree::TerminalNode *KEYWORD_EXIT();
    State_action_usageContext *state_action_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Exit_action_memberContext* exit_action_member();

  class SYSMLV2FILE_EXPORT Entry_transition_memberContext : public antlr4::ParserRuleContext {
  public:
    Entry_transition_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    Guarded_target_successionContext *guarded_target_succession();
    antlr4::tree::TerminalNode *KEYWORD_THEN();
    Target_successionContext *target_succession();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Entry_transition_memberContext* entry_transition_member();

  class SYSMLV2FILE_EXPORT State_action_usageContext : public antlr4::ParserRuleContext {
  public:
    State_action_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Empty_action_usageContext *empty_action_usage();
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    State_perform_action_uageContext *state_perform_action_uage();
    State_accept_action_usageContext *state_accept_action_usage();
    State_send_action_usageContext *state_send_action_usage();
    State_assignment_action_usageContext *state_assignment_action_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  State_action_usageContext* state_action_usage();

  class SYSMLV2FILE_EXPORT Empty_action_usageContext : public antlr4::ParserRuleContext {
  public:
    Empty_action_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Empty_action_usageContext* empty_action_usage();

  class SYSMLV2FILE_EXPORT State_perform_action_uageContext : public antlr4::ParserRuleContext {
  public:
    State_perform_action_uageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Perform_action_usage_declarationContext *perform_action_usage_declaration();
    Action_bodyContext *action_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  State_perform_action_uageContext* state_perform_action_uage();

  class SYSMLV2FILE_EXPORT State_accept_action_usageContext : public antlr4::ParserRuleContext {
  public:
    State_accept_action_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Accept_node_declarationContext *accept_node_declaration();
    Action_bodyContext *action_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  State_accept_action_usageContext* state_accept_action_usage();

  class SYSMLV2FILE_EXPORT State_send_action_usageContext : public antlr4::ParserRuleContext {
  public:
    State_send_action_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Send_node_declarationContext *send_node_declaration();
    Action_bodyContext *action_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  State_send_action_usageContext* state_send_action_usage();

  class SYSMLV2FILE_EXPORT State_assignment_action_usageContext : public antlr4::ParserRuleContext {
  public:
    State_assignment_action_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Assignment_node_declarationContext *assignment_node_declaration();
    Action_bodyContext *action_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  State_assignment_action_usageContext* state_assignment_action_usage();

  class SYSMLV2FILE_EXPORT Transition_usage_memberContext : public antlr4::ParserRuleContext {
  public:
    Transition_usage_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Transition_usageContext *transition_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Transition_usage_memberContext* transition_usage_member();

  class SYSMLV2FILE_EXPORT Target_transition_usage_memberContext : public antlr4::ParserRuleContext {
  public:
    Target_transition_usage_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Target_transition_usageContext *target_transition_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Target_transition_usage_memberContext* target_transition_usage_member();

  class SYSMLV2FILE_EXPORT State_usageContext : public antlr4::ParserRuleContext {
  public:
    State_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_STATE();
    Action_usage_declarationContext *action_usage_declaration();
    State_usage_bodyContext *state_usage_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  State_usageContext* state_usage();

  class SYSMLV2FILE_EXPORT State_usage_bodyContext : public antlr4::ParserRuleContext {
  public:
    State_usage_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    antlr4::tree::TerminalNode *KEYWORD_PARALLEL();
    std::vector<State_body_itemContext *> state_body_item();
    State_body_itemContext* state_body_item(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  State_usage_bodyContext* state_usage_body();

  class SYSMLV2FILE_EXPORT Exhibit_state_usageContext : public antlr4::ParserRuleContext {
  public:
    Exhibit_state_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_EXHIBIT();
    State_usage_bodyContext *state_usage_body();
    Owned_reference_subsettingContext *owned_reference_subsetting();
    antlr4::tree::TerminalNode *KEYWORD_STATE();
    Usage_declarationContext *usage_declaration();
    Value_partContext *value_part();
    Feature_specialization_partContext *feature_specialization_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Exhibit_state_usageContext* exhibit_state_usage();

  class SYSMLV2FILE_EXPORT Transition_usageContext : public antlr4::ParserRuleContext {
  public:
    Transition_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_TRANSITION();
    Feature_chain_memberContext *feature_chain_member();
    antlr4::tree::TerminalNode *KEYWORD_THEN();
    Transition_succession_memberContext *transition_succession_member();
    Action_bodyContext *action_body();
    antlr4::tree::TerminalNode *KEYWORD_FIRST();
    Trigger_action_memberContext *trigger_action_member();
    Guard_expression_memberContext *guard_expression_member();
    Effect_behavior_memberContext *effect_behavior_member();
    Usage_declarationContext *usage_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Transition_usageContext* transition_usage();

  class SYSMLV2FILE_EXPORT Target_transition_usageContext : public antlr4::ParserRuleContext {
  public:
    Target_transition_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_THEN();
    Transition_succession_memberContext *transition_succession_member();
    Action_bodyContext *action_body();
    antlr4::tree::TerminalNode *KEYWORD_TRANSITION();
    Trigger_action_memberContext *trigger_action_member();
    Guard_expression_memberContext *guard_expression_member();
    Effect_behavior_memberContext *effect_behavior_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Target_transition_usageContext* target_transition_usage();

  class SYSMLV2FILE_EXPORT Trigger_action_memberContext : public antlr4::ParserRuleContext {
  public:
    Trigger_action_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_ACCEPT();
    Trigger_actionContext *trigger_action();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Trigger_action_memberContext* trigger_action_member();

  class SYSMLV2FILE_EXPORT Trigger_actionContext : public antlr4::ParserRuleContext {
  public:
    Trigger_actionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Accept_parameter_partContext *accept_parameter_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Trigger_actionContext* trigger_action();

  class SYSMLV2FILE_EXPORT Guard_expression_memberContext : public antlr4::ParserRuleContext {
  public:
    Guard_expression_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_IF();
    Owned_expressionContext *owned_expression();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Guard_expression_memberContext* guard_expression_member();

  class SYSMLV2FILE_EXPORT Effect_behavior_memberContext : public antlr4::ParserRuleContext {
  public:
    Effect_behavior_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_DO();
    Effect_behavior_usageContext *effect_behavior_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Effect_behavior_memberContext* effect_behavior_member();

  class SYSMLV2FILE_EXPORT Effect_behavior_usageContext : public antlr4::ParserRuleContext {
  public:
    Effect_behavior_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Empty_action_usageContext *empty_action_usage();
    Transition_perform_action_usageContext *transition_perform_action_usage();
    Transition_accept_action_usageContext *transition_accept_action_usage();
    Transition_send_action_usageContext *transition_send_action_usage();
    Transition_assignment_action_usageContext *transition_assignment_action_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Effect_behavior_usageContext* effect_behavior_usage();

  class SYSMLV2FILE_EXPORT Transition_perform_action_usageContext : public antlr4::ParserRuleContext {
  public:
    Transition_perform_action_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Perform_action_usage_declarationContext *perform_action_usage_declaration();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    std::vector<Action_body_itemContext *> action_body_item();
    Action_body_itemContext* action_body_item(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Transition_perform_action_usageContext* transition_perform_action_usage();

  class SYSMLV2FILE_EXPORT Transition_accept_action_usageContext : public antlr4::ParserRuleContext {
  public:
    Transition_accept_action_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Accept_node_declarationContext *accept_node_declaration();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    std::vector<Action_body_itemContext *> action_body_item();
    Action_body_itemContext* action_body_item(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Transition_accept_action_usageContext* transition_accept_action_usage();

  class SYSMLV2FILE_EXPORT Transition_send_action_usageContext : public antlr4::ParserRuleContext {
  public:
    Transition_send_action_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Send_node_declarationContext *send_node_declaration();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    std::vector<Action_body_itemContext *> action_body_item();
    Action_body_itemContext* action_body_item(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Transition_send_action_usageContext* transition_send_action_usage();

  class SYSMLV2FILE_EXPORT Transition_assignment_action_usageContext : public antlr4::ParserRuleContext {
  public:
    Transition_assignment_action_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Assignment_node_declarationContext *assignment_node_declaration();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    std::vector<Action_body_itemContext *> action_body_item();
    Action_body_itemContext* action_body_item(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Transition_assignment_action_usageContext* transition_assignment_action_usage();

  class SYSMLV2FILE_EXPORT Transition_succession_memberContext : public antlr4::ParserRuleContext {
  public:
    Transition_succession_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Transition_successionContext *transition_succession();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Transition_succession_memberContext* transition_succession_member();

  class SYSMLV2FILE_EXPORT Transition_successionContext : public antlr4::ParserRuleContext {
  public:
    Transition_successionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Connector_end_memberContext *connector_end_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Transition_successionContext* transition_succession();

  class SYSMLV2FILE_EXPORT Calculation_definitionContext : public antlr4::ParserRuleContext {
  public:
    Calculation_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_CALC();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    Definition_declarationContext *definition_declaration();
    Calculation_bodyContext *calculation_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Calculation_definitionContext* calculation_definition();

  class SYSMLV2FILE_EXPORT Calculation_usageContext : public antlr4::ParserRuleContext {
  public:
    Calculation_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_CALC();
    Action_usage_declarationContext *action_usage_declaration();
    Calculation_bodyContext *calculation_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Calculation_usageContext* calculation_usage();

  class SYSMLV2FILE_EXPORT Calculation_bodyContext : public antlr4::ParserRuleContext {
  public:
    Calculation_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Calculation_body_partContext *calculation_body_part();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Calculation_bodyContext* calculation_body();

  class SYSMLV2FILE_EXPORT Calculation_body_partContext : public antlr4::ParserRuleContext {
  public:
    Calculation_body_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Calculation_body_itemContext *> calculation_body_item();
    Calculation_body_itemContext* calculation_body_item(size_t i);
    Result_expression_memberContext *result_expression_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Calculation_body_partContext* calculation_body_part();

  class SYSMLV2FILE_EXPORT Calculation_body_itemContext : public antlr4::ParserRuleContext {
  public:
    Calculation_body_itemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Action_body_itemContext *action_body_item();
    Return_parameter_memberContext *return_parameter_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Calculation_body_itemContext* calculation_body_item();

  class SYSMLV2FILE_EXPORT Return_parameter_memberContext : public antlr4::ParserRuleContext {
  public:
    Return_parameter_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_RETURN();
    Usage_elementContext *usage_element();
    Member_prefixContext *member_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Return_parameter_memberContext* return_parameter_member();

  class SYSMLV2FILE_EXPORT Result_expression_memberContext : public antlr4::ParserRuleContext {
  public:
    Result_expression_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_expressionContext *owned_expression();
    Member_prefixContext *member_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Result_expression_memberContext* result_expression_member();

  class SYSMLV2FILE_EXPORT Constraint_definitionContext : public antlr4::ParserRuleContext {
  public:
    Constraint_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_CONSTRAINT();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    Definition_declarationContext *definition_declaration();
    Calculation_bodyContext *calculation_body();
    Occurrence_definition_prefixContext *occurrence_definition_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Constraint_definitionContext* constraint_definition();

  class SYSMLV2FILE_EXPORT Constraint_usageContext : public antlr4::ParserRuleContext {
  public:
    Constraint_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_CONSTRAINT();
    Constraint_usage_declarationContext *constraint_usage_declaration();
    Calculation_bodyContext *calculation_body();
    Occurrence_usage_prefixContext *occurrence_usage_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Constraint_usageContext* constraint_usage();

  class SYSMLV2FILE_EXPORT Assert_constriant_usageContext : public antlr4::ParserRuleContext {
  public:
    Assert_constriant_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ASSERT();
    Calculation_bodyContext *calculation_body();
    Owned_reference_subsettingContext *owned_reference_subsetting();
    antlr4::tree::TerminalNode *KEYWORD_CONSTRAINT();
    Constraint_usage_declarationContext *constraint_usage_declaration();
    antlr4::tree::TerminalNode *KEYWORD_NOT();
    Feature_specialization_partContext *feature_specialization_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Assert_constriant_usageContext* assert_constriant_usage();

  class SYSMLV2FILE_EXPORT Constraint_usage_declarationContext : public antlr4::ParserRuleContext {
  public:
    Constraint_usage_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Usage_declarationContext *usage_declaration();
    Value_partContext *value_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Constraint_usage_declarationContext* constraint_usage_declaration();

  class SYSMLV2FILE_EXPORT Requirement_definitionContext : public antlr4::ParserRuleContext {
  public:
    Requirement_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_REQUIREMENT();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    Definition_declarationContext *definition_declaration();
    Requirement_bodyContext *requirement_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Requirement_definitionContext* requirement_definition();

  class SYSMLV2FILE_EXPORT Requirement_bodyContext : public antlr4::ParserRuleContext {
  public:
    Requirement_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    std::vector<Requirement_body_itemContext *> requirement_body_item();
    Requirement_body_itemContext* requirement_body_item(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Requirement_bodyContext* requirement_body();

  class SYSMLV2FILE_EXPORT Requirement_body_itemContext : public antlr4::ParserRuleContext {
  public:
    Requirement_body_itemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Definition_body_itemContext *definition_body_item();
    Subject_memberContext *subject_member();
    Requirement_constraint_memberContext *requirement_constraint_member();
    Framed_concern_memberContext *framed_concern_member();
    Requirement_verification_memberContext *requirement_verification_member();
    Actor_memberContext *actor_member();
    Stakeholder_memberContext *stakeholder_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Requirement_body_itemContext* requirement_body_item();

  class SYSMLV2FILE_EXPORT Subject_memberContext : public antlr4::ParserRuleContext {
  public:
    Subject_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Subject_usageContext *subject_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Subject_memberContext* subject_member();

  class SYSMLV2FILE_EXPORT Subject_usageContext : public antlr4::ParserRuleContext {
  public:
    Subject_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_SUBJECT();
    UsageContext *usage();
    std::vector<Usage_extention_keywordContext *> usage_extention_keyword();
    Usage_extention_keywordContext* usage_extention_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Subject_usageContext* subject_usage();

  class SYSMLV2FILE_EXPORT Requirement_constraint_memberContext : public antlr4::ParserRuleContext {
  public:
    Requirement_constraint_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Requriement_kindContext *requriement_kind();
    Requirement_constraint_usageContext *requirement_constraint_usage();
    Member_prefixContext *member_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Requirement_constraint_memberContext* requirement_constraint_member();

  class SYSMLV2FILE_EXPORT Requriement_kindContext : public antlr4::ParserRuleContext {
  public:
    Requriement_kindContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_ASSUME();
    antlr4::tree::TerminalNode *KEYWORD_REQUIRE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Requriement_kindContext* requriement_kind();

  class SYSMLV2FILE_EXPORT Requirement_constraint_usageContext : public antlr4::ParserRuleContext {
  public:
    Requirement_constraint_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_reference_subsettingContext *owned_reference_subsetting();
    Requirement_bodyContext *requirement_body();
    Feature_specialization_partContext *feature_specialization_part();
    Constraint_usage_declarationContext *constraint_usage_declaration();
    Calculation_bodyContext *calculation_body();
    antlr4::tree::TerminalNode *KEYWORD_CONSTRAINT();
    std::vector<Usage_extention_keywordContext *> usage_extention_keyword();
    Usage_extention_keywordContext* usage_extention_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Requirement_constraint_usageContext* requirement_constraint_usage();

  class SYSMLV2FILE_EXPORT Framed_concern_memberContext : public antlr4::ParserRuleContext {
  public:
    Framed_concern_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_FRAME();
    Framed_concern_usageContext *framed_concern_usage();
    Member_prefixContext *member_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Framed_concern_memberContext* framed_concern_member();

  class SYSMLV2FILE_EXPORT Framed_concern_usageContext : public antlr4::ParserRuleContext {
  public:
    Framed_concern_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_reference_subsettingContext *owned_reference_subsetting();
    Calculation_bodyContext *calculation_body();
    Feature_specialization_partContext *feature_specialization_part();
    Constraint_usage_declarationContext *constraint_usage_declaration();
    antlr4::tree::TerminalNode *KEYWORD_CONSTRAINT();
    std::vector<Usage_extention_keywordContext *> usage_extention_keyword();
    Usage_extention_keywordContext* usage_extention_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Framed_concern_usageContext* framed_concern_usage();

  class SYSMLV2FILE_EXPORT Actor_memberContext : public antlr4::ParserRuleContext {
  public:
    Actor_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Actor_usageContext *actor_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Actor_memberContext* actor_member();

  class SYSMLV2FILE_EXPORT Actor_usageContext : public antlr4::ParserRuleContext {
  public:
    Actor_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_ACTOR();
    UsageContext *usage();
    std::vector<Usage_extention_keywordContext *> usage_extention_keyword();
    Usage_extention_keywordContext* usage_extention_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Actor_usageContext* actor_usage();

  class SYSMLV2FILE_EXPORT Stakeholder_memberContext : public antlr4::ParserRuleContext {
  public:
    Stakeholder_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Stakeholder_usageContext *stakeholder_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Stakeholder_memberContext* stakeholder_member();

  class SYSMLV2FILE_EXPORT Stakeholder_usageContext : public antlr4::ParserRuleContext {
  public:
    Stakeholder_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_STAKEHOLDER();
    Usage_extention_keywordContext *usage_extention_keyword();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Stakeholder_usageContext* stakeholder_usage();

  class SYSMLV2FILE_EXPORT Requirement_usageContext : public antlr4::ParserRuleContext {
  public:
    Requirement_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_REQUIREMENT();
    Constraint_usage_declarationContext *constraint_usage_declaration();
    Requirement_bodyContext *requirement_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Requirement_usageContext* requirement_usage();

  class SYSMLV2FILE_EXPORT Satisfy_requirement_usageContext : public antlr4::ParserRuleContext {
  public:
    Satisfy_requirement_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_SATISFY();
    Requirement_bodyContext *requirement_body();
    Owned_reference_subsettingContext *owned_reference_subsetting();
    antlr4::tree::TerminalNode *KEYWORD_REQUIREMENT();
    Usage_declarationContext *usage_declaration();
    antlr4::tree::TerminalNode *KEYWORD_ASSERT();
    Value_partContext *value_part();
    antlr4::tree::TerminalNode *KEYWORD_BY();
    Satisfaction_subject_memberContext *satisfaction_subject_member();
    Feature_specialization_partContext *feature_specialization_part();
    antlr4::tree::TerminalNode *KEYWORD_NOT();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Satisfy_requirement_usageContext* satisfy_requirement_usage();

  class SYSMLV2FILE_EXPORT Satisfaction_subject_memberContext : public antlr4::ParserRuleContext {
  public:
    Satisfaction_subject_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Satisfaction_parameterContext *satisfaction_parameter();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Satisfaction_subject_memberContext* satisfaction_subject_member();

  class SYSMLV2FILE_EXPORT Satisfaction_parameterContext : public antlr4::ParserRuleContext {
  public:
    Satisfaction_parameterContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Satisfaction_feature_valueContext *satisfaction_feature_value();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Satisfaction_parameterContext* satisfaction_parameter();

  class SYSMLV2FILE_EXPORT Satisfaction_feature_valueContext : public antlr4::ParserRuleContext {
  public:
    Satisfaction_feature_valueContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Satisfaction_reference_expressionContext *satisfaction_reference_expression();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Satisfaction_feature_valueContext* satisfaction_feature_value();

  class SYSMLV2FILE_EXPORT Satisfaction_reference_expressionContext : public antlr4::ParserRuleContext {
  public:
    Satisfaction_reference_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_chain_memberContext *feature_chain_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Satisfaction_reference_expressionContext* satisfaction_reference_expression();

  class SYSMLV2FILE_EXPORT Concern_definitionContext : public antlr4::ParserRuleContext {
  public:
    Concern_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_CONCERN();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    Definition_declarationContext *definition_declaration();
    Requirement_bodyContext *requirement_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Concern_definitionContext* concern_definition();

  class SYSMLV2FILE_EXPORT Concern_usageContext : public antlr4::ParserRuleContext {
  public:
    Concern_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_CONCERN();
    Constraint_usage_declarationContext *constraint_usage_declaration();
    Requirement_bodyContext *requirement_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Concern_usageContext* concern_usage();

  class SYSMLV2FILE_EXPORT Case_definitionContext : public antlr4::ParserRuleContext {
  public:
    Case_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_CASE();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    Definition_declarationContext *definition_declaration();
    Case_bodyContext *case_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Case_definitionContext* case_definition();

  class SYSMLV2FILE_EXPORT Case_usageContext : public antlr4::ParserRuleContext {
  public:
    Case_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_CASE();
    Constraint_usage_declarationContext *constraint_usage_declaration();
    Case_bodyContext *case_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Case_usageContext* case_usage();

  class SYSMLV2FILE_EXPORT Case_bodyContext : public antlr4::ParserRuleContext {
  public:
    Case_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    std::vector<Case_body_itemContext *> case_body_item();
    Case_body_itemContext* case_body_item(size_t i);
    Result_expression_memberContext *result_expression_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Case_bodyContext* case_body();

  class SYSMLV2FILE_EXPORT Case_body_itemContext : public antlr4::ParserRuleContext {
  public:
    Case_body_itemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Action_body_itemContext *action_body_item();
    Return_parameter_memberContext *return_parameter_member();
    Subject_memberContext *subject_member();
    Actor_memberContext *actor_member();
    Objective_memberContext *objective_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Case_body_itemContext* case_body_item();

  class SYSMLV2FILE_EXPORT Objective_memberContext : public antlr4::ParserRuleContext {
  public:
    Objective_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    antlr4::tree::TerminalNode *KEYWORD_OBJECTIVE();
    Objective_requirement_usageContext *objective_requirement_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Objective_memberContext* objective_member();

  class SYSMLV2FILE_EXPORT Objective_requirement_usageContext : public antlr4::ParserRuleContext {
  public:
    Objective_requirement_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Constraint_usage_declarationContext *constraint_usage_declaration();
    Requirement_bodyContext *requirement_body();
    std::vector<Usage_extention_keywordContext *> usage_extention_keyword();
    Usage_extention_keywordContext* usage_extention_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Objective_requirement_usageContext* objective_requirement_usage();

  class SYSMLV2FILE_EXPORT Analysis_case_definitionContext : public antlr4::ParserRuleContext {
  public:
    Analysis_case_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ANALYSIS();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    Definition_declarationContext *definition_declaration();
    Case_bodyContext *case_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Analysis_case_definitionContext* analysis_case_definition();

  class SYSMLV2FILE_EXPORT Analysis_case_usageContext : public antlr4::ParserRuleContext {
  public:
    Analysis_case_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ANALYSIS();
    Constraint_usage_declarationContext *constraint_usage_declaration();
    Case_bodyContext *case_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Analysis_case_usageContext* analysis_case_usage();

  class SYSMLV2FILE_EXPORT Verification_case_definitionContext : public antlr4::ParserRuleContext {
  public:
    Verification_case_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_VERIFICATION();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    Definition_declarationContext *definition_declaration();
    Case_bodyContext *case_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Verification_case_definitionContext* verification_case_definition();

  class SYSMLV2FILE_EXPORT Verification_case_usageContext : public antlr4::ParserRuleContext {
  public:
    Verification_case_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_VERIFICATION();
    Constraint_usage_declarationContext *constraint_usage_declaration();
    Case_bodyContext *case_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Verification_case_usageContext* verification_case_usage();

  class SYSMLV2FILE_EXPORT Requirement_verification_memberContext : public antlr4::ParserRuleContext {
  public:
    Requirement_verification_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    antlr4::tree::TerminalNode *KEYWORD_VERIFY();
    Requirement_verification_usageContext *requirement_verification_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Requirement_verification_memberContext* requirement_verification_member();

  class SYSMLV2FILE_EXPORT Requirement_verification_usageContext : public antlr4::ParserRuleContext {
  public:
    Requirement_verification_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_reference_subsettingContext *owned_reference_subsetting();
    Requirement_bodyContext *requirement_body();
    std::vector<Feature_specializationContext *> feature_specialization();
    Feature_specializationContext* feature_specialization(size_t i);
    Constraint_usage_declarationContext *constraint_usage_declaration();
    antlr4::tree::TerminalNode *KEYWORD_REQUIREMENT();
    std::vector<Usage_extention_keywordContext *> usage_extention_keyword();
    Usage_extention_keywordContext* usage_extention_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Requirement_verification_usageContext* requirement_verification_usage();

  class SYSMLV2FILE_EXPORT Use_case_definitionContext : public antlr4::ParserRuleContext {
  public:
    Use_case_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_USE();
    antlr4::tree::TerminalNode *KEYWORD_CASE();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    Definition_declarationContext *definition_declaration();
    Case_bodyContext *case_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Use_case_definitionContext* use_case_definition();

  class SYSMLV2FILE_EXPORT Use_case_usageContext : public antlr4::ParserRuleContext {
  public:
    Use_case_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_USE();
    antlr4::tree::TerminalNode *KEYWORD_CASE();
    Constraint_usage_declarationContext *constraint_usage_declaration();
    Case_bodyContext *case_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Use_case_usageContext* use_case_usage();

  class SYSMLV2FILE_EXPORT Include_use_case_usageContext : public antlr4::ParserRuleContext {
  public:
    Include_use_case_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_INCLUDE();
    Case_bodyContext *case_body();
    Owned_reference_subsettingContext *owned_reference_subsetting();
    antlr4::tree::TerminalNode *KEYWORD_USE();
    antlr4::tree::TerminalNode *KEYWORD_CASE();
    Usage_declarationContext *usage_declaration();
    Value_partContext *value_part();
    Feature_specialization_partContext *feature_specialization_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Include_use_case_usageContext* include_use_case_usage();

  class SYSMLV2FILE_EXPORT View_definitionContext : public antlr4::ParserRuleContext {
  public:
    View_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_VIEW();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    Definition_declarationContext *definition_declaration();
    View_definition_bodyContext *view_definition_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  View_definitionContext* view_definition();

  class SYSMLV2FILE_EXPORT View_definition_bodyContext : public antlr4::ParserRuleContext {
  public:
    View_definition_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    std::vector<View_definition_body_itemContext *> view_definition_body_item();
    View_definition_body_itemContext* view_definition_body_item(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  View_definition_bodyContext* view_definition_body();

  class SYSMLV2FILE_EXPORT View_definition_body_itemContext : public antlr4::ParserRuleContext {
  public:
    View_definition_body_itemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Definition_body_itemContext *definition_body_item();
    Element_filter_memberContext *element_filter_member();
    View_rendering_memberContext *view_rendering_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  View_definition_body_itemContext* view_definition_body_item();

  class SYSMLV2FILE_EXPORT View_rendering_memberContext : public antlr4::ParserRuleContext {
  public:
    View_rendering_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    antlr4::tree::TerminalNode *KEYWORD_RENDER();
    View_rendering_usageContext *view_rendering_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  View_rendering_memberContext* view_rendering_member();

  class SYSMLV2FILE_EXPORT View_rendering_usageContext : public antlr4::ParserRuleContext {
  public:
    View_rendering_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_reference_subsettingContext *owned_reference_subsetting();
    Usage_bodyContext *usage_body();
    Feature_specialization_partContext *feature_specialization_part();
    UsageContext *usage();
    antlr4::tree::TerminalNode *KEYWORD_RENDERING();
    std::vector<Usage_extention_keywordContext *> usage_extention_keyword();
    Usage_extention_keywordContext* usage_extention_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  View_rendering_usageContext* view_rendering_usage();

  class SYSMLV2FILE_EXPORT View_usageContext : public antlr4::ParserRuleContext {
  public:
    View_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_VIEW();
    View_bodyContext *view_body();
    Usage_declarationContext *usage_declaration();
    Value_partContext *value_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  View_usageContext* view_usage();

  class SYSMLV2FILE_EXPORT View_bodyContext : public antlr4::ParserRuleContext {
  public:
    View_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    std::vector<View_body_itemContext *> view_body_item();
    View_body_itemContext* view_body_item(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  View_bodyContext* view_body();

  class SYSMLV2FILE_EXPORT View_body_itemContext : public antlr4::ParserRuleContext {
  public:
    View_body_itemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Definition_body_itemContext *definition_body_item();
    Element_filter_memberContext *element_filter_member();
    View_rendering_memberContext *view_rendering_member();
    ExposeContext *expose();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  View_body_itemContext* view_body_item();

  class SYSMLV2FILE_EXPORT ExposeContext : public antlr4::ParserRuleContext {
  public:
    ExposeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_EXPOSE();
    Relationship_bodyContext *relationship_body();
    Membership_exposeContext *membership_expose();
    Namespace_exposeContext *namespace_expose();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ExposeContext* expose();

  class SYSMLV2FILE_EXPORT Membership_exposeContext : public antlr4::ParserRuleContext {
  public:
    Membership_exposeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Membership_importContext *membership_import();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Membership_exposeContext* membership_expose();

  class SYSMLV2FILE_EXPORT Namespace_exposeContext : public antlr4::ParserRuleContext {
  public:
    Namespace_exposeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Namespace_importContext *namespace_import();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Namespace_exposeContext* namespace_expose();

  class SYSMLV2FILE_EXPORT Viewpoint_definitionContext : public antlr4::ParserRuleContext {
  public:
    Viewpoint_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_VIEWPOINT();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    Definition_declarationContext *definition_declaration();
    Requirement_bodyContext *requirement_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Viewpoint_definitionContext* viewpoint_definition();

  class SYSMLV2FILE_EXPORT Viewpoint_usageContext : public antlr4::ParserRuleContext {
  public:
    Viewpoint_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_VIEWPOINT();
    Constraint_usage_declarationContext *constraint_usage_declaration();
    Requirement_bodyContext *requirement_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Viewpoint_usageContext* viewpoint_usage();

  class SYSMLV2FILE_EXPORT Rendering_definitionContext : public antlr4::ParserRuleContext {
  public:
    Rendering_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_definition_prefixContext *occurrence_definition_prefix();
    antlr4::tree::TerminalNode *KEYWORD_RENDERING();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    DefinitionContext *definition();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Rendering_definitionContext* rendering_definition();

  class SYSMLV2FILE_EXPORT Rendering_usageContext : public antlr4::ParserRuleContext {
  public:
    Rendering_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Occurrence_usage_prefixContext *occurrence_usage_prefix();
    antlr4::tree::TerminalNode *KEYWORD_RENDERING();
    UsageContext *usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Rendering_usageContext* rendering_usage();

  class SYSMLV2FILE_EXPORT Metadata_definitionContext : public antlr4::ParserRuleContext {
  public:
    Metadata_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_METADATA();
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    DefinitionContext *definition();
    antlr4::tree::TerminalNode *KEYWORD_ABSTRACT();
    std::vector<Definition_extension_keywordContext *> definition_extension_keyword();
    Definition_extension_keywordContext* definition_extension_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Metadata_definitionContext* metadata_definition();

  class SYSMLV2FILE_EXPORT Prefix_metadata_annotationContext : public antlr4::ParserRuleContext {
  public:
    Prefix_metadata_annotationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_HASHTAG();
    Prefix_metadata_usageContext *prefix_metadata_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Prefix_metadata_annotationContext* prefix_metadata_annotation();

  class SYSMLV2FILE_EXPORT Prefix_metadata_memberContext : public antlr4::ParserRuleContext {
  public:
    Prefix_metadata_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_HASHTAG();
    Prefix_metadata_usageContext *prefix_metadata_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Prefix_metadata_memberContext* prefix_metadata_member();

  class SYSMLV2FILE_EXPORT Prefix_metadata_usageContext : public antlr4::ParserRuleContext {
  public:
    Prefix_metadata_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_feature_typingContext *owned_feature_typing();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Prefix_metadata_usageContext* prefix_metadata_usage();

  class SYSMLV2FILE_EXPORT Metadata_usageContext : public antlr4::ParserRuleContext {
  public:
    Metadata_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Metadata_usage_declarationContext *metadata_usage_declaration();
    Metadata_bodyContext *metadata_body();
    antlr4::tree::TerminalNode *SYMBOL_AT();
    antlr4::tree::TerminalNode *KEYWORD_METADATA();
    std::vector<Usage_extention_keywordContext *> usage_extention_keyword();
    Usage_extention_keywordContext* usage_extention_keyword(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_ABOUT();
    std::vector<AnnotationContext *> annotation();
    AnnotationContext* annotation(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Metadata_usageContext* metadata_usage();

  class SYSMLV2FILE_EXPORT Metadata_usage_declarationContext : public antlr4::ParserRuleContext {
  public:
    Metadata_usage_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_feature_typingContext *owned_feature_typing();
    IdentificationContext *identification();
    Typed_by_operatorContext *typed_by_operator();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Metadata_usage_declarationContext* metadata_usage_declaration();

  class SYSMLV2FILE_EXPORT Metadata_bodyContext : public antlr4::ParserRuleContext {
  public:
    Metadata_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();
    std::vector<Metadata_body_usage_memberContext *> metadata_body_usage_member();
    Metadata_body_usage_memberContext* metadata_body_usage_member(size_t i);
    std::vector<Definition_memberContext *> definition_member();
    Definition_memberContext* definition_member(size_t i);
    std::vector<Alias_memberContext *> alias_member();
    Alias_memberContext* alias_member(size_t i);
    std::vector<Namespace_importContext *> namespace_import();
    Namespace_importContext* namespace_import(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Metadata_bodyContext* metadata_body();

  class SYSMLV2FILE_EXPORT Metadata_body_usage_memberContext : public antlr4::ParserRuleContext {
  public:
    Metadata_body_usage_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Metadata_body_usageContext *metadata_body_usage();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Metadata_body_usage_memberContext* metadata_body_usage_member();

  class SYSMLV2FILE_EXPORT Metadata_body_usageContext : public antlr4::ParserRuleContext {
  public:
    Metadata_body_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_redefinitionContext *owned_redefinition();
    Metadata_bodyContext *metadata_body();
    antlr4::tree::TerminalNode *KEYWORD_REF();
    antlr4::tree::TerminalNode *KEYWORD_FEATURE();
    Redefines_operatorContext *redefines_operator();
    Feature_specialization_partContext *feature_specialization_part();
    Value_partContext *value_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Metadata_body_usageContext* metadata_body_usage();

  class SYSMLV2FILE_EXPORT Extended_definitionContext : public antlr4::ParserRuleContext {
  public:
    Extended_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_DEF();
    DefinitionContext *definition();
    Basic_definition_prefixContext *basic_definition_prefix();
    std::vector<Definition_extension_keywordContext *> definition_extension_keyword();
    Definition_extension_keywordContext* definition_extension_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Extended_definitionContext* extended_definition();

  class SYSMLV2FILE_EXPORT Extended_usageContext : public antlr4::ParserRuleContext {
  public:
    Extended_usageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Unextended_usage_prefixContext *unextended_usage_prefix();
    UsageContext *usage();
    std::vector<Usage_extention_keywordContext *> usage_extention_keyword();
    Usage_extention_keywordContext* usage_extention_keyword(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Extended_usageContext* extended_usage();

  class SYSMLV2FILE_EXPORT Defined_byContext : public antlr4::ParserRuleContext {
  public:
    Defined_byContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_TYPED_BY();
    antlr4::tree::TerminalNode *KEYWORD_DEFINED();
    antlr4::tree::TerminalNode *KEYWORD_BY();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Defined_byContext* defined_by();

  class SYSMLV2FILE_EXPORT ElementsContext : public antlr4::ParserRuleContext {
  public:
    ElementsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Member_prefixContext *> member_prefix();
    Member_prefixContext* member_prefix(size_t i);
    std::vector<ElementContext *> element();
    ElementContext* element(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ElementsContext* elements();

  class SYSMLV2FILE_EXPORT Relationship_owned_elementsContext : public antlr4::ParserRuleContext {
  public:
    Relationship_owned_elementsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Relationship_owned_elementContext *> relationship_owned_element();
    Relationship_owned_elementContext* relationship_owned_element(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Relationship_owned_elementsContext* relationship_owned_elements();

  class SYSMLV2FILE_EXPORT Relationship_owned_elementContext : public antlr4::ParserRuleContext {
  public:
    Relationship_owned_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_related_elementContext *owned_related_element();
    Owned_annotationContext *owned_annotation();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Relationship_owned_elementContext* relationship_owned_element();

  class SYSMLV2FILE_EXPORT Owned_related_elementContext : public antlr4::ParserRuleContext {
  public:
    Owned_related_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Non_feature_elementContext *non_feature_element();
    Feature_elementContext *feature_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_related_elementContext* owned_related_element();

  class SYSMLV2FILE_EXPORT NamespaceContext : public antlr4::ParserRuleContext {
  public:
    NamespaceContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Namespace_declarationContext *namespace_declaration();
    Namespace_bodyContext *namespace_body();
    std::vector<Prefix_metadata_memberContext *> prefix_metadata_member();
    Prefix_metadata_memberContext* prefix_metadata_member(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  NamespaceContext* namespace_();

  class SYSMLV2FILE_EXPORT Namespace_declarationContext : public antlr4::ParserRuleContext {
  public:
    Namespace_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_NAMESPACE();
    IdentificationContext *identification();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Namespace_declarationContext* namespace_declaration();

  class SYSMLV2FILE_EXPORT Namespace_bodyContext : public antlr4::ParserRuleContext {
  public:
    Namespace_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Namespace_body_elementContext *namespace_body_element();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Namespace_bodyContext* namespace_body();

  class SYSMLV2FILE_EXPORT Namespace_body_elementsContext : public antlr4::ParserRuleContext {
  public:
    Namespace_body_elementsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    ElementsContext *elements();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Namespace_body_elementsContext* namespace_body_elements();

  class SYSMLV2FILE_EXPORT Namespace_body_elementContext : public antlr4::ParserRuleContext {
  public:
    Namespace_body_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Namespace_memberContext *namespace_member();
    Alias_memberContext *alias_member();
    Namespace_importContext *namespace_import();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Namespace_body_elementContext* namespace_body_element();

  class SYSMLV2FILE_EXPORT Member_prefixContext : public antlr4::ParserRuleContext {
  public:
    Member_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Visibility_indicatorContext *visibility_indicator();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Member_prefixContext* member_prefix();

  class SYSMLV2FILE_EXPORT Visibility_indicatorContext : public antlr4::ParserRuleContext {
  public:
    Visibility_indicatorContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_PUBLIC();
    antlr4::tree::TerminalNode *KEYWORD_PRIVATE();
    antlr4::tree::TerminalNode *KEYWORD_PROTECTED();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Visibility_indicatorContext* visibility_indicator();

  class SYSMLV2FILE_EXPORT Namespace_memberContext : public antlr4::ParserRuleContext {
  public:
    Namespace_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Non_feature_memberContext *non_feature_member();
    Namespace_feature_memberContext *namespace_feature_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Namespace_memberContext* namespace_member();

  class SYSMLV2FILE_EXPORT Non_feature_memberContext : public antlr4::ParserRuleContext {
  public:
    Non_feature_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Non_feature_elementContext *non_feature_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Non_feature_memberContext* non_feature_member();

  class SYSMLV2FILE_EXPORT Namespace_feature_memberContext : public antlr4::ParserRuleContext {
  public:
    Namespace_feature_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Feature_elementContext *feature_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Namespace_feature_memberContext* namespace_feature_member();

  class SYSMLV2FILE_EXPORT Namespace_importContext : public antlr4::ParserRuleContext {
  public:
    Namespace_importContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_IMPORT();
    Import_declarationContext *import_declaration();
    Relationship_bodyContext *relationship_body();
    Visibility_indicatorContext *visibility_indicator();
    antlr4::tree::TerminalNode *KEYWORD_ALL();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Namespace_importContext* namespace_import();

  class SYSMLV2FILE_EXPORT Import_declarationContext : public antlr4::ParserRuleContext {
  public:
    Import_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Membership_importContext *membership_import();
    Filter_packageContext *filter_package();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Import_declarationContext* import_declaration();

  class SYSMLV2FILE_EXPORT Membership_importContext : public antlr4::ParserRuleContext {
  public:
    Membership_importContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();
    antlr4::tree::TerminalNode *SYMBOL_DOUBLE_STAR();
    antlr4::tree::TerminalNode *SYMBOL_STAR();
    antlr4::tree::TerminalNode *SYMBOL_NAMESPACE_SUBSET();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Membership_importContext* membership_import();

  class SYSMLV2FILE_EXPORT Filter_packageContext : public antlr4::ParserRuleContext {
  public:
    Filter_packageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Membership_importContext *membership_import();
    Filter_package_memberContext *filter_package_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Filter_packageContext* filter_package();

  class SYSMLV2FILE_EXPORT Filter_package_memberContext : public antlr4::ParserRuleContext {
  public:
    Filter_package_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_SQUARE_BRACKET_OPEN();
    Owned_expressionContext *owned_expression();
    antlr4::tree::TerminalNode *SYMBOL_SQUARE_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Filter_package_memberContext* filter_package_member();

  class SYSMLV2FILE_EXPORT ElementContext : public antlr4::ParserRuleContext {
  public:
    ElementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Additional_optionsContext *additional_options();
    Annotating_elementContext *annotating_element();
    Non_feature_elementContext *non_feature_element();
    Feature_elementContext *feature_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ElementContext* element();

  class SYSMLV2FILE_EXPORT Non_feature_elementContext : public antlr4::ParserRuleContext {
  public:
    Non_feature_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    DependencyContext *dependency();
    TypeContext *type();
    ClassifierContext *classifier();
    Data_typeContext *data_type();
    NamespaceContext *namespace_();
    ClassContext *class_();
    StructureContext *structure();
    MetaclassContext *metaclass();
    AssociationContext *association();
    Association_structureContext *association_structure();
    InteractionContext *interaction();
    BehaviorContext *behavior();
    FunctionContext *function();
    PredicateContext *predicate();
    MultiplicityContext *multiplicity();
    PackageContext *package();
    Library_packageContext *library_package();
    SpecializationContext *specialization();
    ConjunctionContext *conjunction();
    SubclassificationContext *subclassification();
    DisjoiningContext *disjoining();
    Feature_invertingContext *feature_inverting();
    Feature_typingContext *feature_typing();
    SubsettingContext *subsetting();
    RedefinitionContext *redefinition();
    Type_featuringContext *type_featuring();
    Namespace_importContext *namespace_import();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Non_feature_elementContext* non_feature_element();

  class SYSMLV2FILE_EXPORT Feature_elementContext : public antlr4::ParserRuleContext {
  public:
    Feature_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    FeatureContext *feature();
    StepContext *step();
    ExpressionContext *expression();
    Boolean_expressionContext *boolean_expression();
    InvariantContext *invariant();
    ConnectorContext *connector();
    Binding_connectorContext *binding_connector();
    SuccessionContext *succession();
    Item_flowContext *item_flow();
    Succession_item_flowContext *succession_item_flow();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_elementContext* feature_element();

  class SYSMLV2FILE_EXPORT Additional_optionsContext : public antlr4::ParserRuleContext {
  public:
    Additional_optionsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Meta_assignmentContext *meta_assignment();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Additional_optionsContext* additional_options();

  class SYSMLV2FILE_EXPORT TypeContext : public antlr4::ParserRuleContext {
  public:
    TypeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Type_prefixContext *type_prefix();
    antlr4::tree::TerminalNode *KEYWORD_TYPE();
    Type_declarationContext *type_declaration();
    Type_bodyContext *type_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  TypeContext* type();

  class SYSMLV2FILE_EXPORT Type_prefixContext : public antlr4::ParserRuleContext {
  public:
    Type_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_ABSTRACT();
    std::vector<Prefix_metadata_memberContext *> prefix_metadata_member();
    Prefix_metadata_memberContext* prefix_metadata_member(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Type_prefixContext* type_prefix();

  class SYSMLV2FILE_EXPORT Type_declarationContext : public antlr4::ParserRuleContext {
  public:
    Type_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    IdentificationContext *identification();
    antlr4::tree::TerminalNode *KEYWORD_ALL();
    Multiplicity_boundsContext *multiplicity_bounds();
    std::vector<Specialization_partContext *> specialization_part();
    Specialization_partContext* specialization_part(size_t i);
    std::vector<Conjugation_partContext *> conjugation_part();
    Conjugation_partContext* conjugation_part(size_t i);
    std::vector<Type_relationship_partContext *> type_relationship_part();
    Type_relationship_partContext* type_relationship_part(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Type_declarationContext* type_declaration();

  class SYSMLV2FILE_EXPORT Specialization_partContext : public antlr4::ParserRuleContext {
  public:
    Specialization_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Specializes_operatorContext *specializes_operator();
    std::vector<Owned_specializationContext *> owned_specialization();
    Owned_specializationContext* owned_specialization(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Specialization_partContext* specialization_part();

  class SYSMLV2FILE_EXPORT Conjugation_partContext : public antlr4::ParserRuleContext {
  public:
    Conjugation_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Conjugates_operatorContext *conjugates_operator();
    Owned_conjugationContext *owned_conjugation();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Conjugation_partContext* conjugation_part();

  class SYSMLV2FILE_EXPORT Type_relationship_partContext : public antlr4::ParserRuleContext {
  public:
    Type_relationship_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Disjoining_partContext *disjoining_part();
    Unioning_partContext *unioning_part();
    Intersecting_partContext *intersecting_part();
    Differencing_partContext *differencing_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Type_relationship_partContext* type_relationship_part();

  class SYSMLV2FILE_EXPORT Disjoining_partContext : public antlr4::ParserRuleContext {
  public:
    Disjoining_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_DISJOINT();
    antlr4::tree::TerminalNode *KEYWORD_FROM();
    std::vector<Owned_disjoiningContext *> owned_disjoining();
    Owned_disjoiningContext* owned_disjoining(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Disjoining_partContext* disjoining_part();

  class SYSMLV2FILE_EXPORT Unioning_partContext : public antlr4::ParserRuleContext {
  public:
    Unioning_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_UNIONS();
    std::vector<UnioningContext *> unioning();
    UnioningContext* unioning(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Unioning_partContext* unioning_part();

  class SYSMLV2FILE_EXPORT Intersecting_partContext : public antlr4::ParserRuleContext {
  public:
    Intersecting_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_INTERSECTS();
    std::vector<IntersectingContext *> intersecting();
    IntersectingContext* intersecting(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Intersecting_partContext* intersecting_part();

  class SYSMLV2FILE_EXPORT Differencing_partContext : public antlr4::ParserRuleContext {
  public:
    Differencing_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_DIFFERENCES();
    std::vector<DifferencingContext *> differencing();
    DifferencingContext* differencing(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Differencing_partContext* differencing_part();

  class SYSMLV2FILE_EXPORT Type_bodyContext : public antlr4::ParserRuleContext {
  public:
    Type_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Type_body_elementsContext *type_body_elements();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Type_bodyContext* type_body();

  class SYSMLV2FILE_EXPORT Type_body_elementsContext : public antlr4::ParserRuleContext {
  public:
    Type_body_elementsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Type_body_elementContext *> type_body_element();
    Type_body_elementContext* type_body_element(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Type_body_elementsContext* type_body_elements();

  class SYSMLV2FILE_EXPORT Type_body_elementContext : public antlr4::ParserRuleContext {
  public:
    Type_body_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Type_feature_memberContext *type_feature_member();
    Member_prefixContext *member_prefix();
    ElementContext *element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Type_body_elementContext* type_body_element();

  class SYSMLV2FILE_EXPORT SpecializationContext : public antlr4::ParserRuleContext {
  public:
    SpecializationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_SUBTYPE();
    Specific_typeContext *specific_type();
    Specializes_operatorContext *specializes_operator();
    General_typeContext *general_type();
    Relationship_bodyContext *relationship_body();
    antlr4::tree::TerminalNode *KEYWORD_SPECIALIZATION();
    IdentificationContext *identification();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  SpecializationContext* specialization();

  class SYSMLV2FILE_EXPORT Owned_specializationContext : public antlr4::ParserRuleContext {
  public:
    Owned_specializationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    General_typeContext *general_type();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_specializationContext* owned_specialization();

  class SYSMLV2FILE_EXPORT Specific_typeContext : public antlr4::ParserRuleContext {
  public:
    Specific_typeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();
    Owned_feature_chainContext *owned_feature_chain();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Specific_typeContext* specific_type();

  class SYSMLV2FILE_EXPORT General_typeContext : public antlr4::ParserRuleContext {
  public:
    General_typeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();
    Owned_feature_chainContext *owned_feature_chain();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  General_typeContext* general_type();

  class SYSMLV2FILE_EXPORT ConjunctionContext : public antlr4::ParserRuleContext {
  public:
    ConjunctionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_CONJUGATE();
    Conjugates_operatorContext *conjugates_operator();
    Relationship_bodyContext *relationship_body();
    std::vector<Qualified_nameContext *> qualified_name();
    Qualified_nameContext* qualified_name(size_t i);
    std::vector<Feature_chainContext *> feature_chain();
    Feature_chainContext* feature_chain(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_CONJUGATION();
    IdentificationContext *identification();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ConjunctionContext* conjunction();

  class SYSMLV2FILE_EXPORT Owned_conjugationContext : public antlr4::ParserRuleContext {
  public:
    Owned_conjugationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();
    Feature_chainContext *feature_chain();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_conjugationContext* owned_conjugation();

  class SYSMLV2FILE_EXPORT DisjoiningContext : public antlr4::ParserRuleContext {
  public:
    DisjoiningContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_DISJOINT();
    antlr4::tree::TerminalNode *KEYWORD_FROM();
    Relationship_bodyContext *relationship_body();
    std::vector<Qualified_nameContext *> qualified_name();
    Qualified_nameContext* qualified_name(size_t i);
    std::vector<Feature_chainContext *> feature_chain();
    Feature_chainContext* feature_chain(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_DISJOINING();
    IdentificationContext *identification();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  DisjoiningContext* disjoining();

  class SYSMLV2FILE_EXPORT Owned_disjoiningContext : public antlr4::ParserRuleContext {
  public:
    Owned_disjoiningContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();
    Feature_chainContext *feature_chain();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_disjoiningContext* owned_disjoining();

  class SYSMLV2FILE_EXPORT UnioningContext : public antlr4::ParserRuleContext {
  public:
    UnioningContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();
    Owned_feature_chainContext *owned_feature_chain();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  UnioningContext* unioning();

  class SYSMLV2FILE_EXPORT IntersectingContext : public antlr4::ParserRuleContext {
  public:
    IntersectingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();
    Owned_feature_chainContext *owned_feature_chain();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  IntersectingContext* intersecting();

  class SYSMLV2FILE_EXPORT DifferencingContext : public antlr4::ParserRuleContext {
  public:
    DifferencingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();
    Owned_feature_chainContext *owned_feature_chain();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  DifferencingContext* differencing();

  class SYSMLV2FILE_EXPORT Feature_memberContext : public antlr4::ParserRuleContext {
  public:
    Feature_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Type_feature_memberContext *type_feature_member();
    Owned_feature_memberContext *owned_feature_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_memberContext* feature_member();

  class SYSMLV2FILE_EXPORT Type_feature_memberContext : public antlr4::ParserRuleContext {
  public:
    Type_feature_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    antlr4::tree::TerminalNode *KEYWORD_MEMBER();
    Feature_elementContext *feature_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Type_feature_memberContext* type_feature_member();

  class SYSMLV2FILE_EXPORT Owned_feature_memberContext : public antlr4::ParserRuleContext {
  public:
    Owned_feature_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    Feature_elementContext *feature_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_feature_memberContext* owned_feature_member();

  class SYSMLV2FILE_EXPORT ClassifierContext : public antlr4::ParserRuleContext {
  public:
    ClassifierContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_CLASSIFIER();
    Classifier_declarationContext *classifier_declaration();
    Type_bodyContext *type_body();
    Type_prefixContext *type_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ClassifierContext* classifier();

  class SYSMLV2FILE_EXPORT Classifier_declarationContext : public antlr4::ParserRuleContext {
  public:
    Classifier_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    IdentificationContext *identification();
    antlr4::tree::TerminalNode *KEYWORD_ALL();
    Multiplicity_boundsContext *multiplicity_bounds();
    Superclassing_partContext *superclassing_part();
    Conjugation_partContext *conjugation_part();
    std::vector<Type_relationship_partContext *> type_relationship_part();
    Type_relationship_partContext* type_relationship_part(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Classifier_declarationContext* classifier_declaration();

  class SYSMLV2FILE_EXPORT Superclassing_partContext : public antlr4::ParserRuleContext {
  public:
    Superclassing_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Specializes_operatorContext *specializes_operator();
    std::vector<Owned_subclassificationContext *> owned_subclassification();
    Owned_subclassificationContext* owned_subclassification(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Superclassing_partContext* superclassing_part();

  class SYSMLV2FILE_EXPORT SubclassificationContext : public antlr4::ParserRuleContext {
  public:
    SubclassificationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_SUBCLASSIFIER();
    std::vector<Qualified_nameContext *> qualified_name();
    Qualified_nameContext* qualified_name(size_t i);
    Specializes_operatorContext *specializes_operator();
    Relationship_bodyContext *relationship_body();
    antlr4::tree::TerminalNode *KEYWORD_SPECIALIZATION();
    IdentificationContext *identification();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  SubclassificationContext* subclassification();

  class SYSMLV2FILE_EXPORT Owned_subclassificationContext : public antlr4::ParserRuleContext {
  public:
    Owned_subclassificationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_subclassificationContext* owned_subclassification();

  class SYSMLV2FILE_EXPORT FeatureContext : public antlr4::ParserRuleContext {
  public:
    FeatureContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_prefixContext *feature_prefix();
    Type_bodyContext *type_body();
    antlr4::tree::TerminalNode *KEYWORD_FEATURE();
    Prefix_metadata_memberContext *prefix_metadata_member();
    Feature_declarationContext *feature_declaration();
    Value_partContext *value_part();
    Anonymous_featureContext *anonymous_feature();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  FeatureContext* feature();

  class SYSMLV2FILE_EXPORT Anonymous_featureContext : public antlr4::ParserRuleContext {
  public:
    Anonymous_featureContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_declarationContext *feature_declaration();
    Type_bodyContext *type_body();
    End_feature_prefixContext *end_feature_prefix();
    Basic_feature_prefixContext *basic_feature_prefix();
    Value_partContext *value_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Anonymous_featureContext* anonymous_feature();

  class SYSMLV2FILE_EXPORT Feature_prefixContext : public antlr4::ParserRuleContext {
  public:
    Feature_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    End_feature_prefixContext *end_feature_prefix();
    Basic_feature_prefixContext *basic_feature_prefix();
    std::vector<Prefix_metadata_memberContext *> prefix_metadata_member();
    Prefix_metadata_memberContext* prefix_metadata_member(size_t i);
    Owned_cross_feature_memberContext *owned_cross_feature_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_prefixContext* feature_prefix();

  class SYSMLV2FILE_EXPORT End_feature_prefixContext : public antlr4::ParserRuleContext {
  public:
    End_feature_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_END();
    antlr4::tree::TerminalNode *KEYWORD_CONST();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  End_feature_prefixContext* end_feature_prefix();

  class SYSMLV2FILE_EXPORT Basic_feature_prefixContext : public antlr4::ParserRuleContext {
  public:
    Basic_feature_prefixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_directionContext *feature_direction();
    antlr4::tree::TerminalNode *KEYWORD_DERIVED();
    antlr4::tree::TerminalNode *KEYWORD_ABSTRACT();
    antlr4::tree::TerminalNode *KEYWORD_COMPOSITE();
    antlr4::tree::TerminalNode *KEYWORD_PORTION();
    antlr4::tree::TerminalNode *KEYWORD_VAR();
    antlr4::tree::TerminalNode *KEYWORD_CONST();
    antlr4::tree::TerminalNode *KEYWORD_READONLY();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Basic_feature_prefixContext* basic_feature_prefix();

  class SYSMLV2FILE_EXPORT Feature_declarationContext : public antlr4::ParserRuleContext {
  public:
    Feature_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_identificationContext *feature_identification();
    Feature_specialization_partContext *feature_specialization_part();
    Conjugation_partContext *conjugation_part();
    antlr4::tree::TerminalNode *KEYWORD_ALL();
    std::vector<Feature_relationship_partContext *> feature_relationship_part();
    Feature_relationship_partContext* feature_relationship_part(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_declarationContext* feature_declaration();

  class SYSMLV2FILE_EXPORT Feature_relationship_partContext : public antlr4::ParserRuleContext {
  public:
    Feature_relationship_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Type_relationship_partContext *type_relationship_part();
    Chaining_partContext *chaining_part();
    Inverting_partContext *inverting_part();
    Type_featuring_partContext *type_featuring_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_relationship_partContext* feature_relationship_part();

  class SYSMLV2FILE_EXPORT Chaining_partContext : public antlr4::ParserRuleContext {
  public:
    Chaining_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_CHAINS();
    Owned_feature_chainingContext *owned_feature_chaining();
    Feature_chainContext *feature_chain();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Chaining_partContext* chaining_part();

  class SYSMLV2FILE_EXPORT Inverting_partContext : public antlr4::ParserRuleContext {
  public:
    Inverting_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_INVERSE();
    antlr4::tree::TerminalNode *KEYWORD_OF();
    Owned_feature_invertingContext *owned_feature_inverting();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Inverting_partContext* inverting_part();

  class SYSMLV2FILE_EXPORT Type_featuring_partContext : public antlr4::ParserRuleContext {
  public:
    Type_featuring_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_FEATURED();
    antlr4::tree::TerminalNode *KEYWORD_BY();
    std::vector<Owned_type_featuringContext *> owned_type_featuring();
    Owned_type_featuringContext* owned_type_featuring(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Type_featuring_partContext* type_featuring_part();

  class SYSMLV2FILE_EXPORT Feature_specialization_partContext : public antlr4::ParserRuleContext {
  public:
    Feature_specialization_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Feature_specializationContext *> feature_specialization();
    Feature_specializationContext* feature_specialization(size_t i);
    Multiplicity_partContext *multiplicity_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_specialization_partContext* feature_specialization_part();

  class SYSMLV2FILE_EXPORT Multiplicity_modifierContext : public antlr4::ParserRuleContext {
  public:
    Multiplicity_modifierContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_ORDERED();
    antlr4::tree::TerminalNode *KEYWORD_NONUNIQUE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Multiplicity_modifierContext* multiplicity_modifier();

  class SYSMLV2FILE_EXPORT Feature_specializationContext : public antlr4::ParserRuleContext {
  public:
    Feature_specializationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    TypingsContext *typings();
    SubsettingsContext *subsettings();
    ReferencesContext *references();
    CrossesContext *crosses();
    RedefinitionsContext *redefinitions();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_specializationContext* feature_specialization();

  class SYSMLV2FILE_EXPORT SubsettingsContext : public antlr4::ParserRuleContext {
  public:
    SubsettingsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    SubsetsContext *subsets();
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);
    std::vector<Owned_subsettingContext *> owned_subsetting();
    Owned_subsettingContext* owned_subsetting(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  SubsettingsContext* subsettings();

  class SYSMLV2FILE_EXPORT SubsetsContext : public antlr4::ParserRuleContext {
  public:
    SubsetsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Subsets_operatorContext *subsets_operator();
    Owned_subsettingContext *owned_subsetting();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  SubsetsContext* subsets();

  class SYSMLV2FILE_EXPORT ReferencesContext : public antlr4::ParserRuleContext {
  public:
    ReferencesContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    References_operatorContext *references_operator();
    Owned_reference_subsettingContext *owned_reference_subsetting();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ReferencesContext* references();

  class SYSMLV2FILE_EXPORT CrossesContext : public antlr4::ParserRuleContext {
  public:
    CrossesContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Crosses_operatorContext *crosses_operator();
    Owned_cross_subsettingContext *owned_cross_subsetting();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  CrossesContext* crosses();

  class SYSMLV2FILE_EXPORT RedefinitionsContext : public antlr4::ParserRuleContext {
  public:
    RedefinitionsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    RedefinesContext *redefines();
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);
    std::vector<Owned_redefinitionContext *> owned_redefinition();
    Owned_redefinitionContext* owned_redefinition(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  RedefinitionsContext* redefinitions();

  class SYSMLV2FILE_EXPORT RedefinesContext : public antlr4::ParserRuleContext {
  public:
    RedefinesContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Redefines_operatorContext *redefines_operator();
    Owned_redefinitionContext *owned_redefinition();
    Feature_directionContext *feature_direction();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  RedefinesContext* redefines();

  class SYSMLV2FILE_EXPORT Feature_typingContext : public antlr4::ParserRuleContext {
  public:
    Feature_typingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_TYPING();
    Qualified_nameContext *qualified_name();
    Typed_by_operatorContext *typed_by_operator();
    General_typeContext *general_type();
    Relationship_bodyContext *relationship_body();
    antlr4::tree::TerminalNode *KEYWORD_SPECIALIZATION();
    IdentificationContext *identification();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_typingContext* feature_typing();

  class SYSMLV2FILE_EXPORT Owned_feature_typingContext : public antlr4::ParserRuleContext {
  public:
    Owned_feature_typingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    General_typeContext *general_type();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_feature_typingContext* owned_feature_typing();

  class SYSMLV2FILE_EXPORT SubsettingContext : public antlr4::ParserRuleContext {
  public:
    SubsettingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Specific_typeContext *specific_type();
    Subsets_operatorContext *subsets_operator();
    General_typeContext *general_type();
    Relationship_bodyContext *relationship_body();
    antlr4::tree::TerminalNode *KEYWORD_SPECIALIZATION();
    IdentificationContext *identification();
    antlr4::tree::TerminalNode *KEYWORD_SUBSET();
    Multiplicity_partContext *multiplicity_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  SubsettingContext* subsetting();

  class SYSMLV2FILE_EXPORT Owned_subsettingContext : public antlr4::ParserRuleContext {
  public:
    Owned_subsettingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    General_typeContext *general_type();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_subsettingContext* owned_subsetting();

  class SYSMLV2FILE_EXPORT Owned_reference_subsettingContext : public antlr4::ParserRuleContext {
  public:
    Owned_reference_subsettingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    General_typeContext *general_type();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_reference_subsettingContext* owned_reference_subsetting();

  class SYSMLV2FILE_EXPORT Owned_cross_subsettingContext : public antlr4::ParserRuleContext {
  public:
    Owned_cross_subsettingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    General_typeContext *general_type();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_cross_subsettingContext* owned_cross_subsetting();

  class SYSMLV2FILE_EXPORT RedefinitionContext : public antlr4::ParserRuleContext {
  public:
    RedefinitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Redefines_operatorContext *redefines_operator();
    Qualified_nameContext *qualified_name();
    Relationship_bodyContext *relationship_body();
    Feature_directionContext *feature_direction();
    antlr4::tree::TerminalNode *KEYWORD_SPECIALIZATION();
    IdentificationContext *identification();
    antlr4::tree::TerminalNode *KEYWORD_REDEFINITION();
    Specific_typeContext *specific_type();
    Typed_byContext *typed_by();
    Multiplicity_partContext *multiplicity_part();
    SubsetsContext *subsets();
    Feature_assignmentContext *feature_assignment();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  RedefinitionContext* redefinition();

  class SYSMLV2FILE_EXPORT Owned_redefinitionContext : public antlr4::ParserRuleContext {
  public:
    Owned_redefinitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    General_typeContext *general_type();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_redefinitionContext* owned_redefinition();

  class SYSMLV2FILE_EXPORT Owned_feature_chainContext : public antlr4::ParserRuleContext {
  public:
    Owned_feature_chainContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_chainContext *feature_chain();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_feature_chainContext* owned_feature_chain();

  class SYSMLV2FILE_EXPORT Feature_chainContext : public antlr4::ParserRuleContext {
  public:
    Feature_chainContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Owned_feature_chainingContext *> owned_feature_chaining();
    Owned_feature_chainingContext* owned_feature_chaining(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_DOT();
    antlr4::tree::TerminalNode* SYMBOL_DOT(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_chainContext* feature_chain();

  class SYSMLV2FILE_EXPORT Owned_feature_chainingContext : public antlr4::ParserRuleContext {
  public:
    Owned_feature_chainingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_feature_chainingContext* owned_feature_chaining();

  class SYSMLV2FILE_EXPORT Feature_invertingContext : public antlr4::ParserRuleContext {
  public:
    Feature_invertingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_INVERSE();
    antlr4::tree::TerminalNode *KEYWORD_OF();
    Relationship_bodyContext *relationship_body();
    std::vector<Qualified_nameContext *> qualified_name();
    Qualified_nameContext* qualified_name(size_t i);
    std::vector<Owned_feature_chainContext *> owned_feature_chain();
    Owned_feature_chainContext* owned_feature_chain(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_INVERTING();
    IdentificationContext *identification();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_invertingContext* feature_inverting();

  class SYSMLV2FILE_EXPORT Owned_feature_invertingContext : public antlr4::ParserRuleContext {
  public:
    Owned_feature_invertingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();
    Owned_feature_chainContext *owned_feature_chain();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_feature_invertingContext* owned_feature_inverting();

  class SYSMLV2FILE_EXPORT Type_featuringContext : public antlr4::ParserRuleContext {
  public:
    Type_featuringContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_FEATURING();
    std::vector<Qualified_nameContext *> qualified_name();
    Qualified_nameContext* qualified_name(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_BY();
    Relationship_bodyContext *relationship_body();
    IdentificationContext *identification();
    antlr4::tree::TerminalNode *KEYWORD_OF();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Type_featuringContext* type_featuring();

  class SYSMLV2FILE_EXPORT Owned_type_featuringContext : public antlr4::ParserRuleContext {
  public:
    Owned_type_featuringContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_type_featuringContext* owned_type_featuring();

  class SYSMLV2FILE_EXPORT Data_typeContext : public antlr4::ParserRuleContext {
  public:
    Data_typeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Type_prefixContext *type_prefix();
    antlr4::tree::TerminalNode *KEYWORD_DATATYPE();
    Classifier_declarationContext *classifier_declaration();
    Type_bodyContext *type_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Data_typeContext* data_type();

  class SYSMLV2FILE_EXPORT ClassContext : public antlr4::ParserRuleContext {
  public:
    ClassContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Type_prefixContext *type_prefix();
    antlr4::tree::TerminalNode *KEYWORD_CLASS();
    Classifier_declarationContext *classifier_declaration();
    Type_bodyContext *type_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ClassContext* class_();

  class SYSMLV2FILE_EXPORT StructureContext : public antlr4::ParserRuleContext {
  public:
    StructureContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_STRUCT();
    Classifier_declarationContext *classifier_declaration();
    Type_bodyContext *type_body();
    Type_prefixContext *type_prefix();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  StructureContext* structure();

  class SYSMLV2FILE_EXPORT AssociationContext : public antlr4::ParserRuleContext {
  public:
    AssociationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Type_prefixContext *type_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ASSOC();
    Classifier_declarationContext *classifier_declaration();
    Type_bodyContext *type_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  AssociationContext* association();

  class SYSMLV2FILE_EXPORT Association_structureContext : public antlr4::ParserRuleContext {
  public:
    Association_structureContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Type_prefixContext *type_prefix();
    antlr4::tree::TerminalNode *KEYWORD_ASSOC();
    antlr4::tree::TerminalNode *KEYWORD_STRUCT();
    Classifier_declarationContext *classifier_declaration();
    Type_bodyContext *type_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Association_structureContext* association_structure();

  class SYSMLV2FILE_EXPORT ConnectorContext : public antlr4::ParserRuleContext {
  public:
    ConnectorContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_prefixContext *feature_prefix();
    antlr4::tree::TerminalNode *KEYWORD_CONNECTOR();
    Type_bodyContext *type_body();
    Connector_declarationContext *connector_declaration();
    Feature_declarationContext *feature_declaration();
    Value_partContext *value_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ConnectorContext* connector();

  class SYSMLV2FILE_EXPORT Connector_declarationContext : public antlr4::ParserRuleContext {
  public:
    Connector_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Binary_connector_declarationContext *binary_connector_declaration();
    Nary_connector_declarationContext *nary_connector_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Connector_declarationContext* connector_declaration();

  class SYSMLV2FILE_EXPORT Binary_connector_declarationContext : public antlr4::ParserRuleContext {
  public:
    Binary_connector_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Connector_end_memberContext *> connector_end_member();
    Connector_end_memberContext* connector_end_member(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_TO();
    antlr4::tree::TerminalNode *KEYWORD_FROM();
    antlr4::tree::TerminalNode *KEYWORD_ALL();
    Feature_declarationContext *feature_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Binary_connector_declarationContext* binary_connector_declaration();

  class SYSMLV2FILE_EXPORT Nary_connector_declarationContext : public antlr4::ParserRuleContext {
  public:
    Nary_connector_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_OPEN();
    std::vector<Connector_end_memberContext *> connector_end_member();
    Connector_end_memberContext* connector_end_member(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_CLOSE();
    Feature_declarationContext *feature_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Nary_connector_declarationContext* nary_connector_declaration();

  class SYSMLV2FILE_EXPORT Binding_connectorContext : public antlr4::ParserRuleContext {
  public:
    Binding_connectorContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_prefixContext *feature_prefix();
    antlr4::tree::TerminalNode *KEYWORD_BINDING();
    Binding_connector_declarationContext *binding_connector_declaration();
    Type_bodyContext *type_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Binding_connectorContext* binding_connector();

  class SYSMLV2FILE_EXPORT Binding_connector_declarationContext : public antlr4::ParserRuleContext {
  public:
    Binding_connector_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_declarationContext *feature_declaration();
    antlr4::tree::TerminalNode *KEYWORD_OF();
    std::vector<Connector_end_memberContext *> connector_end_member();
    Connector_end_memberContext* connector_end_member(size_t i);
    antlr4::tree::TerminalNode *SYMBOL_ASSIGN();
    antlr4::tree::TerminalNode *KEYWORD_ALL();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Binding_connector_declarationContext* binding_connector_declaration();

  class SYSMLV2FILE_EXPORT SuccessionContext : public antlr4::ParserRuleContext {
  public:
    SuccessionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_prefixContext *feature_prefix();
    antlr4::tree::TerminalNode *KEYWORD_SUCCESSION();
    Succession_declarationContext *succession_declaration();
    Type_bodyContext *type_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  SuccessionContext* succession();

  class SYSMLV2FILE_EXPORT Succession_declarationContext : public antlr4::ParserRuleContext {
  public:
    Succession_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_declarationContext *feature_declaration();
    antlr4::tree::TerminalNode *KEYWORD_FIRST();
    std::vector<Connector_end_memberContext *> connector_end_member();
    Connector_end_memberContext* connector_end_member(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_THEN();
    antlr4::tree::TerminalNode *KEYWORD_ALL();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Succession_declarationContext* succession_declaration();

  class SYSMLV2FILE_EXPORT BehaviorContext : public antlr4::ParserRuleContext {
  public:
    BehaviorContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Type_prefixContext *type_prefix();
    antlr4::tree::TerminalNode *KEYWORD_BEHAVIOR();
    Classifier_declarationContext *classifier_declaration();
    Type_bodyContext *type_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  BehaviorContext* behavior();

  class SYSMLV2FILE_EXPORT StepContext : public antlr4::ParserRuleContext {
  public:
    StepContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_prefixContext *feature_prefix();
    antlr4::tree::TerminalNode *KEYWORD_STEP();
    Feature_declarationContext *feature_declaration();
    Type_bodyContext *type_body();
    Value_partContext *value_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  StepContext* step();

  class SYSMLV2FILE_EXPORT FunctionContext : public antlr4::ParserRuleContext {
  public:
    FunctionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Type_prefixContext *type_prefix();
    antlr4::tree::TerminalNode *KEYWORD_FUNCTION();
    Classifier_declarationContext *classifier_declaration();
    Function_bodyContext *function_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  FunctionContext* function();

  class SYSMLV2FILE_EXPORT Function_bodyContext : public antlr4::ParserRuleContext {
  public:
    Function_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_OPEN();
    Function_body_partContext *function_body_part();
    antlr4::tree::TerminalNode *SYMBOL_CURLY_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Function_bodyContext* function_body();

  class SYSMLV2FILE_EXPORT Function_body_partContext : public antlr4::ParserRuleContext {
  public:
    Function_body_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Type_body_elementContext *> type_body_element();
    Type_body_elementContext* type_body_element(size_t i);
    std::vector<Return_feature_memberContext *> return_feature_member();
    Return_feature_memberContext* return_feature_member(size_t i);
    Result_expression_memberContext *result_expression_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Function_body_partContext* function_body_part();

  class SYSMLV2FILE_EXPORT Return_feature_memberContext : public antlr4::ParserRuleContext {
  public:
    Return_feature_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    antlr4::tree::TerminalNode *KEYWORD_RETURN();
    Feature_elementContext *feature_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Return_feature_memberContext* return_feature_member();

  class SYSMLV2FILE_EXPORT ExpressionContext : public antlr4::ParserRuleContext {
  public:
    ExpressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_prefixContext *feature_prefix();
    antlr4::tree::TerminalNode *KEYWORD_EXPR();
    Feature_declarationContext *feature_declaration();
    Function_bodyContext *function_body();
    Value_partContext *value_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ExpressionContext* expression();

  class SYSMLV2FILE_EXPORT PredicateContext : public antlr4::ParserRuleContext {
  public:
    PredicateContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Type_prefixContext *type_prefix();
    antlr4::tree::TerminalNode *KEYWORD_PREDICATE();
    Classifier_declarationContext *classifier_declaration();
    Function_bodyContext *function_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  PredicateContext* predicate();

  class SYSMLV2FILE_EXPORT Boolean_expressionContext : public antlr4::ParserRuleContext {
  public:
    Boolean_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_prefixContext *feature_prefix();
    antlr4::tree::TerminalNode *KEYWORD_BOOL();
    Feature_declarationContext *feature_declaration();
    Function_bodyContext *function_body();
    Value_partContext *value_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Boolean_expressionContext* boolean_expression();

  class SYSMLV2FILE_EXPORT InvariantContext : public antlr4::ParserRuleContext {
  public:
    InvariantContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_prefixContext *feature_prefix();
    antlr4::tree::TerminalNode *KEYWORD_INV();
    Function_bodyContext *function_body();
    Feature_declarationContext *feature_declaration();
    Value_partContext *value_part();
    antlr4::tree::TerminalNode *KEYWORD_TRUE();
    antlr4::tree::TerminalNode *KEYWORD_FALSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  InvariantContext* invariant();

  class SYSMLV2FILE_EXPORT Owned_expression_reference_memberContext : public antlr4::ParserRuleContext {
  public:
    Owned_expression_reference_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_expression_referenceContext *owned_expression_reference();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_expression_reference_memberContext* owned_expression_reference_member();

  class SYSMLV2FILE_EXPORT Owned_expression_referenceContext : public antlr4::ParserRuleContext {
  public:
    Owned_expression_referenceContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_expression_memberContext *owned_expression_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_expression_referenceContext* owned_expression_reference();

  class SYSMLV2FILE_EXPORT Owned_expression_memberContext : public antlr4::ParserRuleContext {
  public:
    Owned_expression_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_expressionContext *owned_expression();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_expression_memberContext* owned_expression_member();

  class SYSMLV2FILE_EXPORT Owned_expressionContext : public antlr4::ParserRuleContext {
  public:
    Owned_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
   
    Owned_expressionContext() = default;
    void copyFrom(Owned_expressionContext *context);
    using antlr4::ParserRuleContext::copyFrom;

    virtual size_t getRuleIndex() const override;

   
  };

  class SYSMLV2FILE_EXPORT SelectExprContext : public Owned_expressionContext {
  public:
    SelectExprContext(Owned_expressionContext *ctx);

    Owned_expressionContext *owned_expression();
    antlr4::tree::TerminalNode *SYMBOL_DOT_QUESTION();
    Body_expressionContext *body_expression();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class SYSMLV2FILE_EXPORT CollectExprContext : public Owned_expressionContext {
  public:
    CollectExprContext(Owned_expressionContext *ctx);

    Owned_expressionContext *owned_expression();
    antlr4::tree::TerminalNode *SYMBOL_DOT();
    Body_expressionContext *body_expression();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class SYSMLV2FILE_EXPORT BinaryExprContext : public Owned_expressionContext {
  public:
    BinaryExprContext(Owned_expressionContext *ctx);

    antlr4::Token *op = nullptr;
    std::vector<Owned_expressionContext *> owned_expression();
    Owned_expressionContext* owned_expression(size_t i);
    antlr4::tree::TerminalNode *SYMBOL_DOUBLE_STAR();
    antlr4::tree::TerminalNode *SYMBOL_UPPER();
    antlr4::tree::TerminalNode *SYMBOL_STAR();
    antlr4::tree::TerminalNode *SYMBOL_SLASH();
    antlr4::tree::TerminalNode *SYMBOL_MOD();
    antlr4::tree::TerminalNode *SYMBOL_PLUS();
    antlr4::tree::TerminalNode *SYMBOL_MINUS();
    antlr4::tree::TerminalNode *SYMBOL_DDOT();
    antlr4::tree::TerminalNode *SYMBOL_GREATER();
    antlr4::tree::TerminalNode *SYMBOL_SMALLER();
    antlr4::tree::TerminalNode *SYMBOL_GREATER_EQUALS();
    antlr4::tree::TerminalNode *SYMBOL_SMALLER_EQUAL();
    antlr4::tree::TerminalNode *SYMBOL_EQUALS();
    antlr4::tree::TerminalNode *SYMBOL_NOT_EQUALS();
    antlr4::tree::TerminalNode *SYMBOL_IFF_EQUALS();
    antlr4::tree::TerminalNode *SYMBOL_IFF_NOT_EQUALS();
    antlr4::tree::TerminalNode *SYMBOL_AND();
    antlr4::tree::TerminalNode *KEYWORD_AND();
    antlr4::tree::TerminalNode *KEYWORD_XOR();
    antlr4::tree::TerminalNode *SYMBOL_VERTICAL_LINE();
    antlr4::tree::TerminalNode *KEYWORD_OR();
    antlr4::tree::TerminalNode *KEYWORD_IMPLIES();
    antlr4::tree::TerminalNode *SYMBOL_DQUESTION();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class SYSMLV2FILE_EXPORT ExtentExprContext : public Owned_expressionContext {
  public:
    ExtentExprContext(Owned_expressionContext *ctx);

    antlr4::tree::TerminalNode *KEYWORD_ALL();
    Type_reference_memberContext *type_reference_member();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class SYSMLV2FILE_EXPORT ConditionalExprContext : public Owned_expressionContext {
  public:
    ConditionalExprContext(Owned_expressionContext *ctx);

    antlr4::tree::TerminalNode *KEYWORD_IF();
    std::vector<Owned_expressionContext *> owned_expression();
    Owned_expressionContext* owned_expression(size_t i);
    antlr4::tree::TerminalNode *SYMBOL_QUESTION();
    antlr4::tree::TerminalNode *KEYWORD_ELSE();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class SYSMLV2FILE_EXPORT UnaryExprContext : public Owned_expressionContext {
  public:
    UnaryExprContext(Owned_expressionContext *ctx);

    antlr4::Token *op = nullptr;
    Owned_expressionContext *owned_expression();
    antlr4::tree::TerminalNode *SYMBOL_PLUS();
    antlr4::tree::TerminalNode *SYMBOL_MINUS();
    antlr4::tree::TerminalNode *SYMBOL_CONJUGATES();
    antlr4::tree::TerminalNode *KEYWORD_NOT();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class SYSMLV2FILE_EXPORT IndexExprContext : public Owned_expressionContext {
  public:
    IndexExprContext(Owned_expressionContext *ctx);

    Owned_expressionContext *owned_expression();
    antlr4::tree::TerminalNode *SYMBOL_HASHTAG();
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_OPEN();
    Sequence_expression_list_memberContext *sequence_expression_list_member();
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_CLOSE();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class SYSMLV2FILE_EXPORT BaseExprContext : public Owned_expressionContext {
  public:
    BaseExprContext(Owned_expressionContext *ctx);

    Base_expressionContext *base_expression();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class SYSMLV2FILE_EXPORT FeatureChainExprContext : public Owned_expressionContext {
  public:
    FeatureChainExprContext(Owned_expressionContext *ctx);

    Owned_expressionContext *owned_expression();
    antlr4::tree::TerminalNode *SYMBOL_DOT();
    Feature_reference_memberContext *feature_reference_member();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class SYSMLV2FILE_EXPORT BracketExprContext : public Owned_expressionContext {
  public:
    BracketExprContext(Owned_expressionContext *ctx);

    Owned_expressionContext *owned_expression();
    antlr4::tree::TerminalNode *SYMBOL_SQUARE_BRACKET_OPEN();
    Sequence_expression_list_memberContext *sequence_expression_list_member();
    antlr4::tree::TerminalNode *SYMBOL_SQUARE_BRACKET_CLOSE();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class SYSMLV2FILE_EXPORT MetaclassificationExprContext : public Owned_expressionContext {
  public:
    MetaclassificationExprContext(Owned_expressionContext *ctx);

    antlr4::Token *op = nullptr;
    Owned_expressionContext *owned_expression();
    Type_reference_memberContext *type_reference_member();
    antlr4::tree::TerminalNode *SYMBOL_ATAT();
    Type_result_memberContext *type_result_member();
    antlr4::tree::TerminalNode *KEYWORD_META();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class SYSMLV2FILE_EXPORT ClassificationExprContext : public Owned_expressionContext {
  public:
    ClassificationExprContext(Owned_expressionContext *ctx);

    antlr4::Token *op = nullptr;
    Type_reference_memberContext *type_reference_member();
    antlr4::tree::TerminalNode *KEYWORD_ISTYPE();
    antlr4::tree::TerminalNode *KEYWORD_HASTYPE();
    antlr4::tree::TerminalNode *SYMBOL_AT();
    antlr4::tree::TerminalNode *KEYWORD_AS();
    Owned_expressionContext *owned_expression();
    Type_result_memberContext *type_result_member();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class SYSMLV2FILE_EXPORT SequenceExprContext : public Owned_expressionContext {
  public:
    SequenceExprContext(Owned_expressionContext *ctx);

    Sequence_expressionContext *sequence_expression();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class SYSMLV2FILE_EXPORT FunctionOperationExprContext : public Owned_expressionContext {
  public:
    FunctionOperationExprContext(Owned_expressionContext *ctx);

    Owned_expressionContext *owned_expression();
    antlr4::tree::TerminalNode *SYMBOL_ARROW();
    Reference_typingContext *reference_typing();
    Function_operation_argumentsContext *function_operation_arguments();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  Owned_expressionContext* owned_expression();
  Owned_expressionContext* owned_expression(int precedence);
  class SYSMLV2FILE_EXPORT Function_operation_argumentsContext : public antlr4::ParserRuleContext {
  public:
    Function_operation_argumentsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Body_expressionContext *body_expression();
    Function_referenceContext *function_reference();
    Argument_listContext *argument_list();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Function_operation_argumentsContext* function_operation_arguments();

  class SYSMLV2FILE_EXPORT Type_reference_memberContext : public antlr4::ParserRuleContext {
  public:
    Type_reference_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Type_referenceContext *type_reference();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Type_reference_memberContext* type_reference_member();

  class SYSMLV2FILE_EXPORT Type_result_memberContext : public antlr4::ParserRuleContext {
  public:
    Type_result_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Type_referenceContext *type_reference();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Type_result_memberContext* type_result_member();

  class SYSMLV2FILE_EXPORT Type_referenceContext : public antlr4::ParserRuleContext {
  public:
    Type_referenceContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Reference_typingContext *reference_typing();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Type_referenceContext* type_reference();

  class SYSMLV2FILE_EXPORT Reference_typingContext : public antlr4::ParserRuleContext {
  public:
    Reference_typingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Reference_typingContext* reference_typing();

  class SYSMLV2FILE_EXPORT Sequence_expressionContext : public antlr4::ParserRuleContext {
  public:
    Sequence_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_OPEN();
    Sequence_expression_listContext *sequence_expression_list();
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Sequence_expressionContext* sequence_expression();

  class SYSMLV2FILE_EXPORT Sequence_expression_listContext : public antlr4::ParserRuleContext {
  public:
    Sequence_expression_listContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Owned_expression_memberContext *> owned_expression_member();
    Owned_expression_memberContext* owned_expression_member(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Sequence_expression_listContext* sequence_expression_list();

  class SYSMLV2FILE_EXPORT Sequence_expression_list_memberContext : public antlr4::ParserRuleContext {
  public:
    Sequence_expression_list_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Sequence_expression_listContext *sequence_expression_list();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Sequence_expression_list_memberContext* sequence_expression_list_member();

  class SYSMLV2FILE_EXPORT Function_referenceContext : public antlr4::ParserRuleContext {
  public:
    Function_referenceContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Reference_typingContext *reference_typing();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Function_referenceContext* function_reference();

  class SYSMLV2FILE_EXPORT Base_expressionContext : public antlr4::ParserRuleContext {
  public:
    Base_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Invocation_expressionContext *invocation_expression();
    Constructor_expressionContext *constructor_expression();
    Null_expressionContext *null_expression();
    Literal_expressionContext *literal_expression();
    Metadata_access_expressionContext *metadata_access_expression();
    Feature_reference_expressionContext *feature_reference_expression();
    Body_expressionContext *body_expression();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Base_expressionContext* base_expression();

  class SYSMLV2FILE_EXPORT Null_expressionContext : public antlr4::ParserRuleContext {
  public:
    Null_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_NULL();
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_CLOSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Null_expressionContext* null_expression();

  class SYSMLV2FILE_EXPORT Feature_reference_expressionContext : public antlr4::ParserRuleContext {
  public:
    Feature_reference_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_reference_memberContext *feature_reference_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_reference_expressionContext* feature_reference_expression();

  class SYSMLV2FILE_EXPORT Feature_reference_memberContext : public antlr4::ParserRuleContext {
  public:
    Feature_reference_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_referenceContext *feature_reference();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_reference_memberContext* feature_reference_member();

  class SYSMLV2FILE_EXPORT Feature_referenceContext : public antlr4::ParserRuleContext {
  public:
    Feature_referenceContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_referenceContext* feature_reference();

  class SYSMLV2FILE_EXPORT Metadata_access_expressionContext : public antlr4::ParserRuleContext {
  public:
    Metadata_access_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();
    antlr4::tree::TerminalNode *SYMBOL_DOT();
    antlr4::tree::TerminalNode *KEYWORD_METADATA();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Metadata_access_expressionContext* metadata_access_expression();

  class SYSMLV2FILE_EXPORT Invocation_expressionContext : public antlr4::ParserRuleContext {
  public:
    Invocation_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Internal_invocation_expressionContext *internal_invocation_expression();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Invocation_expressionContext* invocation_expression();

  class SYSMLV2FILE_EXPORT Internal_invocation_expressionContext : public antlr4::ParserRuleContext {
  public:
    Internal_invocation_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_feature_typingContext *owned_feature_typing();
    Argument_listContext *argument_list();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Internal_invocation_expressionContext* internal_invocation_expression();

  class SYSMLV2FILE_EXPORT Constructor_expressionContext : public antlr4::ParserRuleContext {
  public:
    Constructor_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_NEW();
    Owned_feature_typingContext *owned_feature_typing();
    Argument_listContext *argument_list();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Constructor_expressionContext* constructor_expression();

  class SYSMLV2FILE_EXPORT Argument_listContext : public antlr4::ParserRuleContext {
  public:
    Argument_listContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_OPEN();
    antlr4::tree::TerminalNode *SYMBOL_ROUND_BRACKET_CLOSE();
    Named_argument_listContext *named_argument_list();
    Positional_argument_listContext *positional_argument_list();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Argument_listContext* argument_list();

  class SYSMLV2FILE_EXPORT Positional_argument_listContext : public antlr4::ParserRuleContext {
  public:
    Positional_argument_listContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Owned_expressionContext *> owned_expression();
    Owned_expressionContext* owned_expression(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Positional_argument_listContext* positional_argument_list();

  class SYSMLV2FILE_EXPORT Named_argument_listContext : public antlr4::ParserRuleContext {
  public:
    Named_argument_listContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Named_argument_memberContext *> named_argument_member();
    Named_argument_memberContext* named_argument_member(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Named_argument_listContext* named_argument_list();

  class SYSMLV2FILE_EXPORT Named_argument_memberContext : public antlr4::ParserRuleContext {
  public:
    Named_argument_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Named_argumentContext *named_argument();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Named_argument_memberContext* named_argument_member();

  class SYSMLV2FILE_EXPORT Named_argumentContext : public antlr4::ParserRuleContext {
  public:
    Named_argumentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Parameter_redefinitionContext *parameter_redefinition();
    antlr4::tree::TerminalNode *SYMBOL_ASSIGN();
    Owned_expressionContext *owned_expression();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Named_argumentContext* named_argument();

  class SYSMLV2FILE_EXPORT Parameter_redefinitionContext : public antlr4::ParserRuleContext {
  public:
    Parameter_redefinitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Parameter_redefinitionContext* parameter_redefinition();

  class SYSMLV2FILE_EXPORT Body_expressionContext : public antlr4::ParserRuleContext {
  public:
    Body_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Expression_body_memberContext *expression_body_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Body_expressionContext* body_expression();

  class SYSMLV2FILE_EXPORT Expression_body_memberContext : public antlr4::ParserRuleContext {
  public:
    Expression_body_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Expression_bodyContext *expression_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Expression_body_memberContext* expression_body_member();

  class SYSMLV2FILE_EXPORT Literal_expressionContext : public antlr4::ParserRuleContext {
  public:
    Literal_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_TRUE();
    antlr4::tree::TerminalNode *KEYWORD_FALSE();
    Literal_stringContext *literal_string();
    Literal_integerContext *literal_integer();
    Literal_realContext *literal_real();
    Literal_infinityContext *literal_infinity();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Literal_expressionContext* literal_expression();

  class SYSMLV2FILE_EXPORT Literal_booleanContext : public antlr4::ParserRuleContext {
  public:
    Literal_booleanContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Boolean_valueContext *boolean_value();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Literal_booleanContext* literal_boolean();

  class SYSMLV2FILE_EXPORT Boolean_valueContext : public antlr4::ParserRuleContext {
  public:
    Boolean_valueContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_TRUE();
    antlr4::tree::TerminalNode *KEYWORD_FALSE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Boolean_valueContext* boolean_value();

  class SYSMLV2FILE_EXPORT Literal_stringContext : public antlr4::ParserRuleContext {
  public:
    Literal_stringContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *STRING_VALUE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Literal_stringContext* literal_string();

  class SYSMLV2FILE_EXPORT Literal_integerContext : public antlr4::ParserRuleContext {
  public:
    Literal_integerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *DECIMAL_VALUE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Literal_integerContext* literal_integer();

  class SYSMLV2FILE_EXPORT Literal_realContext : public antlr4::ParserRuleContext {
  public:
    Literal_realContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Real_valueContext *real_value();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Literal_realContext* literal_real();

  class SYSMLV2FILE_EXPORT Real_valueContext : public antlr4::ParserRuleContext {
  public:
    Real_valueContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_DOT();
    std::vector<antlr4::tree::TerminalNode *> DECIMAL_VALUE();
    antlr4::tree::TerminalNode* DECIMAL_VALUE(size_t i);
    antlr4::tree::TerminalNode *EXPONENTIAL_VALUE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Real_valueContext* real_value();

  class SYSMLV2FILE_EXPORT Literal_infinityContext : public antlr4::ParserRuleContext {
  public:
    Literal_infinityContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_STAR();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Literal_infinityContext* literal_infinity();

  class SYSMLV2FILE_EXPORT InteractionContext : public antlr4::ParserRuleContext {
  public:
    InteractionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Type_prefixContext *type_prefix();
    antlr4::tree::TerminalNode *KEYWORD_INTERACTION();
    Classifier_declarationContext *classifier_declaration();
    Type_bodyContext *type_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  InteractionContext* interaction();

  class SYSMLV2FILE_EXPORT Item_flowContext : public antlr4::ParserRuleContext {
  public:
    Item_flowContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_prefixContext *feature_prefix();
    antlr4::tree::TerminalNode *KEYWORD_FLOW();
    Item_flow_declarationContext *item_flow_declaration();
    Type_bodyContext *type_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Item_flowContext* item_flow();

  class SYSMLV2FILE_EXPORT Succession_item_flowContext : public antlr4::ParserRuleContext {
  public:
    Succession_item_flowContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_prefixContext *feature_prefix();
    antlr4::tree::TerminalNode *KEYWORD_SUCCESSION();
    antlr4::tree::TerminalNode *KEYWORD_FLOW();
    Item_flow_declarationContext *item_flow_declaration();
    Type_bodyContext *type_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Succession_item_flowContext* succession_item_flow();

  class SYSMLV2FILE_EXPORT Item_flow_declarationContext : public antlr4::ParserRuleContext {
  public:
    Item_flow_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_declarationContext *feature_declaration();
    std::vector<Item_flow_end_memberContext *> item_flow_end_member();
    Item_flow_end_memberContext* item_flow_end_member(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_TO();
    Value_partContext *value_part();
    antlr4::tree::TerminalNode *KEYWORD_OF();
    Item_feature_memberContext *item_feature_member();
    antlr4::tree::TerminalNode *KEYWORD_FROM();
    antlr4::tree::TerminalNode *KEYWORD_ALL();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Item_flow_declarationContext* item_flow_declaration();

  class SYSMLV2FILE_EXPORT Item_feature_memberContext : public antlr4::ParserRuleContext {
  public:
    Item_feature_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Item_featureContext *item_feature();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Item_feature_memberContext* item_feature_member();

  class SYSMLV2FILE_EXPORT Item_featureContext : public antlr4::ParserRuleContext {
  public:
    Item_featureContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    IdentificationContext *identification();
    Item_feature_specialization_partContext *item_feature_specialization_part();
    Value_partContext *value_part();
    Owned_feature_typingContext *owned_feature_typing();
    Multiplicity_boundsContext *multiplicity_bounds();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Item_featureContext* item_feature();

  class SYSMLV2FILE_EXPORT Item_feature_specialization_partContext : public antlr4::ParserRuleContext {
  public:
    Item_feature_specialization_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Multiplicity_partContext *multiplicity_part();
    std::vector<Feature_specializationContext *> feature_specialization();
    Feature_specializationContext* feature_specialization(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Item_feature_specialization_partContext* item_feature_specialization_part();

  class SYSMLV2FILE_EXPORT Item_flow_end_memberContext : public antlr4::ParserRuleContext {
  public:
    Item_flow_end_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Item_flow_endContext *item_flow_end();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Item_flow_end_memberContext* item_flow_end_member();

  class SYSMLV2FILE_EXPORT Item_flow_endContext : public antlr4::ParserRuleContext {
  public:
    Item_flow_endContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Item_flow_feature_memberContext *item_flow_feature_member();
    Owned_reference_subsettingContext *owned_reference_subsetting();
    antlr4::tree::TerminalNode *SYMBOL_DOT();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Item_flow_endContext* item_flow_end();

  class SYSMLV2FILE_EXPORT Item_flow_feature_memberContext : public antlr4::ParserRuleContext {
  public:
    Item_flow_feature_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Item_flow_featureContext *item_flow_feature();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Item_flow_feature_memberContext* item_flow_feature_member();

  class SYSMLV2FILE_EXPORT Item_flow_featureContext : public antlr4::ParserRuleContext {
  public:
    Item_flow_featureContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Item_flow_redefinitionContext *item_flow_redefinition();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Item_flow_featureContext* item_flow_feature();

  class SYSMLV2FILE_EXPORT Item_flow_redefinitionContext : public antlr4::ParserRuleContext {
  public:
    Item_flow_redefinitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Qualified_nameContext *qualified_name();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Item_flow_redefinitionContext* item_flow_redefinition();

  class SYSMLV2FILE_EXPORT Value_partContext : public antlr4::ParserRuleContext {
  public:
    Value_partContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Feature_valueContext *feature_value();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Value_partContext* value_part();

  class SYSMLV2FILE_EXPORT Feature_valueContext : public antlr4::ParserRuleContext {
  public:
    Feature_valueContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_expressionContext *owned_expression();
    antlr4::tree::TerminalNode *SYMBOL_ASSIGN();
    antlr4::tree::TerminalNode *SYMBOL_DEF_ASSIGN();
    antlr4::tree::TerminalNode *KEYWORD_DEFAULT();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_valueContext* feature_value();

  class SYSMLV2FILE_EXPORT Feature_assignmentContext : public antlr4::ParserRuleContext {
  public:
    Feature_assignmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_ASSIGN();
    Owned_expressionContext *owned_expression();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Feature_assignmentContext* feature_assignment();

  class SYSMLV2FILE_EXPORT MultiplicityContext : public antlr4::ParserRuleContext {
  public:
    MultiplicityContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Multiplicity_subsetContext *multiplicity_subset();
    Multiplicity_rangeContext *multiplicity_range();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  MultiplicityContext* multiplicity();

  class SYSMLV2FILE_EXPORT Multiplicity_subsetContext : public antlr4::ParserRuleContext {
  public:
    Multiplicity_subsetContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_MULTIPLICITY();
    IdentificationContext *identification();
    SubsetsContext *subsets();
    Type_bodyContext *type_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Multiplicity_subsetContext* multiplicity_subset();

  class SYSMLV2FILE_EXPORT Owned_multiplicity_rangeContext : public antlr4::ParserRuleContext {
  public:
    Owned_multiplicity_rangeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Multiplicity_boundsContext *multiplicity_bounds();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Owned_multiplicity_rangeContext* owned_multiplicity_range();

  class SYSMLV2FILE_EXPORT Multiplicity_boundsContext : public antlr4::ParserRuleContext {
  public:
    Multiplicity_boundsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_SQUARE_BRACKET_OPEN();
    std::vector<Multiplicity_expression_memberContext *> multiplicity_expression_member();
    Multiplicity_expression_memberContext* multiplicity_expression_member(size_t i);
    antlr4::tree::TerminalNode *SYMBOL_SQUARE_BRACKET_CLOSE();
    antlr4::tree::TerminalNode *SYMBOL_DDOT();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Multiplicity_boundsContext* multiplicity_bounds();

  class SYSMLV2FILE_EXPORT Multiplicity_expression_memberContext : public antlr4::ParserRuleContext {
  public:
    Multiplicity_expression_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Internal_multiplicity_expression_memberContext *internal_multiplicity_expression_member();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Multiplicity_expression_memberContext* multiplicity_expression_member();

  class SYSMLV2FILE_EXPORT Internal_multiplicity_expression_memberContext : public antlr4::ParserRuleContext {
  public:
    Internal_multiplicity_expression_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Literal_expressionContext *literal_expression();
    Feature_reference_expressionContext *feature_reference_expression();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Internal_multiplicity_expression_memberContext* internal_multiplicity_expression_member();

  class SYSMLV2FILE_EXPORT Prefix_metadata_featureContext : public antlr4::ParserRuleContext {
  public:
    Prefix_metadata_featureContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_feature_typingContext *owned_feature_typing();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Prefix_metadata_featureContext* prefix_metadata_feature();

  class SYSMLV2FILE_EXPORT Metadata_featureContext : public antlr4::ParserRuleContext {
  public:
    Metadata_featureContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Metadata_feature_declarationContext *metadata_feature_declaration();
    Metadata_bodyContext *metadata_body();
    antlr4::tree::TerminalNode *SYMBOL_AT();
    antlr4::tree::TerminalNode *KEYWORD_METADATA();
    std::vector<Prefix_metadata_memberContext *> prefix_metadata_member();
    Prefix_metadata_memberContext* prefix_metadata_member(size_t i);
    antlr4::tree::TerminalNode *KEYWORD_ABOUT();
    std::vector<AnnotationContext *> annotation();
    AnnotationContext* annotation(size_t i);
    std::vector<antlr4::tree::TerminalNode *> SYMBOL_COMMA();
    antlr4::tree::TerminalNode* SYMBOL_COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Metadata_featureContext* metadata_feature();

  class SYSMLV2FILE_EXPORT Metadata_feature_declarationContext : public antlr4::ParserRuleContext {
  public:
    Metadata_feature_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_feature_typingContext *owned_feature_typing();
    IdentificationContext *identification();
    Typed_by_operatorContext *typed_by_operator();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Metadata_feature_declarationContext* metadata_feature_declaration();

  class SYSMLV2FILE_EXPORT Metadata_body_elementContext : public antlr4::ParserRuleContext {
  public:
    Metadata_body_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Non_feature_memberContext *non_feature_member();
    Metadata_body_feature_memberContext *metadata_body_feature_member();
    Alias_memberContext *alias_member();
    Import_declarationContext *import_declaration();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Metadata_body_elementContext* metadata_body_element();

  class SYSMLV2FILE_EXPORT Metadata_body_feature_memberContext : public antlr4::ParserRuleContext {
  public:
    Metadata_body_feature_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Metadata_body_featureContext *metadata_body_feature();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Metadata_body_feature_memberContext* metadata_body_feature_member();

  class SYSMLV2FILE_EXPORT Metadata_body_featureContext : public antlr4::ParserRuleContext {
  public:
    Metadata_body_featureContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Owned_redefinitionContext *owned_redefinition();
    Metadata_bodyContext *metadata_body();
    antlr4::tree::TerminalNode *KEYWORD_FEATURE();
    Redefines_operatorContext *redefines_operator();
    Feature_specialization_partContext *feature_specialization_part();
    Value_partContext *value_part();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Metadata_body_featureContext* metadata_body_feature();

  class SYSMLV2FILE_EXPORT Library_packageContext : public antlr4::ParserRuleContext {
  public:
    Library_packageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_LIBRARY();
    Package_declarationContext *package_declaration();
    Package_bodyContext *package_body();
    antlr4::tree::TerminalNode *KEYWORD_STANDARD();
    std::vector<Prefix_metadata_memberContext *> prefix_metadata_member();
    Prefix_metadata_memberContext* prefix_metadata_member(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Library_packageContext* library_package();

  class SYSMLV2FILE_EXPORT Package_declarationContext : public antlr4::ParserRuleContext {
  public:
    Package_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *KEYWORD_PACKAGE();
    IdentificationContext *identification();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Package_declarationContext* package_declaration();

  class SYSMLV2FILE_EXPORT Element_filter_memberContext : public antlr4::ParserRuleContext {
  public:
    Element_filter_memberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Member_prefixContext *member_prefix();
    antlr4::tree::TerminalNode *KEYWORD_FILTER();
    Owned_expressionContext *owned_expression();
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Element_filter_memberContext* element_filter_member();

  class SYSMLV2FILE_EXPORT Meta_assignmentContext : public antlr4::ParserRuleContext {
  public:
    Meta_assignmentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Qualified_nameContext *> qualified_name();
    Qualified_nameContext* qualified_name(size_t i);
    antlr4::tree::TerminalNode *SYMBOL_ASSIGN();
    IdentificationContext *identification();
    antlr4::tree::TerminalNode *KEYWORD_META();
    antlr4::tree::TerminalNode *SYMBOL_STATEMENT_DELIMITER();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Meta_assignmentContext* meta_assignment();

  class SYSMLV2FILE_EXPORT Typed_by_operatorContext : public antlr4::ParserRuleContext {
  public:
    Typed_by_operatorContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_TYPED_BY();
    antlr4::tree::TerminalNode *KEYWORD_TYPED();
    antlr4::tree::TerminalNode *KEYWORD_BY();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Typed_by_operatorContext* typed_by_operator();

  class SYSMLV2FILE_EXPORT Specializes_operatorContext : public antlr4::ParserRuleContext {
  public:
    Specializes_operatorContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_SPECIALIZES();
    antlr4::tree::TerminalNode *KEYWORD_SPECIALIZES();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Specializes_operatorContext* specializes_operator();

  class SYSMLV2FILE_EXPORT Subsets_operatorContext : public antlr4::ParserRuleContext {
  public:
    Subsets_operatorContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_SPECIALIZES();
    antlr4::tree::TerminalNode *KEYWORD_SUBSETS();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Subsets_operatorContext* subsets_operator();

  class SYSMLV2FILE_EXPORT References_operatorContext : public antlr4::ParserRuleContext {
  public:
    References_operatorContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_REFERENCES();
    antlr4::tree::TerminalNode *KEYWORD_REFERENCES();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  References_operatorContext* references_operator();

  class SYSMLV2FILE_EXPORT Redefines_operatorContext : public antlr4::ParserRuleContext {
  public:
    Redefines_operatorContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_REDEFINES();
    antlr4::tree::TerminalNode *KEYWORD_REDEFINES();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Redefines_operatorContext* redefines_operator();

  class SYSMLV2FILE_EXPORT Conjugates_operatorContext : public antlr4::ParserRuleContext {
  public:
    Conjugates_operatorContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_CONJUGATES();
    antlr4::tree::TerminalNode *KEYWORD_CONJUGATES();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Conjugates_operatorContext* conjugates_operator();

  class SYSMLV2FILE_EXPORT Crosses_operatorContext : public antlr4::ParserRuleContext {
  public:
    Crosses_operatorContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SYMBOL_CROSSES();
    antlr4::tree::TerminalNode *KEYWORD_CROSSES();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Crosses_operatorContext* crosses_operator();


  bool sempred(antlr4::RuleContext *_localctx, size_t ruleIndex, size_t predicateIndex) override;

  bool owned_expressionSempred(Owned_expressionContext *_localctx, size_t predicateIndex);

  // By default the static state used to implement the parser is lazily initialized during the first
  // call to the constructor. You can call this function if you wish to initialize the static state
  // ahead of time.
  static void initialize();

private:
};

