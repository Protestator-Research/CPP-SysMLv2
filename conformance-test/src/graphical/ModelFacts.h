// The essential facts of a parsed model as sorted lines, to compare the meaning of an expected text of the lowering examples.
// Only facts the textual listener of the project records correctly are reported, see testdata/graphical/lowering/README.md.
#pragma once

#include <algorithm>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include <kerml/core/classifiers/Subclassification.h>
#include <kerml/core/features/Feature.h>
#include <kerml/core/features/FeatureTyping.h>
#include <kerml/core/features/Redefinition.h>
#include <kerml/core/features/ReferenceSubsetting.h>
#include <kerml/core/features/Subsetting.h>
#include <kerml/root/annotations/AnnotatingElement.h>
#include <kerml/root/dependencies/Dependency.h>
#include <kerml/root/elements/Element.h>
#include <kerml/root/namespaces/Membership.h>
#include <kerml/root/namespaces/MembershipImport.h>
#include <kerml/root/namespaces/NamespaceImport.h>
#include <kerml/root/namespaces/VisibilityKind.h>

#include <nlohmann/json.hpp>

#include <sysml/occurrences/OccurrenceUsage.h>
#include <sysml/usage/Definition.h>
#include <sysml/usage/Usage.h>

namespace GraphicalTest {

    class ModelFacts {
    public:
        static std::vector<std::string> of(const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements) {
            ModelFacts facts;
            for (const auto& element : elements) facts.visit(element);
            std::sort(facts.Lines.begin(), facts.Lines.end());
            return facts.Lines;
        }

        /**
         * The paths (declared names from the root namespace, `_` for an element without a name) of all elements that declare a
         * name. Unlike of() it does not skip relationships, so connection, interface and allocation usages are among them.
         */
        static std::set<std::string> namedElements(const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements) {
            std::set<std::string> names;
            std::set<const KerML::Entities::Element*> seen;
            std::vector<std::shared_ptr<KerML::Entities::Element>> open(elements.begin(), elements.end());
            while (!open.empty()) {
                const auto element = open.back();
                open.pop_back();
                if (!element || !seen.insert(element.get()).second) continue;
                if (element->declaredName()) names.insert(path(element));
                for (const auto& relationship : element->ownedRelationship()) open.push_back(relationship);
                for (const auto& child : element->ownedElement()) open.push_back(child);
            }
            return names;
        }

    private:
        using ElementPtr = std::shared_ptr<KerML::Entities::Element>;
        std::set<const KerML::Entities::Element*> Seen;
        std::vector<std::string> Lines;

        template<typename T>
        static std::shared_ptr<T> as(const ElementPtr& element) { return std::dynamic_pointer_cast<T>(element); }

        /// Declared names from the root namespace (excluded) to the element; `_` for an element without a name.
        static std::string path(const ElementPtr& element) {
            if (!element) return "?";
            std::string result = element->declaredName().value_or("_");
            for (ElementPtr owner = element->owner(); owner && owner->owner(); owner = owner->owner())
                result = owner->declaredName().value_or("_") + "::" + result;
            return result;
        }

        static std::string paths(const std::vector<ElementPtr>& elements) {
            std::string result;
            for (const auto& element : elements) result += (result.empty() ? "" : ", ") + path(element);
            return result;
        }

        static std::string visibility(KerML::Entities::VisibilityKind kind) {
            using KerML::Entities::VisibilityKind;
            if (kind == VisibilityKind::PUBLIC) return "public";
            return kind == VisibilityKind::PRIVATE ? "private" : "protected";
        }

        /// Name of the metaclass, taken from the JSON representation of the element.
        static std::string typeOf(const ElementPtr& element) {
            return nlohmann::json::parse(element->serializeToJson()).value("@type", "");
        }

        /// The kind of a specialization, empty for any other element.
        static std::string kindOf(const ElementPtr& element) {
            using namespace KerML::Entities;
            if (as<Redefinition>(element)) return "redefinition";
            if (as<ReferenceSubsetting>(element)) return "reference-subsetting";
            if (as<Subsetting>(element)) return "subsetting";
            if (as<FeatureTyping>(element)) return "typing";
            if (as<Subclassification>(element)) return "subclassification";
            return "";
        }

        /// A dependency or import by what it relates, any other relationship by its metaclass and path.
        static std::string describeRelationship(const ElementPtr& element) {
            using namespace KerML::Entities;
            if (const auto dependency = as<Dependency>(element))
                return "(dependency " + path(element) + ": " + paths(dependency->client()) + " -> " + paths(dependency->supplier()) + ")";
            if (const auto import = as<Import>(element)) return "(import of " + path(import->importedElement()) + ")";
            return "(" + typeOf(element) + " " + path(element) + ")";
        }

        void visit(const ElementPtr& element) {
            using namespace KerML::Entities;
            if (!element || !Seen.insert(element.get()).second) return;
            describe(element);
            for (const auto& relationship : element->ownedRelationship()) visit(relationship);
            for (const auto& child : element->ownedElement()) visit(child);
        }

        void describe(const ElementPtr& element) {
            using namespace KerML::Entities;
            const std::string kind = kindOf(element);
            if (!kind.empty()) {
                const auto specialization = as<Specialization>(element);
                const ElementPtr specific = specialization->specific();
                if (specific && specific->getType() != "MetadataUsage")
                    Lines.push_back(kind + " " + path(specific) + " -> " + path(specialization->general()));
            } else if (const auto dependency = as<Dependency>(element)) {
                Lines.push_back("dependency " + path(element) + ": " + paths(dependency->client()) + " -> " +
                                paths(dependency->supplier()));
                const auto shortName = element->declaredShortName();
                if (shortName && !shortName->empty()) Lines.push_back("short " + path(element) + " " + *shortName);
            } else if (const auto import = as<Import>(element)) {
                const ElementPtr importing = import->importOwningNamespace();
                Lines.push_back("import " + (importing && importing->owner() ? path(importing) : std::string("(root)")) +
                                (as<NamespaceImport>(element) ? " namespace " : " membership ") +
                                path(import->importedElement()) + " " + visibility(import->visibility()) +
                                (import->isRecursive() ? " recursive" : ""));
            } else if (const auto annotating = as<AnnotatingElement>(element)) {
                const ElementPtr owner = element->owner();
                if (typeOf(element) == "MetadataUsage" || !owner) return;
                std::string about;
                for (const ElementPtr& annotated : annotating->annotatedElement())
                    about += (about.empty() ? "" : ", ") + (as<Relationship>(annotated) ? describeRelationship(annotated) : path(annotated));
                // (an annotation in the body of a relationship is named by the relationship)
                const std::string name = as<Relationship>(owner)
                        ? element->declaredName().value_or("_") + " in " + describeRelationship(owner) : path(element);
                Lines.push_back(typeOf(element) + " " + name + (about.empty() ? "" : " about " + about));
            } else if (const auto membership = as<Membership>(element)) {
                const ElementPtr member = membership->memberElement();
                if (member && membership->visibility() != VisibilityKind::PUBLIC)
                    Lines.push_back("visibility " + path(member) + " " + visibility(membership->visibility()));
                if (typeOf(element) == "Membership" && membership->memberName())
                    Lines.push_back("alias " + path(element->owner()) + "::" + *membership->memberName() + " for " +
                                    path(membership->memberElement()));
                else if (typeOf(element) == "VariantMembership")
                    Lines.push_back("variant of " + path(element->owner()));
            } else if (!as<Relationship>(element) && element->owner()) {
                const std::string type = typeOf(element);
                if (type.rfind("Literal", 0) == 0 || type.find("Expression") != std::string::npos || type == "Multiplicity" ||
                    type == "MetadataUsage")
                    return;
                Lines.push_back(type + " " + path(element));
                const auto shortName = element->declaredShortName();
                if (shortName && !shortName->empty()) Lines.push_back("short " + path(element) + " " + *shortName);
                const auto occurrence = std::dynamic_pointer_cast<SysMLv2::Entities::OccurrenceUsage>(element);
                if (occurrence && occurrence->isIndividual()) Lines.push_back("individual " + path(element));
                const auto usage = std::dynamic_pointer_cast<SysMLv2::Entities::Usage>(element);
                const auto definition = std::dynamic_pointer_cast<SysMLv2::Entities::Definition>(element);
                if ((usage && usage->isVariation()) || (definition && definition->isVariation())) Lines.push_back("variation " + path(element));
                if (const auto classified = as<Type>(element); classified && classified->isAbstract())
                    Lines.push_back("abstract " + path(element));
                if (const auto feature = as<Feature>(element)) {
                    if (const auto direction = feature->direction())
                        Lines.push_back("direction " + path(element) + " " +
                                        (*direction == FeatureDirectionKind::IN ? "in"
                                         : *direction == FeatureDirectionKind::OUT ? "out" : "inout"));
                    if (usage) Lines.push_back((feature->isComposite() ? "composite " : "referential ") + path(element));
                    if (feature->isDerived()) Lines.push_back("derived " + path(element));
                    if (feature->isEnd()) Lines.push_back("end " + path(element));
                    if (feature->isOrdered()) Lines.push_back("ordered " + path(element));
                    if (!feature->isUnique()) Lines.push_back("nonunique " + path(element));
                    if (feature->isConstant()) Lines.push_back("constant " + path(element));
                }
            }
        }
    };
}
