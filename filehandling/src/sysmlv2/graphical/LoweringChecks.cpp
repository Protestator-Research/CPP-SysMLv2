#include "LoweringChecks.h"

#include <algorithm>
#include <string_view>
#include <tuple>

namespace SysMLv2::Files::Graphical::Detail {

    void Reports::add(const SourcePosition& construct, const MappingRow& row, const SourcePosition& at) {
        const auto [entry, inserted] = Found.emplace(std::make_pair(construct.line, construct.column), std::make_pair(at, &row));
        if (!inserted && row.precedence < entry->second.second->precedence) entry->second = {at, &row};
    }

    void Reports::add(const SourcePosition& construct, Construct row) { add(construct, mappingOf(row), construct); }

    std::vector<Diagnostic> Reports::diagnostics() const {
        std::vector<Diagnostic> result;
        for (const auto& [construct, found] : Found) {
            const auto& [at, row] = found;
            std::string message = "Not supported yet (" + std::string(row->key) + "): " + std::string(row->reason) + ".";
            Diagnostic diagnostic{DiagnosticCode::UnsupportedInStage1, std::move(message), at.line, at.column};
            diagnostic.row = std::string(row->key);
            result.push_back(std::move(diagnostic));
        }
        std::stable_sort(result.begin(), result.end(), [](const Diagnostic& left, const Diagnostic& right) {
            return std::tie(left.line, left.column) < std::tie(right.line, right.column);
        });
        return result;
    }

    bool isVariation(const Node& node) {
        const auto& name = node.nameCompartment;
        if (!name) return false;
        const auto isVariationWord = [](const std::optional<TextPiece>& word) { return word && word->text == "variation"; };
        if (name->definitionPrefix) return isVariationWord(name->definitionPrefix->abstractOrVariation);
        return name->usagePrefix && isVariationWord(name->usagePrefix->abstractOrVariation);
    }

    bool hasPrefix(const UsagePrefix& prefix) {
        return prefix.direction || prefix.derived || prefix.abstractOrVariation || prefix.constant || prefix.ref ||
               prefix.end || prefix.remainder;
    }

    bool hasExtensionKeyword(const UsagePrefix& prefix) {
        return prefix.remainder && prefix.remainder->text.find('#') != std::string::npos;
    }

    namespace {
        /// What the checks of one entry need to know.
        struct Context {
            Reports& reports;
            const Node& node;
            const Compartment& compartment;
            const CompartmentEntry& entry;
            LoweringForm form;
            bool derived;
            bool enumeration;
            /// A variation whose usages have to be variants; an enumeration definition has its own rules.
            bool variation;

            void report(Construct row) const { reports.add(entry.position, row); }
        };

        /// An enumeration definition holds enumerated values without prefix, and annotations.
        void checkEnumerationEntry(const Context& c) {
            const CompartmentEntry& entry = c.entry;
            if (c.compartment.kind == CompartmentKind::Enums) {
                if (c.derived || (entry.usagePrefix && hasPrefix(*entry.usagePrefix))) c.report(Construct::EnumValuePrefix);
                if (!entry.hasDeclaration) c.report(Construct::EnumValueWithoutName);
                return;
            }
            if (entry.element && entry.element->kind == ItemKind::Annotation) return;
            if (!entry.element || entry.element->detail != ElementDetail::EnumerationUsage) {
                c.report(Construct::EnumDefOtherMember);
                return;
            }
            if (c.derived || entry.element->direction || entry.element->prefixedEnumeration)
                c.report(Construct::EnumValuePrefix);
        }

        /// Entries of the compartments whose entries are usage declarations.
        void checkUsageEntry(const Context& c, const UsagePrefix& prefix) {
            if (prefix.unnamedWithCrossFeature) c.report(Construct::EndCrossFeatureUnnamed);
            if (c.derived && prefix.end) c.report(Construct::RefOrDerivedOnEnd);
            if (!c.entry.names.declaredName && !c.entry.names.shortName && !c.entry.hasDeclaration)
                c.report(Construct::UnnamedWithoutTextualForm);
            if (c.variation) c.report(Construct::VariationCompartmentUsage);
        }

        /// An entry that is a variant: of a variants compartment, or written with `variant` among the directed features.
        void checkVariant(const Context& c, const TextualElement& element) {
            if (!isVariation(c.node)) c.report(Construct::VariantOutsideVariation);
            if (element.detail == ElementDetail::RedefinitionShorthand) c.report(Construct::VariantRedefinitionShorthand);
            if (element.detail == ElementDetail::EnumerationUsage) c.report(Construct::VariantEnum);
            if (element.detail == ElementDetail::ExtendedUsage) c.report(Construct::VariantExtensionKeyword);
            if (c.form != LoweringForm::VariantElement) return;
            if (element.kind == ItemKind::Definition) c.report(Construct::VariantDefinition);
            else if (element.kind != ItemKind::Usage || element.detail == ElementDetail::KerMLElement ||
                     element.detail == ElementDetail::KerMLFeature)
                c.report(Construct::VariantNonUsage);
            if (element.kind != ItemKind::Usage || element.hasElementKeyword) return;
            // only the variants compartment takes a bare name, as a reference
            if (!element.isBareName || c.compartment.kind != CompartmentKind::Variants)
                c.report(Construct::VariantWithoutElementKeyword);
        }

        void checkDirected(const Context& c, const TextualElement& element) {
            if (element.kind != ItemKind::Usage) c.report(Construct::DirectedNonUsage);
            if (element.isEnd || element.isThen) c.report(Construct::DirectedEndOrSuccession);
            if (element.secondDirection) c.report(Construct::DirectedTwoDirections);
            if (!element.isVariant) return;
            c.report(Construct::DirectedVariant);
            checkVariant(c, element);
        }

        void checkDerived(const Context& c, const TextualElement& element) {
            if (element.kind != ItemKind::Usage) c.report(Construct::DerivedNotPossible);
            else if (element.isEnd) c.report(Construct::RefOrDerivedOnEnd);
            else if (!element.derived && !element.derivedOffset) c.report(Construct::DerivedNotPossible);
        }

        /// Entries of the compartments whose entries are complete textual elements.
        void checkElement(const Context& c, const TextualElement& element) {
            if (isTypeNode(c.node.symbol) && element.detail == ElementDetail::KerMLElement)
                c.report(Construct::KermlMemberInTypeNode);
            if (c.form == LoweringForm::VariantElement) checkVariant(c, element);
            if (c.form == LoweringForm::DirectedElement) checkDirected(c, element);
            if (element.kind == ItemKind::Usage && !element.isVariant && c.form != LoweringForm::VariantElement &&
                c.variation)
                c.report(Construct::VariationCompartmentUsage);
            if (c.derived) checkDerived(c, element);
        }
    }

    void checkEntry(Reports& reports, const Node& node, const Compartment& compartment, const CompartmentEntry& entry) {
        const bool enumeration = node.symbol == NodeSymbol::EnumerationDef;
        const Context context{reports,
                              node,
                              compartment,
                              entry,
                              mappingOf(compartment.kind).form,
                              entry.prefix == EntryPrefix::Derived,
                              enumeration,
                              isVariation(node) && !enumeration};
        if (context.enumeration) checkEnumerationEntry(context);
        if (context.form == LoweringForm::PackageEntry && context.derived) context.report(Construct::DerivedNotPossible);
        if (entry.usagePrefix) checkUsageEntry(context, *entry.usagePrefix);
        if (entry.element) checkElement(context, *entry.element);
    }
}
