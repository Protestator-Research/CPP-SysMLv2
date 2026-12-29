#include <sysmlv2/graphical/DiagramGraphBuilder.h>

#include <limits>
#include <stdexcept>
#include <string>
#include <utility>

#include <antlr4-runtime/CharStream.h>
#include <antlr4-runtime/Token.h>
#include <antlr4-runtime/misc/Interval.h>
#include <antlr4-runtime/tree/TerminalNode.h>

#include <sysmlv2/graphical/parser/SysMLv2GraphicalBaseVisitor.h>

#include "../parser/RealLiteral.h"

namespace SysMLv2::Files::Graphical {

    namespace {
        using P = SysMLv2GraphicalParser;

        SourcePosition positionOf(const antlr4::Token* token) {
            return {token->getLine(), token->getCharPositionInLine()};
        }

        /// Verbatim text from the first character of @p start to the last one of @p stop.
        TextPiece piece(antlr4::Token* start, antlr4::Token* stop) {
            antlr4::CharStream* input = start->getInputStream();
            return {input->getText(antlr4::misc::Interval(start->getStartIndex(), stop->getStopIndex())), positionOf(start)};
        }

        TextPiece piece(antlr4::tree::TerminalNode* terminal) {
            return piece(terminal->getSymbol(), terminal->getSymbol());
        }

        bool isEmpty(antlr4::ParserRuleContext* context) {
            return context->getStop() == nullptr || context->getStop()->getTokenIndex() < context->getStart()->getTokenIndex();
        }

        TextPiece piece(antlr4::ParserRuleContext* context) {
            return piece(context->getStart(), context->getStop());
        }

        /// Text of the children of @p context with index in [from, to), ignoring empty rules; @p to is clamped.
        TextPiece pieceOfChildren(antlr4::ParserRuleContext* context, size_t from, size_t to) {
            antlr4::Token* start = nullptr;
            antlr4::Token* stop = nullptr;
            for (size_t i = from; i < to && i < context->children.size(); ++i) {
                antlr4::tree::ParseTree* child = context->children[i];
                if (auto* terminal = dynamic_cast<antlr4::tree::TerminalNode*>(child)) {
                    if (start == nullptr) start = terminal->getSymbol();
                    stop = terminal->getSymbol();
                } else if (auto* rule = dynamic_cast<antlr4::ParserRuleContext*>(child); rule != nullptr && !isEmpty(rule)) {
                    if (start == nullptr) start = rule->getStart();
                    stop = rule->getStop();
                }
            }
            if (start == nullptr) throw std::logic_error("Empty text piece in the parse tree of a diagram.");
            return piece(start, stop);
        }

        size_t childIndex(antlr4::ParserRuleContext* context, const antlr4::tree::ParseTree* child) {
            for (size_t i = 0; i < context->children.size(); ++i)
                if (context->children[i] == child) return i;
            throw std::logic_error("Child not found in the parse tree of a diagram.");
        }

        /// Like pieceOfChildren(), but empty if the children have no text.
        std::optional<TextPiece> optionalPieceOfChildren(antlr4::ParserRuleContext* context, size_t from, size_t to) {
            for (size_t i = from; i < to && i < context->children.size(); ++i) {
                auto* rule = dynamic_cast<antlr4::ParserRuleContext*>(context->children[i]);
                if (rule == nullptr || !isEmpty(rule)) return pieceOfChildren(context, from, to);
            }
            return std::nullopt;
        }

        std::optional<TextPiece> optionalPiece(antlr4::tree::TerminalNode* terminal) {
            if (terminal == nullptr) return std::nullopt;
            return piece(terminal);
        }

        std::optional<TextPiece> optionalPiece(antlr4::ParserRuleContext* context) {
            if (context == nullptr || isEmpty(context)) return std::nullopt;
            return piece(context);
        }

        void readPrefix(RefPrefix& prefix, P::Basic_usage_prefixContext* context) {
            auto* refPrefix = context->ref_prefix();
            prefix.direction = optionalPiece(refPrefix->feature_direction());
            prefix.derived = optionalPiece(refPrefix->KEYWORD_DERIVED());
            prefix.abstractOrVariation = optionalPiece(refPrefix->KEYWORD_ABSTRACT() != nullptr ? refPrefix->KEYWORD_ABSTRACT()
                                                                                                : refPrefix->KEYWORD_VARIATION());
            prefix.constant = optionalPiece(refPrefix->KEYWORD_CONSTANT());
            prefix.ref = optionalPiece(context->KEYWORD_REF());
        }

        void readEnd(UsagePrefix& prefix, P::End_usage_prefixContext* context) {
            prefix.end = piece(context->KEYWORD_END());
            auto* member = context->owned_cross_feature_member();
            if (member == nullptr) return;
            auto* feature = member->owned_cross_feature();
            auto* declaration = feature->usage_declaration();
            CrossFeature cross;
            readPrefix(cross, feature->basic_usage_prefix());
            cross.declaration = piece(declaration);
            cross.hasIdentification = declaration->identification() != nullptr;
            prefix.crossFeature = std::move(cross);
        }

        /// Sets UsagePrefix::unnamedWithCrossFeature, given the declaration of the usage itself (may be null).
        void checkCrossFeature(UsagePrefix& prefix, P::Usage_declarationContext* declaration) {
            prefix.unnamedWithCrossFeature =
                    prefix.crossFeature && (declaration == nullptr || declaration->identification() == nullptr);
        }

        Name nameOf(TextPiece written) {
            std::string normalized = normalizeIdentifier(written.text);
            return {std::move(written), std::move(normalized)};
        }

        template<typename Context>
        std::vector<Name> segmentsOf(const std::vector<Context*>& names) {
            std::vector<Name> segments;
            for (auto* name : names) segments.push_back(nameOf(piece(name)));
            return segments;
        }

        QualifiedName qualifiedNameOf(P::Qualified_nameContext* context) {
            return {piece(context), segmentsOf(context->sysml_name())};
        }

        /// identification or feature_identification: `('<' short '>')? name?`, both names being rules.
        DeclaredNames identificationNames(antlr4::ParserRuleContext* context) {
            DeclaredNames names;
            bool isShort = false;
            for (auto* child : context->children) {
                if (auto* terminal = dynamic_cast<antlr4::tree::TerminalNode*>(child)) {
                    isShort = terminal->getSymbol()->getType() == P::SYMBOL_SMALLER;
                } else if (auto* rule = dynamic_cast<antlr4::ParserRuleContext*>(child)) {
                    (isShort ? names.shortName : names.declaredName) = nameOf(piece(rule));
                    isShort = false;
                }
            }
            return names;
        }

        /// alias_member: the names between `alias` and `for`.
        DeclaredNames aliasNames(P::Alias_memberContext* context) {
            DeclaredNames names;
            bool isShort = false;
            for (auto* child : context->children) {
                if (auto* terminal = dynamic_cast<antlr4::tree::TerminalNode*>(child)) {
                    if (terminal->getSymbol()->getType() == P::KEYWORD_FOR) break;
                    isShort = terminal->getText() == "<";
                } else if (auto* name = dynamic_cast<P::Sysml_nameContext*>(child)) {
                    (isShort ? names.shortName : names.declaredName) = nameOf(piece(name));
                    isShort = false;
                }
            }
            return names;
        }

        /// The default channel tokens of the tree below @p node in source order.
        void collectTokens(antlr4::tree::ParseTree* node, std::vector<antlr4::Token*>& tokens) {
            if (auto* terminal = dynamic_cast<antlr4::tree::TerminalNode*>(node)) {
                tokens.push_back(terminal->getSymbol());
                return;
            }
            for (auto* child : node->children) collectTokens(child, tokens);
        }

        /// See Declaration::effectiveName; @p node is a declaration or element without declared names.
        std::optional<Name> effectiveNameOf(antlr4::tree::ParseTree* node) {
            std::vector<antlr4::Token*> tokens;
            collectTokens(node, tokens);
            size_t depth = 0;
            for (size_t i = 0; i + 1 < tokens.size(); ++i) {
                const size_t type = tokens[i]->getType();
                if (type == P::SYMBOL_SQUARE_BRACKET_OPEN) ++depth;
                if (type == P::SYMBOL_SQUARE_BRACKET_CLOSE && depth > 0) --depth;
                if (depth > 0) continue;
                // behind these the text belongs to the value or the body
                if (type == P::SYMBOL_CURLY_BRACKET_OPEN || type == P::SYMBOL_ASSIGN || type == P::SYMBOL_DEF_ASSIGN ||
                    type == P::KEYWORD_DEFAULT)
                    break;
                // a reference subsetting gives no name (Feature::namingFeature() looks at redefinitions only)
                if (type != P::SYMBOL_REDEFINES && type != P::KEYWORD_REDEFINES) continue;
                // the last segment of a qualified name or feature chain, possibly after `$::`
                size_t last = i + 1;
                if (tokens[last]->getText() == "$" && last + 2 < tokens.size()) last += 2;
                while (last + 2 < tokens.size() && (tokens[last + 1]->getType() == P::SYMBOL_NAMESPACE_SUBSET ||
                                                    tokens[last + 1]->getType() == P::SYMBOL_DOT))
                    last += 2;
                const std::string written = piece(tokens[last], tokens[last]).text;
                return Name{piece(tokens[last], tokens[last]), normalizeIdentifier(written)};
            }
            return std::nullopt;
        }

        /**
         * The first reference subsetting written for the element below @p node, not looking into values, cross features, payloads
         * and bodies, which belong to other elements.
         * @return true as long as the search has to go on.
         */
        bool findReference(antlr4::tree::ParseTree* node, P::Owned_reference_subsettingContext*& found) {
            if (auto* terminal = dynamic_cast<antlr4::tree::TerminalNode*>(node))
                return terminal->getSymbol()->getType() != P::SYMBOL_CURLY_BRACKET_OPEN;
            if (dynamic_cast<P::Value_partContext*>(node) != nullptr ||
                dynamic_cast<P::Owned_cross_feature_memberContext*>(node) != nullptr ||
                dynamic_cast<P::Flow_payload_feature_memberContext*>(node) != nullptr ||
                dynamic_cast<P::Item_feature_memberContext*>(node) != nullptr)
                return true;
            found = dynamic_cast<P::Owned_reference_subsettingContext*>(node);
            if (found != nullptr) return false;
            for (auto* child : node->children)
                if (!findReference(child, found)) return false;
            return true;
        }

        /// See Declaration::referencedName.
        std::optional<Name> referencedNameOf(antlr4::tree::ParseTree* node) {
            P::Owned_reference_subsettingContext* found = nullptr;
            findReference(node, found);
            if (found == nullptr) return std::nullopt;
            // the last segment of the qualified name or feature chain
            std::vector<antlr4::Token*> tokens;
            collectTokens(found, tokens);
            if (tokens.empty()) return std::nullopt;
            const std::string written = piece(tokens.back(), tokens.back()).text;
            return Name{piece(tokens.back(), tokens.back()), normalizeIdentifier(written)};
        }

        /// The element written below @p node (not one in its body) is a `perform`, `exhibit` or `include` usage.
        bool isPerformed(antlr4::tree::ParseTree* node) {
            if (dynamic_cast<P::Perform_action_usageContext*>(node) != nullptr ||
                dynamic_cast<P::Exhibit_state_usageContext*>(node) != nullptr ||
                dynamic_cast<P::Include_use_case_usageContext*>(node) != nullptr)
                return true;
            for (auto* child : node->children) {
                if (auto* terminal = dynamic_cast<antlr4::tree::TerminalNode*>(child);
                    terminal != nullptr && terminal->getSymbol()->getType() == P::SYMBOL_CURLY_BRACKET_OPEN)
                    return false;
                if (dynamic_cast<antlr4::ParserRuleContext*>(child) != nullptr && isPerformed(child)) return true;
            }
            return false;
        }

        /**
         * A declared name followed by exactly one subsetting (and possibly a multiplicity) and no value: a definition or
         * usage body reads such an element without prefix as a KerML subsetting relationship.
         */
        bool isSubsettingForm(P::Usage_declarationContext* declaration, bool hasValue) {
            if (declaration == nullptr || hasValue) return false;
            auto* identification = declaration->identification();
            auto* part = declaration->feature_specialization_part();
            if (identification == nullptr || identification->SYMBOL_SMALLER() != nullptr || part == nullptr) return false;
            const auto specializations = part->feature_specialization();
            if (specializations.size() != 1 || part->children.front() != specializations.front()) return false;
            auto* subsettings = specializations.front()->subsettings();
            return subsettings != nullptr && subsettings->owned_subsetting().empty();
        }

        /// The reference of a `subsetting` without its keywords: `x :> a`, which in a usage position is the usage `x`.
        P::Qualified_nameContext* shorthandSubsettingName(P::SubsettingContext* context) {
            if (context == nullptr || context->KEYWORD_SPECIALIZATION() != nullptr || context->KEYWORD_SUBSET() != nullptr)
                return nullptr;
            auto* name = context->specific_type()->qualified_name();
            return name != nullptr && name->sysml_name().size() == 1 ? name : nullptr;
        }

        /**
         * Looks for the names of the element written below @p node: its first identification in source order, not looking
         * into bodies, cross features and payloads, which declare other elements.
         * @return true as long as the search has to go on.
         */
        bool findNames(antlr4::tree::ParseTree* node, DeclaredNames& names) {
            if (auto* terminal = dynamic_cast<antlr4::tree::TerminalNode*>(node))
                return terminal->getSymbol()->getType() != P::SYMBOL_CURLY_BRACKET_OPEN;
            if (dynamic_cast<P::Owned_cross_feature_memberContext*>(node) != nullptr ||
                dynamic_cast<P::Flow_payload_feature_memberContext*>(node) != nullptr ||
                dynamic_cast<P::Item_feature_memberContext*>(node) != nullptr)
                return true;
            auto* context = dynamic_cast<antlr4::ParserRuleContext*>(node);
            if (dynamic_cast<P::IdentificationContext*>(node) != nullptr ||
                dynamic_cast<P::Feature_identificationContext*>(node) != nullptr) {
                names = identificationNames(context);
                return false;
            }
            if (auto* alias = dynamic_cast<P::Alias_memberContext*>(node)) {
                names = aliasNames(alias);
                return false;
            }
            if (auto* subsetting = dynamic_cast<P::SubsettingContext*>(node)) {
                if (auto* name = shorthandSubsettingName(subsetting)) {
                    names.declaredName = nameOf(piece(name));
                    return false;
                }
            }
            for (auto* child : node->children)
                if (!findNames(child, names)) return false;
            return true;
        }

        RelationshipName relationshipOf(P::Relationship_nameContext* context) {
            switch (context->getStart()->getType()) {
                case P::GKEYWORD_DEFINES: return RelationshipName::Defines;
                case P::KEYWORD_DEFINED: return RelationshipName::DefinedBy;
                case P::KEYWORD_SPECIALIZES: return RelationshipName::Specializes;
                case P::GKEYWORD_SPECIALIZED: return RelationshipName::SpecializedBy;
                case P::KEYWORD_CONNECT: return RelationshipName::ConnectTo;
                case P::KEYWORD_SUBSETS: return RelationshipName::Subsets;
                case P::GKEYWORD_SUBSETTED: return RelationshipName::SubsettedBy;
                case P::GKEYWORD_PERFORMS: return RelationshipName::Performs;
                case P::GKEYWORD_PERFORMED: return RelationshipName::PerformedBy;
                case P::GKEYWORD_ALLOCATED:
                    return context->KEYWORD_TO() != nullptr ? RelationshipName::AllocatedTo : RelationshipName::Allocated;
                case P::KEYWORD_SATISFY: return RelationshipName::Satisfy;
                case P::GKEYWORD_SATISFIED: return RelationshipName::SatisfiedBy;
                default: throw std::logic_error("Unknown relationship name in the parse tree of a diagram.");
            }
        }

        /// usage_prefix
        UsagePrefix usagePrefixOf(P::Usage_prefixContext* context) {
            UsagePrefix prefix;
            auto* unextended = context->unextended_usage_prefix();
            if (auto* basic = unextended->basic_usage_prefix()) readPrefix(prefix, basic);
            else readEnd(prefix, unextended->end_usage_prefix());
            prefix.remainder = optionalPieceOfChildren(context, childIndex(context, unextended) + 1, context->children.size());
            return prefix;
        }

        /// occurrence_usage_prefix
        UsagePrefix usagePrefixOf(P::Occurrence_usage_prefixContext* context) {
            UsagePrefix prefix;
            antlr4::ParserRuleContext* first = context->basic_usage_prefix();
            if (context->basic_usage_prefix() != nullptr) {
                readPrefix(prefix, context->basic_usage_prefix());
            } else {
                first = context->end_usage_prefix();
                readEnd(prefix, context->end_usage_prefix());
            }
            prefix.remainder = optionalPieceOfChildren(context, childIndex(context, first) + 1, context->children.size());
            return prefix;
        }

        DefinitionPrefix definitionPrefixOf(P::Definition_prefixContext* context) {
            DefinitionPrefix prefix;
            prefix.abstractOrVariation = optionalPiece(context->basic_definition_prefix());
            const size_t from = prefix.abstractOrVariation ? childIndex(context, context->basic_definition_prefix()) + 1 : 0;
            prefix.extensionKeywords = optionalPieceOfChildren(context, from, context->children.size());
            return prefix;
        }

        /// `keyword def` of a definition.
        TextPiece definitionKeyword(antlr4::tree::TerminalNode* keyword, antlr4::tree::TerminalNode* def) {
            return piece(keyword->getSymbol(), def->getSymbol());
        }

        void readKeyword(NameCompartment& c, P::Attribute_def_name_compartmentContext* context) {
            c.definitionPrefix = definitionPrefixOf(context->definition_prefix());
            c.elementKeyword = definitionKeyword(context->KEYWORD_ATTRIBUTE(), context->KEYWORD_DEF());
        }
        void readKeyword(NameCompartment& c, P::Enumeration_def_name_compartmentContext* context) {
            c.definitionPrefix = definitionPrefixOf(context->definition_prefix());
            c.elementKeyword = definitionKeyword(context->KEYWORD_ENUM(), context->KEYWORD_DEF());
        }
        void readKeyword(NameCompartment& c, P::Item_def_name_compartmentContext* context) {
            c.definitionPrefix = definitionPrefixOf(context->definition_prefix());
            c.elementKeyword = definitionKeyword(context->KEYWORD_ITEM(), context->KEYWORD_DEF());
        }
        void readKeyword(NameCompartment& c, P::Part_def_name_compartmentContext* context) {
            c.definitionPrefix = definitionPrefixOf(context->definition_prefix());
            c.elementKeyword = definitionKeyword(context->KEYWORD_PART(), context->KEYWORD_DEF());
        }
        void readKeyword(NameCompartment& c, P::Extended_def_name_compartmentContext* context) {
            DefinitionPrefix prefix;
            prefix.abstractOrVariation = optionalPiece(context->basic_definition_prefix());
            const auto keywords = context->definition_extension_keyword();
            prefix.extensionKeywords = piece(keywords.front()->getStart(), keywords.back()->getStop());
            c.definitionPrefix = std::move(prefix);
            c.elementKeyword = piece(context->KEYWORD_DEF());
        }
        void readKeyword(NameCompartment& c, P::Attribute_name_compartmentContext* context) {
            c.usagePrefix = usagePrefixOf(context->usage_prefix());
            c.elementKeyword = piece(context->KEYWORD_ATTRIBUTE());
        }
        void readKeyword(NameCompartment& c, P::Enumeration_name_compartmentContext* context) {
            c.usagePrefix = usagePrefixOf(context->usage_prefix());
            c.elementKeyword = piece(context->KEYWORD_ENUM());
        }
        void readKeyword(NameCompartment& c, P::Item_name_compartmentContext* context) {
            c.usagePrefix = usagePrefixOf(context->occurrence_usage_prefix());
            c.elementKeyword = piece(context->KEYWORD_ITEM());
        }
        void readKeyword(NameCompartment& c, P::Part_name_compartmentContext* context) {
            c.usagePrefix = usagePrefixOf(context->occurrence_usage_prefix());
            c.elementKeyword = piece(context->KEYWORD_PART());
        }
        void readKeyword(NameCompartment& c, P::Extended_usage_name_compartmentContext* context) {
            UsagePrefix prefix;
            readPrefix(prefix, context->basic_usage_prefix());
            const auto keywords = context->usage_extention_keyword();
            prefix.remainder = piece(keywords.front()->getStart(), keywords.back()->getStop());
            c.usagePrefix = std::move(prefix);
        }

        /// `:>> h …` read as a KerML redefinition relationship; in the textual notation of a usage body it is a usage.
        bool isRedefinitionShorthand(P::RedefinitionContext* context) {
            const size_t type = context->getStart()->getType();
            return type == P::SYMBOL_REDEFINES || type == P::KEYWORD_REDEFINES;
        }

        /// What precedes the keyword or name of a textual usage.
        struct Head {
            std::optional<TextPiece> direction;
            bool derived = false;
            /// Token in front of which `derived` can be inserted.
            antlr4::Token* derivedToken = nullptr;
        };

        /**
         * Walks the start of a textual element up to its `ref-prefix` or its first other keyword.
         * @return true as long as the walk has to go on.
         */
        bool readHead(antlr4::tree::ParseTree* node, Head& head, const std::vector<antlr4::Token*>& tokens) {
            if (auto* terminal = dynamic_cast<antlr4::tree::TerminalNode*>(node)) {
                const size_t type = terminal->getSymbol()->getType();
                if (type == P::KEYWORD_DERIVED) head.derived = true;
                return type == P::KEYWORD_VARIANT;
            }
            if (dynamic_cast<P::Member_prefixContext*>(node) != nullptr) return true;
            if (auto* direction = dynamic_cast<P::Feature_directionContext*>(node)) {
                head.direction = piece(direction);
                return true;
            }
            if (auto* prefix = dynamic_cast<P::Ref_prefixContext*>(node)) {
                if (auto* direction = prefix->feature_direction()) head.direction = piece(direction);
                if (prefix->KEYWORD_DERIVED() != nullptr) {
                    head.derived = true;
                } else {
                    // the first token after the direction, or the first one of the usage
                    auto* direction = prefix->feature_direction();
                    for (auto* token : tokens) {
                        if (direction != nullptr ? token->getTokenIndex() > direction->getStop()->getTokenIndex()
                                                 : token->getTokenIndex() >= prefix->getStart()->getTokenIndex()) {
                            head.derivedToken = token;
                            break;
                        }
                    }
                }
                return false;
            }
            // a redefinition shorthand may have no prefix at all
            if (auto* redefinition = dynamic_cast<P::Redefinition_usage_elementContext*>(node);
                redefinition != nullptr && redefinition->usage_prefix() == nullptr) {
                head.derivedToken = redefinition->getStart();
                return false;
            }
            if (auto* redefinition = dynamic_cast<P::RedefinitionContext*>(node);
                redefinition != nullptr && isRedefinitionShorthand(redefinition)) {
                head.derivedToken = redefinition->getStart();
                return false;
            }
            if (auto* subsetting = dynamic_cast<P::SubsettingContext*>(node);
                subsetting != nullptr && shorthandSubsettingName(subsetting) != nullptr) {
                head.derivedToken = subsetting->getStart();
                return false;
            }
            for (auto* child : node->children)
                if (!readHead(child, head, tokens)) return false;
            return true;
        }

        void setUsage(TextualElement& element, ElementDetail detail, bool hasElementKeyword) {
            element.kind = ItemKind::Usage;
            element.detail = detail;
            element.hasElementKeyword = hasElementKeyword;
        }

        void classify(TextualElement& element, P::Redefinition_usage_elementContext* context) {
            // element keyword of the rule itself
            for (auto* child : context->children)
                if (dynamic_cast<antlr4::tree::TerminalNode*>(child) != nullptr)
                    return setUsage(element, ElementDetail::None, true);
            if (auto* prefix = context->usage_prefix()) {
                if (!prefix->usage_extention_keyword().empty())
                    return setUsage(element, ElementDetail::ExtendedUsage, true);
                auto* basic = prefix->unextended_usage_prefix()->basic_usage_prefix();
                if (basic != nullptr && basic->KEYWORD_REF() != nullptr)
                    return setUsage(element, ElementDetail::None, true);
            }
            setUsage(element, ElementDetail::RedefinitionShorthand, false);
        }

        void classify(TextualElement& element, P::Non_occurrence_usage_elementContext* context) {
            if (auto* reference = context->default_reference_usage()) {
                // `:>> h` and `redefines h`: a declaration that starts with the redefinition
                const size_t type = reference->usage()->usage_declaration()->getStart()->getType();
                const bool shorthand = type == P::SYMBOL_REDEFINES || type == P::KEYWORD_REDEFINES;
                return setUsage(element, shorthand ? ElementDetail::RedefinitionShorthand : ElementDetail::None, false);
            }
            if (auto* redefinition = context->redefinition_usage_element()) return classify(element, redefinition);
            if (context->enumeration_usage() != nullptr) return setUsage(element, ElementDetail::EnumerationUsage, true);
            if (context->extended_usage() != nullptr) return setUsage(element, ElementDetail::ExtendedUsage, true);
            setUsage(element, ElementDetail::None, true);
        }

        void classify(TextualElement& element, P::Feature_elementContext* context) {
            if (auto* feature = context->feature()) {
                if (auto* anonymous = feature->anonymous_feature()) {
                    // The textual grammar reads what a SysML usage can say as usage before it reads it as anonymous
                    // feature. What is left is KerML, except the usage without keyword with an `end` prefix (`end e : T;`).
                    bool kerml = true;
                    if (auto* end = anonymous->end_feature_prefix()) {
                        auto* declaration = anonymous->feature_declaration();
                        kerml = end->KEYWORD_CONST() != nullptr || declaration->KEYWORD_ALL() != nullptr ||
                                declaration->conjugation_part() != nullptr || !declaration->feature_relationship_part().empty();
                    }
                    return setUsage(element, kerml ? ElementDetail::KerMLElement : ElementDetail::None, false);
                }
                if (feature->KEYWORD_FEATURE() != nullptr) return setUsage(element, ElementDetail::KerMLFeature, true);
            }
            setUsage(element, ElementDetail::KerMLElement, true);
        }

        void classify(TextualElement& element, P::Usage_elementContext* context) {
            if (auto* usage = context->non_occurrence_usage_element()) return classify(element, usage);
            if (auto* feature = context->feature_element()) return classify(element, feature);
            setUsage(element, ElementDetail::None, true);
        }

        void classify(TextualElement& element, P::Definition_elementContext* context) {
            if (context->annotating_element() != nullptr) {
                element.kind = ItemKind::Annotation;
                return;
            }
            auto* other = context->non_feature_element();
            if (other == nullptr) {
                element.kind = ItemKind::Definition;
                return;
            }
            if (other->redefinition() != nullptr && isRedefinitionShorthand(other->redefinition()))
                return setUsage(element, ElementDetail::RedefinitionShorthand, false);
            if (shorthandSubsettingName(other->subsetting()) != nullptr)
                return setUsage(element, ElementDetail::None, false);
            if (other->namespace_import() != nullptr) {
                element.kind = ItemKind::Import;
                return;
            }
            element.kind = ItemKind::Other;
            if (other->dependency() != nullptr) element.detail = ElementDetail::Dependency;
            else if (other->package() != nullptr || other->library_package() != nullptr) element.detail = ElementDetail::Package;
            else element.detail = ElementDetail::KerMLElement;
        }

        void classify(TextualElement& element, P::Definition_body_itemContext* item) {
            if (auto* definition = item->definition_member()) return classify(element, definition->definition_element());
            if (item->alias_member() != nullptr) {
                element.kind = ItemKind::Alias;
            } else if (item->namespace_import() != nullptr) {
                element.kind = ItemKind::Import;
            } else if (auto* variant = item->variant_usage_member()) {
                setUsage(element, ElementDetail::None, variant->variant_usage_element()->variant_reference() == nullptr);
                element.isVariant = true;
            } else if (auto* usage = item->non_occurrence_usage_member()) {
                classify(element, usage->non_occurrence_usage_element());
            } else if (item->kerml_feature_member() != nullptr) {
                setUsage(element, ElementDetail::KerMLFeature, true);
            } else {
                setUsage(element, ElementDetail::None, true);
            }
        }

        /**
         * Fills derived, derivedOffset and (if not yet set) direction of @p element, whose kind is set already.
         * @param root the textual element: a definition or usage element or a definition body item.
         * @param entryStart first token of the entry, which the offset is relative to.
         */
        void readElement(TextualElement& element, antlr4::ParserRuleContext* root, antlr4::Token* entryStart) {
            std::vector<antlr4::Token*> tokens;
            collectTokens(root, tokens);
            Head head;
            readHead(root, head, tokens);
            if (!element.direction) element.direction = head.direction;
            element.derived = head.derived;
            if (element.kind == ItemKind::Usage && !head.derived && head.derivedToken != nullptr) {
                const size_t from = entryStart->getStartIndex();
                const size_t to = head.derivedToken->getStartIndex();
                element.derivedOffset =
                        to == from ? 0 : entryStart->getInputStream()->getText(antlr4::misc::Interval(from, to - 1)).size();
            }
        }

        /// Words that may precede the direction of a textual element.
        bool isPrefixWord(size_t type) {
            switch (type) {
                case P::KEYWORD_PUBLIC:
                case P::KEYWORD_PRIVATE:
                case P::KEYWORD_PROTECTED:
                case P::KEYWORD_VARIANT:
                case P::KEYWORD_THEN:
                case P::KEYWORD_END:
                case P::KEYWORD_DERIVED:
                case P::KEYWORD_ABSTRACT:
                case P::KEYWORD_VARIATION:
                case P::KEYWORD_CONSTANT:
                case P::KEYWORD_CONST:
                case P::KEYWORD_VAR:
                case P::KEYWORD_COMPOSITE:
                case P::KEYWORD_PORTION:
                case P::KEYWORD_REF:
                case P::KEYWORD_READONLY:
                    return true;
                default:
                    return false;
            }
        }

        /// Sets isEnd, isThen, isBareName and prefixedEnumeration from the tokens of the element (without the direction of a directed entry).
        void readWords(TextualElement& element, antlr4::ParserRuleContext* root) {
            std::vector<antlr4::Token*> tokens;
            collectTokens(root, tokens);
            // only a usage without keyword consists of its name and `;`
            element.isBareName = element.kind == ItemKind::Usage && !element.hasElementKeyword && tokens.size() == 2 &&
                                 tokens[1]->getType() == P::SYMBOL_STATEMENT_DELIMITER;
            if (element.detail == ElementDetail::EnumerationUsage) {
                for (auto* token : tokens) {
                    const size_t type = token->getType();
                    if (type == P::KEYWORD_PUBLIC || type == P::KEYWORD_PRIVATE || type == P::KEYWORD_PROTECTED) continue;
                    element.prefixedEnumeration = type != P::KEYWORD_ENUM;
                    break;
                }
            }
            for (auto* token : tokens) {
                const size_t type = token->getType();
                if (type == P::KEYWORD_END) element.isEnd = true;
                else if (type == P::KEYWORD_THEN) element.isThen = true;
                const bool direction = type == P::KEYWORD_IN || type == P::KEYWORD_OUT || type == P::KEYWORD_INOUT;
                if (!direction && !isPrefixWord(type)) break;
            }
        }

        /// Fills body and secondDirection of the element of a directed features entry.
        void readDirectedItem(TextualElement& element, antlr4::ParserRuleContext* item) {
            std::vector<antlr4::Token*> tokens;
            collectTokens(item, tokens);
            const bool visibilityFirst = element.visibility && tokens.size() > 1 &&
                                         tokens[0]->getCharPositionInLine() == element.visibility->position.column &&
                                         tokens[0]->getLine() == element.visibility->position.line;
            element.body = piece(tokens.at(visibilityFirst ? 1 : 0), item->getStop());
            for (auto* token : tokens) {
                const size_t type = token->getType();
                if (type == P::KEYWORD_IN || type == P::KEYWORD_OUT || type == P::KEYWORD_INOUT) {
                    element.secondDirection = piece(token, token);
                    break;
                }
                if (!isPrefixWord(type)) break;
            }
        }

        std::optional<std::string> identifierOf(P::Element_idContext* context) {
            if (context == nullptr) return std::nullopt;
            return piece(context).text;
        }

        std::optional<Declaration> declarationOf(P::IdentificationContext* identification) {
            if (identification == nullptr) return std::nullopt;
            Declaration declaration;
            declaration.text = piece(identification);
            const auto names = identification->sysml_name();
            size_t next = 0;
            if (identification->SYMBOL_SMALLER() != nullptr) declaration.shortName = piece(names.at(next++));
            if (next < names.size()) declaration.declaredName = piece(names[next]);
            return declaration;
        }

        /// Declaration with the name data of @p identification (may be null) and the text of @p context.
        Declaration declarationOf(antlr4::ParserRuleContext* context, P::IdentificationContext* identification,
                                  bool specialization) {
            Declaration declaration = declarationOf(identification).value_or(Declaration{});
            declaration.text = piece(context);
            declaration.hasSpecializationPart = specialization;
            return declaration;
        }

        RelName relNameOf(P::Rel_nameContext* context) {
            RelName name;
            name.text = piece(context);
            if (auto* identification = context->identification()) {
                const Declaration declaration = *declarationOf(identification);
                name.shortName = declaration.shortName;
                name.name = declaration.declaredName;
            } else {
                name.kind = RelNameKind::QualifiedName;
                name.segments = segmentsOf(context->sysml_name());
            }
            return name;
        }

        void addAliases(NameCompartment& compartment, const std::vector<P::Qualified_nameContext*>& names) {
            for (auto* name : names) compartment.aliases.push_back(qualifiedNameOf(name));
        }

        void readName(NameCompartment& compartment, P::Definition_name_with_aliasContext* context) {
            if (auto* declaration = context->definition_declaration())
                compartment.declaration = declarationOf(declaration, declaration->identification(),
                                                        declaration->subsclassification_part() != nullptr);
            else if (auto* specialization = context->subsclassification_part())
                compartment.declaration = declarationOf(specialization, nullptr, true);
            addAliases(compartment, context->qualified_name());
        }

        void readName(NameCompartment& compartment, P::Usage_name_with_aliasContext* context) {
            if (context->SYMBOL_UPPER() != nullptr)
                compartment.inheritedMarker = positionOf(context->SYMBOL_UPPER()->getSymbol());
            if (auto* declaration = context->usage_declaration()) {
                compartment.declaration = declarationOf(declaration, declaration->identification(),
                                                        declaration->feature_specialization_part() != nullptr);
                if (!compartment.declaration->declaredName && !compartment.declaration->shortName) {
                    compartment.declaration->effectiveName = effectiveNameOf(declaration);
                    compartment.declaration->referencedName = referencedNameOf(declaration);
                }
            }
            addAliases(compartment, context->qualified_name());
        }

        /// The text between the guillemets of a name compartment.
        TextPiece keywordText(antlr4::ParserRuleContext* context, antlr4::tree::TerminalNode* open,
                              antlr4::tree::TerminalNode* close) {
            return pieceOfChildren(context, childIndex(context, open) + 1, childIndex(context, close));
        }

        /// Fills the name compartment of a definition node; @p name is the context of the whole compartment.
        template<typename Name>
        void readDefinitionName(NameCompartment& compartment, Name* name) {
            compartment.keyword = keywordText(name, name->GUILLEMET_OPEN(), name->GUILLEMET_CLOSE());
            readName(compartment, name->definition_name_with_alias());
            readKeyword(compartment, name);
        }

        /// Fills the name compartment of a usage node.
        template<typename Name>
        void readUsageName(NameCompartment& compartment, Name* name) {
            compartment.keyword = keywordText(name, name->GUILLEMET_OPEN(), name->GUILLEMET_CLOSE());
            auto* declaration = name->usage_name_with_alias();
            readName(compartment, declaration);
            readKeyword(compartment, name);
            checkCrossFeature(*compartment.usagePrefix, declaration->usage_declaration());
        }

        /// An entry `el-prefix? …`: the text is everything after the prefix.
        template<typename Context>
        CompartmentEntry entryOf(Context* context) {
            CompartmentEntry entry;
            entry.position = positionOf(context->getStart());
            size_t from = 0;
            if (auto* prefix = context->el_prefix()) {
                entry.prefix = prefix->SYMBOL_UPPER() != nullptr ? EntryPrefix::Inherited : EntryPrefix::Derived;
                from = childIndex(context, prefix) + 1;
            }
            entry.text = pieceOfChildren(context, from, context->children.size());
            return entry;
        }

        template<typename Prefix>
        void splitEntry(CompartmentEntry& entry, Prefix* prefix, P::Usage_cpContext* rest) {
            entry.usagePrefix = usagePrefixOf(prefix);
            checkCrossFeature(*entry.usagePrefix, rest->usage_declaration());
            entry.rest = piece(rest);
            if (auto* declaration = rest->usage_declaration()) {
                entry.hasDeclaration = true;
                if (auto* identification = declaration->identification()) entry.names = identificationNames(identification);
                if (!entry.names.declaredName && !entry.names.shortName) entry.effectiveName = effectiveNameOf(declaration);
            }
            // a prefix would be in front of the rest
            const bool unprefixed = entry.rest->position.line == entry.text.position.line &&
                                    entry.rest->position.column == entry.text.position.column;
            if (unprefixed && isSubsettingForm(rest->usage_declaration(), rest->value_part() != nullptr))
                entry.referenceOffset = 0;
        }

        /// The data of an entry beyond its text, depending on the compartment.
        void readEntry(CompartmentEntry& entry, P::Packages_compartment_elementContext* c) {
            entry.names = identificationNames(c->identification());
        }
        void readEntry(CompartmentEntry& entry, P::Features_compartment_elementContext* c) { splitEntry(entry, c->usage_prefix(), c->usage_cp()); }
        void readEntry(CompartmentEntry& entry, P::Attributes_compartment_elementContext* c) { splitEntry(entry, c->usage_prefix(), c->usage_cp()); }
        void readEntry(CompartmentEntry& entry, P::Enums_compartment_elementContext* c) { splitEntry(entry, c->usage_prefix(), c->usage_cp()); }
        void readEntry(CompartmentEntry& entry, P::Items_compartment_elementContext* c) { splitEntry(entry, c->occurrence_usage_prefix(), c->usage_cp()); }
        void readEntry(CompartmentEntry& entry, P::Parts_compartment_elementContext* c) { splitEntry(entry, c->occurrence_usage_prefix(), c->usage_cp()); }

        template<typename Context>
        void readTextualElement(CompartmentEntry& entry, Context* context) {
            TextualElement& element = entry.element.emplace();
            classify(element, context);
            readElement(element, context, context->getStart());
            readWords(element, context);
            findNames(context, entry.names);
            const bool named = entry.names.declaredName || entry.names.shortName;
            // `/ e;` is more than a name, and `ordered;` is none
            if (entry.prefix != EntryPrefix::None || !named) element.isBareName = false;
            element.isPerformed = isPerformed(context);
            if (!named) {
                entry.effectiveName = effectiveNameOf(context);
                entry.referencedName = referencedNameOf(context);
            }
        }

        /// CompartmentEntry::referenceOffset of an element of the members compartment.
        std::optional<size_t> referenceOffsetOf(const TextualElement& element, P::Usage_elementContext* context) {
            if (element.kind != ItemKind::Usage || element.hasElementKeyword) return std::nullopt;
            if (element.isEnd) {
                if (element.detail != ElementDetail::None) return std::nullopt;
                std::vector<antlr4::Token*> tokens;
                collectTokens(context, tokens);
                for (auto* token : tokens)
                    if (token->getType() == P::KEYWORD_END)
                        // right after `end`
                        return context->getStart()->getInputStream()->getText(antlr4::misc::Interval(
                                context->getStart()->getStartIndex(), token->getStopIndex())).size();
                return std::nullopt;
            }
            auto* usage = context->non_occurrence_usage_element();
            auto* reference = usage == nullptr ? nullptr : usage->default_reference_usage();
            if (reference == nullptr || !isEmpty(reference->ref_prefix())) return std::nullopt;
            auto* completion = reference->usage()->usage_completion();
            if (!isSubsettingForm(reference->usage()->usage_declaration(), completion->value_part() != nullptr))
                return std::nullopt;
            return 0;
        }

        void readEntry(CompartmentEntry& entry, P::Members_compartment_elementContext* c) {
            if (auto* usage = c->usage_element()) {
                readTextualElement(entry, usage);
                entry.referenceOffset = referenceOffsetOf(*entry.element, usage);
            } else {
                readTextualElement(entry, c->definition_element());
            }
        }

        void readEntry(CompartmentEntry& entry, P::Directed_features_compartment_elementContext* c) {
            TextualElement element;
            element.direction = piece(c->feature_direction());
            auto* item = c->definition_body_item();
            classify(element, item);
            P::Member_prefixContext* prefix = nullptr;
            if (auto* definition = item->definition_member()) {
                prefix = definition->member_prefix();
            } else if (auto* alias = item->alias_member()) {
                prefix = alias->member_prefix();
            } else if (auto* import = item->namespace_import()) {
                element.visibility = optionalPiece(import->visibility_indicator());
            } else if (auto* variant = item->variant_usage_member()) {
                prefix = variant->member_prefix();
            } else if (auto* usage = item->non_occurrence_usage_member()) {
                prefix = usage->member_prefix();
            } else if (auto* occurrence = item->occurrence_usage_member()) {
                prefix = occurrence->member_prefix();
            } else if (auto* feature = item->kerml_feature_member()) {
                prefix = feature->member_prefix();
            }
            if (prefix != nullptr) element.visibility = optionalPiece(prefix);
            readElement(element, item, c->feature_direction()->getStart());
            readWords(element, item);
            readDirectedItem(element, item);
            findNames(item, entry.names);
            element.isPerformed = isPerformed(item);
            if (!entry.names.declaredName && !entry.names.shortName) {
                entry.effectiveName = effectiveNameOf(item);
                entry.referencedName = referencedNameOf(item);
            }
            entry.element = std::move(element);
        }

        template<typename Context>
        void addEntries(Compartment& compartment, const std::vector<Context*>& entries) {
            for (auto* context : entries) {
                CompartmentEntry entry = entryOf(context);
                readEntry(entry, context);
                compartment.entries.push_back(std::move(entry));
            }
        }

        Annotation annotationOf(AnnotationKind kind, P::IdentificationContext* identification, P::Text_blockContext* body) {
            Annotation annotation;
            annotation.kind = kind;
            annotation.identification = declarationOf(identification);
            annotation.body = piece(body);
            return annotation;
        }

        /**
         * Visitor that fills the graph. Every graphical rule is either visited here or read by the visit method of its parent.
         * Any other visit ends in visitChildren(), which reports the missing support.
         */
        class Builder : public SysMLv2GraphicalBaseVisitor {
        public:
            DiagramGraph Graph;

            std::any visitChildren(antlr4::tree::ParseTree* node) override {
                std::string where;
                if (auto* context = dynamic_cast<antlr4::ParserRuleContext*>(node))
                    where = " (rule " + std::to_string(context->getRuleIndex()) + " in line " +
                            std::to_string(context->getStart()->getLine()) + ")";
                throw std::logic_error("Graphical rule without support in the DiagramGraph builder" + where + ".");
            }

            std::any visitDiagram_file(P::Diagram_fileContext* context) override {
                for (auto* diagram : context->diagram()) diagram->accept(this);
                return {};
            }

            std::any visitDiagram(P::DiagramContext* context) override {
                Diagram diagram;
                diagram.position = positionOf(context->getStart());
                diagram.identifier = identifierOf(context->element_id());
                CurrentDiagram = Graph.diagrams.size();
                Graph.diagrams.push_back(std::move(diagram));
                bool ellipsis = false;
                auto elements = readView(context->general_view(), ellipsis);
                Graph.diagrams[CurrentDiagram].elements = std::move(elements);
                Graph.diagrams[CurrentDiagram].ellipsis = ellipsis;
                return {};
            }

            // Choice rules: visit the chosen alternative.
            std::any visitElement_graphical(P::Element_graphicalContext* c) override { return forward(c); }
            std::any visitElement_node(P::Element_nodeContext* c) override { return forward(c); }
            std::any visitAnnotated_element(P::Annotated_elementContext* c) override { return forward(c); }
            std::any visitGeneral_element(P::General_elementContext* c) override { return forward(c); }
            std::any visitGeneral_node(P::General_nodeContext* c) override { return forward(c); }
            std::any visitNamespace_node(P::Namespace_nodeContext* c) override { return forward(c); }
            std::any visitPackage_node(P::Package_nodeContext* c) override { return forward(c); }
            std::any visitType_node(P::Type_nodeContext* c) override { return forward(c); }
            std::any visitDefinition_node(P::Definition_nodeContext* c) override { return forward(c); }
            std::any visitUsage_node(P::Usage_nodeContext* c) override { return forward(c); }
            std::any visitAnnotation_node(P::Annotation_nodeContext* c) override { return forward(c); }
            std::any visitComment_node(P::Comment_nodeContext* c) override { return forward(c); }
            std::any visitDependencies_and_annotations_element(P::Dependencies_and_annotations_elementContext* c) override { return forward(c); }
            std::any visitDependencies_element(P::Dependencies_elementContext* c) override { return forward(c); }
            std::any visitN_ary_dependency(P::N_ary_dependencyContext* c) override { return forward(c); }
            std::any visitN_ary_dependency_client_or_supplier_link(P::N_ary_dependency_client_or_supplier_linkContext* c) override { return forward(c); }
            std::any visitGeneral_relationship(P::General_relationshipContext* c) override { return forward(c); }
            std::any visitType_relationship(P::Type_relationshipContext* c) override { return forward(c); }
            std::any visitCompartment(P::CompartmentContext* c) override { return forward(c); }
            std::any visitPackage_compartment(P::Package_compartmentContext* c) override { return forward(c); }
            std::any visitCompartment_stack(P::Compartment_stackContext* c) override {
                for (auto* compartment : c->compartment()) compartment->accept(this);
                return {};
            }

            // Edges.
            std::any visitBinary_dependency(P::Binary_dependencyContext* c) override {
                return addEdge(EdgeSymbol::BinaryDependency, c, c->element_id(), c->edge_ends(), c->rel_name());
            }
            std::any visitN_ary_dependency_client_link(P::N_ary_dependency_client_linkContext* c) override {
                return addEdge(EdgeSymbol::NAryDependencyClientLink, c, c->element_id(), c->edge_ends());
            }
            std::any visitN_ary_dependency_supplier_link(P::N_ary_dependency_supplier_linkContext* c) override {
                return addEdge(EdgeSymbol::NAryDependencySupplierLink, c, c->element_id(), c->edge_ends());
            }
            std::any visitAnnotation_link(P::Annotation_linkContext* c) override {
                return addEdge(EdgeSymbol::AnnotationLink, c, c->element_id(), c->edge_ends(), c->rel_name());
            }
            std::any visitImport_graphical(P::Import_graphicalContext* c) override {
                return addEdge(EdgeSymbol::Import, c, c->element_id(), c->edge_ends(), nullptr, c->visibility_indicator());
            }
            std::any visitTop_level_import(P::Top_level_importContext* c) override {
                return addEdge(EdgeSymbol::TopLevelImport, c, c->element_id(), c->edge_ends(), nullptr, c->visibility_indicator());
            }
            std::any visitRecursive_import(P::Recursive_importContext* c) override {
                return addEdge(EdgeSymbol::RecursiveImport, c, c->element_id(), c->edge_ends(), nullptr, c->visibility_indicator());
            }
            std::any visitOwned_membership(P::Owned_membershipContext* c) override {
                return addEdge(EdgeSymbol::OwnedMembership, c, c->element_id(), c->edge_ends());
            }
            std::any visitUnowned_membership(P::Unowned_membershipContext* c) override {
                return addEdge(EdgeSymbol::UnownedMembership, c, c->element_id(), c->edge_ends());
            }
            std::any visitSubclassification_graphical(P::Subclassification_graphicalContext* c) override {
                return addEdge(EdgeSymbol::Subclassification, c, c->element_id(), c->edge_ends());
            }
            std::any visitSubsetting_graphical(P::Subsetting_graphicalContext* c) override {
                return addEdge(EdgeSymbol::Subsetting, c, c->element_id(), c->edge_ends());
            }
            std::any visitReference_subsetting(P::Reference_subsettingContext* c) override {
                return addEdge(EdgeSymbol::ReferenceSubsetting, c, c->element_id(), c->edge_ends());
            }
            std::any visitDefinition_graphical(P::Definition_graphicalContext* c) override {
                return addEdge(EdgeSymbol::Definition, c, c->element_id(), c->edge_ends());
            }
            std::any visitRedefinition_graphical(P::Redefinition_graphicalContext* c) override {
                return addEdge(EdgeSymbol::Redefinition, c, c->element_id(), c->edge_ends());
            }
            std::any visitComposite_feature_membership(P::Composite_feature_membershipContext* c) override {
                return addEdge(EdgeSymbol::CompositeFeatureMembership, c, c->element_id(), c->edge_ends());
            }
            std::any visitNoncomposite_feature_membership(P::Noncomposite_feature_membershipContext* c) override {
                return addEdge(EdgeSymbol::NoncompositeFeatureMembership, c, c->element_id(), c->edge_ends());
            }

            // The dot of an n-ary dependency.
            std::any visitN_ary_association_dot(P::N_ary_association_dotContext* c) override {
                Node& node = addNode(NodeSymbol::NAryAssociationDot, c, c->element_id(), c->layout_info());
                if (auto* name = c->rel_name()) node.label = relNameOf(name);
                return {};
            }

            // Annotation nodes.
            std::any visitComment_without_keyword(P::Comment_without_keywordContext* c) override {
                Node& node = addNode(NodeSymbol::CommentWithoutKeyword, c, c->element_id(), c->layout_info());
                node.annotation = annotationOf(AnnotationKind::Comment, nullptr, c->text_block());
                return {};
            }
            std::any visitComment_with_keyword(P::Comment_with_keywordContext* c) override {
                Node& node = addNode(NodeSymbol::CommentWithKeyword, c, c->element_id(), c->layout_info());
                node.annotation = annotationOf(AnnotationKind::Comment, c->identification(), c->text_block());
                if (c->STRING_VALUE() != nullptr) node.annotation->locale = piece(c->STRING_VALUE());
                return {};
            }
            std::any visitDocumentation_node(P::Documentation_nodeContext* c) override {
                Node& node = addNode(NodeSymbol::DocumentationNode, c, c->element_id(), c->layout_info());
                node.annotation = annotationOf(AnnotationKind::Documentation, c->identification(), c->text_block());
                if (c->STRING_VALUE() != nullptr) node.annotation->locale = piece(c->STRING_VALUE());
                return {};
            }
            std::any visitTextual_representation_node(P::Textual_representation_nodeContext* c) override {
                Node& node = addNode(NodeSymbol::TextualRepresentationNode, c, c->element_id(), c->layout_info());
                node.annotation = annotationOf(AnnotationKind::TextualRepresentation, c->identification(), c->text_block());
                node.annotation->language = piece(c->language_string()->STRING_VALUE());
                return {};
            }

            // Package nodes.
            std::any visitPackage_with_name_inside(P::Package_with_name_insideContext* c) override {
                return addSimplePackage(NodeSymbol::PackageWithNameInside, c);
            }
            std::any visitImported_package_with_name_inside(P::Imported_package_with_name_insideContext* c) override {
                return addSimplePackage(NodeSymbol::ImportedPackageWithNameInside, c);
            }
            std::any visitPackage_with_name_in_tab(P::Package_with_name_in_tabContext* c) override {
                return addTabPackage(NodeSymbol::PackageWithNameInTab, c);
            }
            std::any visitImported_package_with_name_in_tab(P::Imported_package_with_name_in_tabContext* c) override {
                return addTabPackage(NodeSymbol::ImportedPackageWithNameInTab, c);
            }

            // Definition nodes.
            std::any visitExtended_def(P::Extended_defContext* c) override { return addDefinition(NodeSymbol::ExtendedDef, c, c->extended_def_name_compartment()); }
            std::any visitAttribute_def(P::Attribute_defContext* c) override { return addDefinition(NodeSymbol::AttributeDef, c, c->attribute_def_name_compartment()); }
            std::any visitEnumeration_def(P::Enumeration_defContext* c) override { return addDefinition(NodeSymbol::EnumerationDef, c, c->enumeration_def_name_compartment()); }
            std::any visitItem_def(P::Item_defContext* c) override { return addDefinition(NodeSymbol::ItemDef, c, c->item_def_name_compartment()); }
            std::any visitPart_def(P::Part_defContext* c) override { return addDefinition(NodeSymbol::PartDef, c, c->part_def_name_compartment()); }

            // Usage nodes.
            std::any visitExtended_usage_graphical(P::Extended_usage_graphicalContext* c) override { return addUsage(NodeSymbol::ExtendedUsage, c, c->extended_usage_name_compartment()); }
            std::any visitAttribute(P::AttributeContext* c) override { return addUsage(NodeSymbol::Attribute, c, c->attribute_name_compartment()); }
            std::any visitEnumeration(P::EnumerationContext* c) override { return addUsage(NodeSymbol::Enumeration, c, c->enumeration_name_compartment()); }
            std::any visitItem(P::ItemContext* c) override { return addUsage(NodeSymbol::Item, c, c->item_name_compartment()); }
            std::any visitItem_ref(P::Item_refContext* c) override { return addUsage(NodeSymbol::ItemRef, c, c->item_name_compartment()); }
            std::any visitPart(P::PartContext* c) override { return addUsage(NodeSymbol::Part, c, c->part_name_compartment()); }
            std::any visitPart_ref(P::Part_refContext* c) override { return addUsage(NodeSymbol::PartRef, c, c->part_name_compartment()); }

            // Compartments: they belong to the node CurrentNode.
            std::any visitGeneral_compartment(P::General_compartmentContext* c) override {
                const size_t owner = *CurrentNode;
                const size_t index = Graph.nodes[owner].compartments.size();
                addCompartment(makeCompartment(CompartmentKind::General, c));
                bool ellipsis = false;
                const std::vector<ElementRef> elements = readView(c->general_view(), ellipsis);
                Node& node = Graph.nodes[owner];
                node.compartments[index].elements = elements;
                node.compartments[index].ellipsis = ellipsis;
                node.children.insert(node.children.end(), elements.begin(), elements.end());
                return {};
            }
            std::any visitDocumentation_compartment(P::Documentation_compartmentContext* c) override {
                Compartment compartment = makeCompartment(CompartmentKind::Documentation, c);
                compartment.documentation = annotationOf(AnnotationKind::Documentation, c->identification(), c->text_block());
                return addCompartment(std::move(compartment));
            }
            std::any visitPackages_compartment(P::Packages_compartmentContext* c) override {
                return addTextCompartment(CompartmentKind::Packages, c, c->packages_compartment_contents(),
                                          c->packages_compartment_contents()->packages_compartment_element());
            }
            std::any visitMembers_compartment(P::Members_compartmentContext* c) override {
                return addTextCompartment(CompartmentKind::Members, c, c->members_compartment_contents(),
                                          c->members_compartment_contents()->members_compartment_element());
            }
            std::any visitRelationships_compartment(P::Relationships_compartmentContext* c) override {
                Compartment compartment = makeCompartment(CompartmentKind::Relationships, c);
                auto* contents = c->relationships_compartment_contents();
                for (auto* element : contents->relationships_compartment_element()) {
                    CompartmentEntry entry = entryOf(element);
                    entry.relationshipName = piece(element->relationship_name());
                    entry.relationship = relationshipOf(element->relationship_name());
                    entry.relationshipTarget = qualifiedNameOf(element->qualified_name());
                    compartment.entries.push_back(std::move(entry));
                }
                compartment.ellipsis = contents->GELLIPSIS() != nullptr;
                return addCompartment(std::move(compartment));
            }
            std::any visitFeatures_compartment(P::Features_compartmentContext* c) override {
                return addTextCompartment(CompartmentKind::Features, c, c->features_compartment_contents(),
                                          c->features_compartment_contents()->features_compartment_element());
            }
            std::any visitVariants_compartment(P::Variants_compartmentContext* c) override {
                auto* contents = c->variants_compartment_contents()->members_compartment_contents();
                return addTextCompartment(CompartmentKind::Variants, c, contents, contents->members_compartment_element());
            }
            std::any visitVariant_elementusages_compartment(P::Variant_elementusages_compartmentContext* c) override {
                auto* contents = c->variants_compartment_contents()->members_compartment_contents();
                return addTextCompartment(CompartmentKind::VariantElementusages, c, contents,
                                          contents->members_compartment_element());
            }
            std::any visitAttributes_compartment(P::Attributes_compartmentContext* c) override {
                return addTextCompartment(CompartmentKind::Attributes, c, c->attributes_compartment_contents(),
                                          c->attributes_compartment_contents()->attributes_compartment_element());
            }
            std::any visitEnums_compartment(P::Enums_compartmentContext* c) override {
                return addTextCompartment(CompartmentKind::Enums, c, c->enums_compartment_contents(),
                                          c->enums_compartment_contents()->enums_compartment_element());
            }
            std::any visitItems_compartment(P::Items_compartmentContext* c) override {
                return addTextCompartment(CompartmentKind::Items, c, c->items_compartment_contents(),
                                          c->items_compartment_contents()->items_compartment_element());
            }
            std::any visitParts_compartment(P::Parts_compartmentContext* c) override {
                return addTextCompartment(CompartmentKind::Parts, c, c->parts_compartment_contents(),
                                          c->parts_compartment_contents()->parts_compartment_element());
            }
            std::any visitDirected_features_compartment(P::Directed_features_compartmentContext* c) override {
                return addTextCompartment(CompartmentKind::DirectedFeatures, c, c->directed_features_compartment_contents(),
                                          c->directed_features_compartment_contents()->directed_features_compartment_element());
            }

        private:
            /// Node whose contents are being read.
            std::optional<size_t> CurrentNode;
            size_t CurrentDiagram = 0;
            /// Elements of the general view that is being read.
            std::vector<ElementRef>* Sink = nullptr;

            std::any forward(antlr4::ParserRuleContext* context) {
                for (auto* child : context->children)
                    if (dynamic_cast<antlr4::ParserRuleContext*>(child) != nullptr) child->accept(this);
                return {};
            }

            std::vector<ElementRef> readView(P::General_viewContext* view, bool& ellipsis) {
                std::vector<ElementRef> elements;
                std::vector<ElementRef>* outer = std::exchange(Sink, &elements);
                // In source order: both kinds of elements may be mixed.
                for (auto* child : view->children) {
                    if (dynamic_cast<P::Ellipsis_at_lower_left_cornerContext*>(child) != nullptr) ellipsis = true;
                    else child->accept(this);
                }
                Sink = outer;
                return elements;
            }

            static Layout readLayout(P::Layout_infoContext* context) {
                const auto value = [context](size_t i) {
                    auto* number = context->layout_value(i);
                    const bool negative = number->SYMBOL_MINUS() != nullptr;
                    const TextPiece text = pieceOfChildren(number, negative ? 1 : 0, number->children.size());
                    double result = 0.0;
                    // Out of range values are kept as infinity and reported by the validation.
                    if (!parseDouble(text.text, result)) result = std::numeric_limits<double>::infinity();
                    return negative ? -result : result;
                };
                return {value(0), value(1), value(2), value(3), positionOf(context->getStart())};
            }

            /**
             * Appends a node to the graph and to the current view. The reference is valid until the next node is added. Nodes
             * are filled in place: a Node is large and must not live in the frames of the recursive functions.
             */
            Node& addNode(NodeSymbol symbol, antlr4::ParserRuleContext* context, P::Element_idContext* identifier,
                          P::Layout_infoContext* layout) {
                Sink->push_back({ElementType::Node, Graph.nodes.size()});
                Node& node = Graph.nodes.emplace_back();
                node.symbol = symbol;
                node.position = positionOf(context->getStart());
                node.identifier = identifierOf(identifier);
                if (layout != nullptr) node.layout = readLayout(layout);
                node.parent = CurrentNode;
                node.diagram = CurrentDiagram;
                return node;
            }

            std::any addEdge(EdgeSymbol symbol, antlr4::ParserRuleContext* context, P::Element_idContext* identifier,
                             P::Edge_endsContext* ends, P::Rel_nameContext* label = nullptr,
                             P::Visibility_indicatorContext* visibility = nullptr) {
                const auto end = [](P::Edge_endContext* c) {
                    return EdgeEnd{piece(c->element_id()).text, positionOf(c->getStart())};
                };
                Edge edge;
                edge.symbol = symbol;
                edge.position = positionOf(context->getStart());
                edge.identifier = identifierOf(identifier);
                edge.tail = end(ends->edge_end(0));
                edge.head = end(ends->edge_end(1));
                if (label != nullptr) edge.label = relNameOf(label);
                if (visibility != nullptr) edge.visibility = piece(visibility);
                edge.parent = CurrentNode;
                edge.diagram = CurrentDiagram;
                Sink->push_back({ElementType::Edge, Graph.edges.size()});
                Graph.edges.push_back(std::move(edge));
                return {};
            }

            template<typename Context>
            std::any addSimplePackage(NodeSymbol symbol, Context* context) {
                addPackageNode(symbol, context);
                return {};
            }

            template<typename Context>
            size_t addPackageNode(NodeSymbol symbol, Context* context) {
                Node& node = addNode(symbol, context, context->element_id(), context->layout_info());
                node.identification = declarationOf(context->identification());
                return Graph.nodes.size() - 1;
            }

            template<typename Context>
            std::any addTabPackage(NodeSymbol symbol, Context* context) {
                const size_t index = addPackageNode(symbol, context);
                const auto outer = std::exchange(CurrentNode, index);
                if (auto* view = context->general_view()) {
                    bool ellipsis = false;
                    auto elements = readView(view, ellipsis);
                    Graph.nodes[index].children = std::move(elements);
                    Graph.nodes[index].viewEllipsis = ellipsis;
                }
                for (auto* compartment : context->package_compartment()) compartment->accept(this);
                CurrentNode = outer;
                return {};
            }

            template<typename Context>
            void readContents(size_t index, Context* context) {
                const auto outer = std::exchange(CurrentNode, index);
                context->compartment_stack()->accept(this);
                CurrentNode = outer;
            }

            template<typename Context, typename Name>
            std::any addDefinition(NodeSymbol symbol, Context* context, Name* name) {
                Node& node = addNode(symbol, context, context->element_id(), context->layout_info());
                readDefinitionName(node.nameCompartment.emplace(), name);
                readContents(Graph.nodes.size() - 1, context);
                return {};
            }

            template<typename Context, typename Name>
            std::any addUsage(NodeSymbol symbol, Context* context, Name* name) {
                Node& node = addNode(symbol, context, context->element_id(), context->layout_info());
                readUsageName(node.nameCompartment.emplace(), name);
                readContents(Graph.nodes.size() - 1, context);
                return {};
            }

            static Compartment makeCompartment(CompartmentKind kind, antlr4::ParserRuleContext* context) {
                Compartment compartment;
                compartment.kind = kind;
                compartment.position = positionOf(context->getStart());
                return compartment;
            }

            std::any addCompartment(Compartment compartment) {
                Graph.nodes[*CurrentNode].compartments.push_back(std::move(compartment));
                return {};
            }

            template<typename Contents, typename Entry>
            std::any addTextCompartment(CompartmentKind kind, antlr4::ParserRuleContext* context, Contents* contents,
                                        const std::vector<Entry*>& entries) {
                Compartment compartment = makeCompartment(kind, context);
                addEntries(compartment, entries);
                compartment.ellipsis = contents->GELLIPSIS() != nullptr;
                return addCompartment(std::move(compartment));
            }
        };
    }

    DiagramGraph buildDiagramGraph(SysMLv2GraphicalParser::Diagram_fileContext& file) {
        Builder builder;
        file.accept(&builder);
        return std::move(builder.Graph);
    }
}
