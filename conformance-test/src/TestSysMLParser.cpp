#include <chrono>
#include <cstdint>
#include <limits>
#include <tuple>
#include <kerml/root/elements/NameEscaping.h>
#include <algorithm>
#include <gtest/gtest.h>
#include <sysmlv2/Parser.h>
#include <sysmlv2/resolution/ResolutionData.h>
#include <sysml/SysML.h>
#include <kerml/KerML.h>
#include <sysmlv2/parser/SysMLv2Lexer.h>
#include <sysmlv2/parser/SysMLv2Parser.h>
#include <sysmlv2/parser/SysMLv2ListenerImplementation.h>
#include <sysmlv2/parser/KeywordMisuseDiagnoser.h>
#include <kerml/kernel/packages/Package.h>
#include <kerml/root/annotations/TextualRepresentation.h>
#include <sysmlv2/parser/AnnotationText.h>

namespace {
template<class T>
std::shared_ptr<T> named(const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements, const std::string& name) {
    for (const auto& element : elements) {
        if (element->declaredName() == name) {
            if (auto result = std::dynamic_pointer_cast<T>(element)) return result;
        }
    }
    return nullptr;
}
}

TEST(TestSysMLParser, NestedDefinitionsUsagesAndForwardTyping) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package VehicleModel { part def Vehicle { part engine : Engine; attribute mass : Real = 12.5; } part def Engine; }");
    ASSERT_TRUE(errors.empty());
    const auto vehicle = named<SysMLv2::Entities::PartDefinition>(elements, "Vehicle");
    const auto engine = named<SysMLv2::Entities::PartUsage>(elements, "engine");
    const auto definition = named<SysMLv2::Entities::PartDefinition>(elements, "Engine");
    ASSERT_NE(vehicle, nullptr);
    ASSERT_NE(engine, nullptr);
    ASSERT_NE(definition, nullptr);
    EXPECT_EQ(engine->owningDefinition(), vehicle);
    ASSERT_EQ(engine->definition().size(), 1u);
    EXPECT_EQ(engine->definition()[0], definition);
    ASSERT_EQ(vehicle->ownedPart().size(), 1u);
    EXPECT_EQ(vehicle->ownedPart()[0], engine);
    const auto mass = named<SysMLv2::Entities::AttributeUsage>(elements, "mass");
    ASSERT_NE(mass, nullptr);
    std::shared_ptr<KerML::Entities::FeatureValue> value;
    for (const auto& child : mass->ownedElements()) {
        if (auto candidate = std::dynamic_pointer_cast<KerML::Entities::FeatureValue>(child)) value = candidate;
    }
    ASSERT_NE(value, nullptr);
    const auto literal = std::dynamic_pointer_cast<KerML::Entities::LiteralRational>(value->value());
    ASSERT_NE(literal, nullptr);
    EXPECT_DOUBLE_EQ(literal->value(), 12.5);
}

TEST(TestSysMLParser, DefinitionFamilies) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "attribute def Length; item def Cargo; port def P; connection def C; interface def I; "
        "action def A; calc def Calculation; requirement def R; concern def Concern; "
        "case def Case; analysis def Analysis; verification def Verification; "
        "view def View; viewpoint def Viewpoint; rendering def Rendering; metadata def Metadata;");
    ASSERT_TRUE(errors.empty());
    EXPECT_NE(named<SysMLv2::Entities::AttributeDefinition>(elements, "Length"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::ItemDefinition>(elements, "Cargo"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::PortDefinition>(elements, "P"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::ConnectionDefinition>(elements, "C"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::InterfaceDefinition>(elements, "I"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::ActionDefinition>(elements, "A"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::CalculationDefinition>(elements, "Calculation"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::RequirementDefinition>(elements, "R"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::ConcernDefinition>(elements, "Concern"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::CaseDefinition>(elements, "Case"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::AnalysisCaseDefinition>(elements, "Analysis"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::VerificationCaseDefinition>(elements, "Verification"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::ViewDefinition>(elements, "View"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::ViewpointDefinition>(elements, "Viewpoint"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::RenderingDefinition>(elements, "Rendering"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::MetadataDefinition>(elements, "Metadata"), nullptr);
}

TEST(TestSysMLParser, SpecializationMultiplicityAndPrefixes) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "abstract part def Base; part def Derived specializes Base { in attribute values : Integer[0..*] nonunique; }");
    ASSERT_TRUE(errors.empty());
    const auto base = named<SysMLv2::Entities::PartDefinition>(elements, "Base");
    const auto derived = named<SysMLv2::Entities::PartDefinition>(elements, "Derived");
    ASSERT_NE(base, nullptr);
    ASSERT_NE(derived, nullptr);
    EXPECT_TRUE(base->isAbstract());
    ASSERT_EQ(derived->ownedSubclassification().size(), 1u);
    EXPECT_EQ(derived->ownedSubclassification()[0]->general(), base);
    const auto values = named<SysMLv2::Entities::AttributeUsage>(elements, "values");
    ASSERT_NE(values, nullptr);
    EXPECT_EQ(values->direction(), KerML::Entities::IN);
    EXPECT_FALSE(values->isOrdered());
    EXPECT_FALSE(values->isUnique());
    ASSERT_TRUE(values->multiplicity().has_value());
    ASSERT_NE(*values->multiplicity(), nullptr);
    EXPECT_EQ((*values->multiplicity())->minimum(), 0u);
    EXPECT_TRUE((*values->multiplicity())->isUnlimited());
}

TEST(TestSysMLParser, SyntaxErrorsHaveNoNullEntries) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("part def ;");
    ASSERT_FALSE(errors.empty());
    for (const auto& error : errors) EXPECT_NE(error, nullptr);
}

TEST(TestSysMLParser, ListenerCanWalkAndBeReused) {
    SysMLv2ListenerImplementation listener;
    for (const auto name : {"FirstModel", "SecondModel"}) {
        antlr4::ANTLRInputStream input(std::string("part def ") + name + ";");
        SysMLv2Lexer lexer(&input);
        antlr4::CommonTokenStream tokens(&lexer);
        SysMLv2Parser parser(&tokens);
        auto tree = parser.start();
        ASSERT_EQ(parser.getNumberOfSyntaxErrors(), 0u);
        antlr4::tree::ParseTreeWalker::DEFAULT.walk(&listener, tree);
        const auto elements = listener.getElements();
        EXPECT_NE(named<SysMLv2::Entities::PartDefinition>(elements, name), nullptr);
        size_t count = 0;
        for (const auto& element : elements) if (std::dynamic_pointer_cast<SysMLv2::Entities::PartDefinition>(element)) ++count;
        EXPECT_EQ(count, 1u);
    }
}

TEST(TestSysMLParser, ImportsAliasesAndQualifiedNames) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package Types { part def Engine; } package Other { part def Engine; } "
        "package Model { private import Types::*; alias Motor for Types::Engine; part a : Engine; part b : Motor; part c : Other::Engine; }");
    ASSERT_TRUE(errors.empty());
    const auto a = named<SysMLv2::Entities::PartUsage>(elements, "a");
    const auto b = named<SysMLv2::Entities::PartUsage>(elements, "b");
    const auto c = named<SysMLv2::Entities::PartUsage>(elements, "c");
    ASSERT_NE(a, nullptr);
    ASSERT_NE(b, nullptr);
    ASSERT_NE(c, nullptr);
    ASSERT_EQ(a->definition().size(), 1u);
    ASSERT_EQ(b->definition().size(), 1u);
    ASSERT_EQ(c->definition().size(), 1u);
    EXPECT_EQ(a->definition()[0], b->definition()[0]);
    EXPECT_NE(a->definition()[0], c->definition()[0]);
    EXPECT_EQ(a->definition()[0]->owner()->declaredName().value_or(""), "Types");
    EXPECT_EQ(c->definition()[0]->owner()->declaredName().value_or(""), "Other");
}

TEST(TestSysMLParser, ConnectionEndsAndReferenceSubsetting) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "part def System { port a; port b; connection link connect a to b; }");
    ASSERT_TRUE(errors.empty());
    const auto connection = named<SysMLv2::Entities::ConnectionUsage>(elements, "link");
    ASSERT_NE(connection, nullptr);
    ASSERT_EQ(connection->connectorEnd().size(), 2u);
    for (const auto& end : connection->connectorEnd()) {
        ASSERT_TRUE(end->ownedReferenceSubsetting().has_value());
        const auto target = (*end->ownedReferenceSubsetting())->subsettedFeature();
        ASSERT_NE(target, nullptr);
        EXPECT_NE(std::dynamic_pointer_cast<SysMLv2::Entities::PortUsage>(target), nullptr);
    }
}

TEST(TestSysMLParser, EnumerationsVariantsAndRequirementSubjects) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "enum def Color { enum red; enum green; } variation part def Choice { variant part selected; } "
        "requirement def R { subject target; }");
    ASSERT_TRUE(errors.empty());
    const auto color = named<SysMLv2::Entities::EnumerationDefinition>(elements, "Color");
    ASSERT_NE(color, nullptr);
    EXPECT_NE(named<SysMLv2::Entities::EnumerationUsage>(elements, "red"), nullptr);
    const auto choice = named<SysMLv2::Entities::PartDefinition>(elements, "Choice");
    ASSERT_NE(choice, nullptr);
    EXPECT_TRUE(choice->isVariation());
    ASSERT_EQ(choice->variantMembership().size(), 1u);
    ASSERT_NE(choice->variantMembership()[0]->ownedVariantUsage(), nullptr);
    EXPECT_EQ(choice->variantMembership()[0]->ownedVariantUsage()->declaredName().value_or(""), "selected");
    bool hasSubject = false;
    for (const auto& element : elements) {
        if (auto subject = std::dynamic_pointer_cast<SysMLv2::Entities::SubjectMembership>(element)) {
            hasSubject = true;
            ASSERT_NE(subject->memberElement(), nullptr);
            EXPECT_EQ(subject->memberElement()->declaredName().value_or(""), "target");
        }
    }
    EXPECT_TRUE(hasSubject);
}

TEST(TestSysMLParser, ConditionalExpressionsKeepArgumentOrder) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "attribute chosen : Integer = if true ? 10 else 20;");
    ASSERT_TRUE(errors.empty());
    const auto chosen = named<SysMLv2::Entities::AttributeUsage>(elements, "chosen");
    ASSERT_NE(chosen, nullptr);
    std::shared_ptr<KerML::Entities::FeatureValue> value;
    for (const auto& child : chosen->ownedElements()) {
        if (auto candidate = std::dynamic_pointer_cast<KerML::Entities::FeatureValue>(child)) value = candidate;
    }
    ASSERT_NE(value, nullptr);
    const auto condition = std::dynamic_pointer_cast<KerML::Entities::OperatorExpression>(value->value());
    ASSERT_NE(condition, nullptr);
    EXPECT_EQ(condition->operatorName(), "if");
    ASSERT_EQ(condition->argument().size(), 3u);
    auto first = std::dynamic_pointer_cast<KerML::Entities::LiteralInteger>(condition->argument()[1]);
    auto second = std::dynamic_pointer_cast<KerML::Entities::LiteralInteger>(condition->argument()[2]);
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    EXPECT_EQ(first->value(), 10);
    EXPECT_EQ(second->value(), 20);
}

TEST(TestSysMLParser, DependencyAndExplicitCommentTargets) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "part def Source; part def Target; dependency relation from Source to Target; "
        "comment note about Target /* explanation */");
    ASSERT_TRUE(errors.empty());
    auto source = named<SysMLv2::Entities::PartDefinition>(elements, "Source");
    auto target = named<SysMLv2::Entities::PartDefinition>(elements, "Target");
    auto dependency = named<KerML::Entities::Dependency>(elements, "relation");
    ASSERT_NE(dependency, nullptr);
    ASSERT_EQ(dependency->client().size(), 1u);
    ASSERT_EQ(dependency->supplier().size(), 1u);
    EXPECT_EQ(dependency->client()[0], source);
    EXPECT_EQ(dependency->supplier()[0], target);
    auto comment = named<KerML::Entities::Comment>(elements, "note");
    ASSERT_NE(comment, nullptr);
    ASSERT_EQ(comment->annotatedElements().size(), 1u);
    EXPECT_EQ(comment->annotatedElements()[0], target);
}

TEST(TestSysMLParser, FeatureSpecializationRedefinition) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { "
        "  part def Vehicle { attribute mass : Real; } "
        "  part def Car :> Vehicle { attribute carMass :>> mass; } "
        "}");
    ASSERT_TRUE(errors.empty());
    const auto carMass = named<SysMLv2::Entities::AttributeUsage>(elements, "carMass");
    ASSERT_NE(carMass, nullptr);
    ASSERT_EQ(carMass->ownedRedefinition().size(), 1u);
    const auto redef = carMass->ownedRedefinition()[0];
    ASSERT_NE(redef, nullptr);
    ASSERT_NE(redef->redefinedFeature(), nullptr);
    EXPECT_EQ(redef->redefinedFeature()->declaredName(), "mass");
    EXPECT_EQ(redef->redefiningFeature(), carMass);
}

TEST(TestSysMLParser, AnonymousRedefinitionUsage) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { "
        "  part def Vehicle { attribute mass : Real; } "
        "  part def Car :> Vehicle { :>> mass; } "
        "}");
    ASSERT_TRUE(errors.empty());
    std::shared_ptr<KerML::Entities::Feature> redefFeature;
    for (const auto& elem : elements) {
        if (auto feat = std::dynamic_pointer_cast<KerML::Entities::Feature>(elem)) {
            // (`:>> mass` has no declared name: it is known by the name of the feature it redefines)
            if (!feat->declaredName().has_value() && feat->effectiveName() == "mass" && !feat->ownedRedefinition().empty()) {
                redefFeature = feat;
                break;
            }
        }
    }
    ASSERT_NE(redefFeature, nullptr);
    EXPECT_FALSE(redefFeature->declaredName().has_value());
    EXPECT_EQ(redefFeature->effectiveName(), "mass");
    ASSERT_EQ(redefFeature->ownedRedefinition().size(), 1u);
    const auto redef = redefFeature->ownedRedefinition()[0];
    ASSERT_NE(redef, nullptr);
    ASSERT_NE(redef->redefinedFeature(), nullptr);
    EXPECT_EQ(redef->redefinedFeature()->declaredName(), "mass");
    EXPECT_EQ(redef->redefiningFeature(), redefFeature);
}

// (the lexer reads an unrestricted name up to the next quote, so an escaped quote `\'` is not written in a text; the other escapes are)
TEST(TestSysMLParser, UnrestrictedNamesAreStoredWithoutQuotesAndEscapes) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { attribute '!=' : Real; attribute 'a\\tb' : Real; attribute 'c\\\\d' : Real; attribute <'x y'> 'z' : Real; part def 'Mein Auto'; alias 'A B' for 'Mein Auto'; }");
    ASSERT_TRUE(errors.empty());
    EXPECT_NE(named<KerML::Entities::Feature>(elements, "!="), nullptr);
    EXPECT_EQ(named<KerML::Entities::Feature>(elements, "'!='"), nullptr);
    EXPECT_NE(named<KerML::Entities::Feature>(elements, "a\tb"), nullptr);
    EXPECT_NE(named<KerML::Entities::Feature>(elements, "c\\d"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::PartDefinition>(elements, "Mein Auto"), nullptr);
    const auto z = named<KerML::Entities::Feature>(elements, "z");
    ASSERT_NE(z, nullptr);
    EXPECT_EQ(z->declaredShortName(), "x y");
}

TEST(TestSysMLParser, NameEscapingRoundTrips) {
    using KerML::Names::escapeName;
    using KerML::Names::unescapeName;
    EXPECT_EQ(unescapeName("'a\\'b'"), "a'b");
    EXPECT_EQ(unescapeName("'a\\\\b'"), "a\\b");
    EXPECT_EQ(unescapeName("'\\'q\\''"), "'q'");   // (a name that starts and ends with a quote: unquoted once)
    EXPECT_EQ(unescapeName("'t\\tn\\nr\\rb\\bf\\f\\\"'"), "t\tn\nr\rb\bf\f\"");
    EXPECT_EQ(unescapeName("plain"), "plain");
    EXPECT_EQ(unescapeName("'q'"), "q");
    EXPECT_EQ(escapeName("plain_1"), "plain_1");
    EXPECT_EQ(escapeName("1abc"), "'1abc'");
    EXPECT_EQ(escapeName("!="), "'!='");
    EXPECT_EQ(escapeName("a b"), "'a b'");
    EXPECT_EQ(escapeName("a'b"), "'a\\'b'");
    EXPECT_EQ(escapeName("tab\t"), "'tab\\t'");
    EXPECT_EQ(escapeName(""), "''");
    // reserved words are no basic names
    for (const char* word : {"not", "xor", "if", "action", "in", "and", "or", "implies", "meta", "istype", "hastype", "state", "view", "succession", "allocation", "true", "null"}) {
        EXPECT_EQ(escapeName(word), std::string("'") + word + "'") << word;
        EXPECT_TRUE(KerML::Names::isReservedWord(word)) << word;
    }
    EXPECT_EQ(escapeName("Not"), "Not");   // (the words are lower case)
    EXPECT_EQ(escapeName("notes"), "notes");
    EXPECT_FALSE(KerML::Names::isReservedWord("notes"));
    EXPECT_FALSE(KerML::Names::isReservedWord(""));
    EXPECT_EQ(KerML::Names::reservedWordCount(), 174u);
    EXPECT_TRUE(std::is_sorted(KerML::Names::reservedWordsBegin(), KerML::Names::reservedWordsBegin() + KerML::Names::reservedWordCount(),
                               [](const char* a, const char* b) { return std::string(a) < std::string(b); }));
    for (const std::string name : {"a'b", "'q'", "x\\y", "t\tn\nr\rb\bf\f", "plain", "!=", "a b", "\"quoted\""}) {
        EXPECT_EQ(unescapeName(escapeName(name)), name) << name;
    }
}

TEST(TestSysMLParser, AnonymousRedefinitionHasNoDeclaredName) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { part def A { part p; } part def B :> A { part :>> p; part q :>> p; :>> p; } }");
    ASSERT_TRUE(errors.empty());
    size_t redefiningP = 0;
    for (const auto& element : elements) {
        const auto feature = std::dynamic_pointer_cast<KerML::Entities::Feature>(element);
        if (!feature || feature->ownedRedefinition().empty() || feature->declaredName().has_value()) continue;
        EXPECT_EQ(feature->effectiveName(), "p");
        ++redefiningP;
    }
    EXPECT_EQ(redefiningP, 2u);   // (`part :>> p` and `:>> p`; `q :>> p` has its own name)
}

TEST(TestSysMLParser, IndividualDefinitionUsageAndDirection) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { individual part def Car; individual part myCar : Car; in part p : Car; }");
    ASSERT_TRUE(errors.empty());
    const auto car = named<SysMLv2::Entities::PartDefinition>(elements, "Car");
    const auto myCar = named<SysMLv2::Entities::PartUsage>(elements, "myCar");
    const auto p = named<SysMLv2::Entities::PartUsage>(elements, "p");
    ASSERT_NE(car, nullptr);
    ASSERT_NE(myCar, nullptr);
    ASSERT_NE(p, nullptr);

    EXPECT_TRUE(car->isIndividual());

    EXPECT_TRUE(myCar->isIndividual());
    EXPECT_FALSE(myCar->direction().has_value());
    ASSERT_EQ(myCar->occurrenceDefinition().size(), 1u);
    EXPECT_EQ(myCar->occurrenceDefinition()[0], car);
    EXPECT_EQ(myCar->individualDefinition(), car);
    ASSERT_EQ(myCar->partDefinition().size(), 1u);
    EXPECT_EQ(myCar->partDefinition()[0], car);

    ASSERT_TRUE(p->direction().has_value());
    EXPECT_EQ(*p->direction(), KerML::Entities::IN);
}

TEST(TestSysMLParser, IndividualUsageDirectionAndOccurrenceDefinition) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { individual def Earth; in individual e : Earth; }");
    ASSERT_TRUE(errors.empty());
    const auto earth = named<SysMLv2::Entities::OccurrenceDefinition>(elements, "Earth");
    const auto e = named<SysMLv2::Entities::OccurrenceUsage>(elements, "e");
    ASSERT_NE(earth, nullptr);
    ASSERT_NE(e, nullptr);
    EXPECT_TRUE(earth->isIndividual());

    EXPECT_TRUE(e->isIndividual());
    ASSERT_TRUE(e->direction().has_value());
    EXPECT_EQ(*e->direction(), KerML::Entities::IN);
    EXPECT_EQ(e->individualDefinition(), earth);
    ASSERT_EQ(e->occurrenceDefinition().size(), 1u);
    EXPECT_EQ(e->occurrenceDefinition()[0], earth);
}

TEST(TestSysMLParser, PortionUsagesSetIsIndividualAndPortionKind) {
    // "individual snapshot s1 : Earth;" hits the individual_usage rule with an
    // optional portion_kind; "timeslice t1 : Earth;" hits portion_usage, whose
    // KEYWORD_INDIVIDUAL is optional and absent here.
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "individual def Earth; individual snapshot s1 : Earth; timeslice t1 : Earth;");
    ASSERT_TRUE(errors.empty());
    const auto s1 = named<SysMLv2::Entities::OccurrenceUsage>(elements, "s1");
    const auto t1 = named<SysMLv2::Entities::OccurrenceUsage>(elements, "t1");
    ASSERT_NE(s1, nullptr);
    ASSERT_NE(t1, nullptr);

    EXPECT_TRUE(s1->isIndividual());
    ASSERT_TRUE(s1->portionKind().has_value());
    EXPECT_EQ(*s1->portionKind(), SysMLv2::Entities::PortionKind::snapshot);

    EXPECT_FALSE(t1->isIndividual());
    // No direction keyword: direction must stay unset (Feature default is std::nullopt).
    EXPECT_FALSE(s1->direction().has_value());
    EXPECT_FALSE(t1->direction().has_value());
    ASSERT_TRUE(t1->portionKind().has_value());
    EXPECT_EQ(*t1->portionKind(), SysMLv2::Entities::PortionKind::timeslice);
}

TEST(TestSysMLParser, PartUsageWithOccurrencePrefixPortionKindAndDirection) {
    // "out snapshot part sp : Car;" is a part_usage, whose portion_kind and
    // direction both live in its occurrence_usage_prefix, not in a dedicated
    // portion/individual usage rule.
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "part def Car; out snapshot part sp : Car;");
    ASSERT_TRUE(errors.empty());
    const auto sp = named<SysMLv2::Entities::PartUsage>(elements, "sp");
    ASSERT_NE(sp, nullptr);
    ASSERT_TRUE(sp->portionKind().has_value());
    EXPECT_EQ(*sp->portionKind(), SysMLv2::Entities::PortionKind::snapshot);
    ASSERT_TRUE(sp->direction().has_value());
    EXPECT_EQ(*sp->direction(), KerML::Entities::OUT);
}

TEST(TestSysMLParser, DerivedDefinitionSnapshotsAcrossUsageKinds) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "item def Widget; item w : Widget; "
        "port def P; port pp : P; "
        "attribute def Weight; attribute wt : Weight; "
        "action def Move; action m : Move; "
        "state def S; state st : S; "
        "requirement def R; requirement r : R; "
        "enum def Color { enum red; } attribute c2 : Color; "
        "connection def Conn; connection cc : Conn; "
        "interface def IF; interface ii : IF; "
        "part def Car; part p : Car;");
    ASSERT_TRUE(errors.empty());

    const auto widget = named<SysMLv2::Entities::ItemDefinition>(elements, "Widget");
    const auto w = named<SysMLv2::Entities::ItemUsage>(elements, "w");
    ASSERT_NE(widget, nullptr);
    ASSERT_NE(w, nullptr);
    ASSERT_EQ(w->itemDefinition().size(), 1u);
    EXPECT_EQ(w->itemDefinition()[0], widget);
    ASSERT_EQ(w->occurrenceDefinition().size(), 1u);
    EXPECT_EQ(w->occurrenceDefinition()[0], widget);

    const auto portDef = named<SysMLv2::Entities::PortDefinition>(elements, "P");
    const auto pp = named<SysMLv2::Entities::PortUsage>(elements, "pp");
    ASSERT_NE(portDef, nullptr);
    ASSERT_NE(pp, nullptr);
    ASSERT_EQ(pp->portDefinition().size(), 1u);
    EXPECT_EQ(pp->portDefinition()[0], portDef);

    const auto weight = named<SysMLv2::Entities::AttributeDefinition>(elements, "Weight");
    const auto wt = named<SysMLv2::Entities::AttributeUsage>(elements, "wt");
    ASSERT_NE(weight, nullptr);
    ASSERT_NE(wt, nullptr);
    ASSERT_EQ(wt->attributeDefinition().size(), 1u);
    EXPECT_EQ(wt->attributeDefinition()[0], weight);

    const auto move = named<SysMLv2::Entities::ActionDefinition>(elements, "Move");
    const auto m = named<SysMLv2::Entities::ActionUsage>(elements, "m");
    ASSERT_NE(move, nullptr);
    ASSERT_NE(m, nullptr);
    ASSERT_EQ(m->actionDefinition().size(), 1u);
    EXPECT_EQ(m->actionDefinition()[0], move);
    ASSERT_EQ(m->occurrenceDefinition().size(), 1u);
    EXPECT_EQ(m->occurrenceDefinition()[0], move);

    const auto stateDef = named<SysMLv2::Entities::StateDefinition>(elements, "S");
    const auto st = named<SysMLv2::Entities::StateUsage>(elements, "st");
    ASSERT_NE(stateDef, nullptr);
    ASSERT_NE(st, nullptr);
    ASSERT_EQ(st->stateDefinition().size(), 1u);
    EXPECT_EQ(st->stateDefinition()[0], stateDef);
    ASSERT_EQ(st->actionDefinition().size(), 1u);
    EXPECT_EQ(st->actionDefinition()[0], stateDef);
    ASSERT_EQ(st->occurrenceDefinition().size(), 1u);
    EXPECT_EQ(st->occurrenceDefinition()[0], stateDef);

    const auto reqDef = named<SysMLv2::Entities::RequirementDefinition>(elements, "R");
    const auto r = named<SysMLv2::Entities::RequirementUsage>(elements, "r");
    ASSERT_NE(reqDef, nullptr);
    ASSERT_NE(r, nullptr);
    EXPECT_EQ(r->requirementDefinition(), reqDef);
    EXPECT_EQ(r->constraintDefinition(), reqDef);
    ASSERT_EQ(r->occurrenceDefinition().size(), 1u);
    EXPECT_EQ(r->occurrenceDefinition()[0], reqDef);

    // "attribute c2 : Color;" uses the attribute_usage rule (KEYWORD_ATTRIBUTE), so c2 is a
    // plain AttributeUsage - not an EnumerationUsage, which only enumerated_value ("enum ...")
    // usages become - so only attributeDefinition (not enumerationDefinition) applies here.
    const auto colorDef = named<SysMLv2::Entities::EnumerationDefinition>(elements, "Color");
    const auto c2 = named<SysMLv2::Entities::AttributeUsage>(elements, "c2");
    ASSERT_NE(colorDef, nullptr);
    ASSERT_NE(c2, nullptr);
    ASSERT_EQ(c2->attributeDefinition().size(), 1u);
    EXPECT_EQ(c2->attributeDefinition()[0], colorDef);

    const auto connDef = named<SysMLv2::Entities::ConnectionDefinition>(elements, "Conn");
    const auto cc = named<SysMLv2::Entities::ConnectionUsage>(elements, "cc");
    ASSERT_NE(connDef, nullptr);
    ASSERT_NE(cc, nullptr);
    ASSERT_EQ(cc->connectionDefinition().size(), 1u);
    EXPECT_EQ(cc->connectionDefinition()[0], connDef);
    ASSERT_EQ(cc->partDefinition().size(), 1u);
    EXPECT_EQ(cc->partDefinition()[0], connDef);

    const auto ifDef = named<SysMLv2::Entities::InterfaceDefinition>(elements, "IF");
    const auto ii = named<SysMLv2::Entities::InterfaceUsage>(elements, "ii");
    ASSERT_NE(ifDef, nullptr);
    ASSERT_NE(ii, nullptr);
    ASSERT_EQ(ii->interfaceDefinition().size(), 1u);
    EXPECT_EQ(ii->interfaceDefinition()[0], ifDef);
    ASSERT_EQ(ii->connectionDefinition().size(), 1u);
    EXPECT_EQ(ii->connectionDefinition()[0], ifDef);

    const auto car = named<SysMLv2::Entities::PartDefinition>(elements, "Car");
    const auto p = named<SysMLv2::Entities::PartUsage>(elements, "p");
    ASSERT_NE(car, nullptr);
    ASSERT_NE(p, nullptr);
    ASSERT_EQ(p->partDefinition().size(), 1u);
    EXPECT_EQ(p->partDefinition()[0], car);
    ASSERT_EQ(p->itemDefinition().size(), 1u);
    EXPECT_EQ(p->itemDefinition()[0], car);
    ASSERT_EQ(p->occurrenceDefinition().size(), 1u);
    EXPECT_EQ(p->occurrenceDefinition()[0], car);
}

TEST(TestSysMLParser, ConstraintDefinitionViaPredicateTyping) {
    // NOTE: the SysMLv2.g4 constraint_definition rule ("occurrence_definition_prefix?
    // definition_declaration calculation_body") is missing the "KEYWORD_CONSTRAINT
    // KEYWORD_DEF" pair that every other *_definition rule has (e.g. calculation_definition),
    // so a "constraint def X;" declaration cannot currently be parsed at all - it is not
    // reachable from any start/definition_element alternative. ConstraintUsage::constraintDefinition
    // is populated whenever a constraint is typed by anything derived from KerML::Predicate, so this
    // is exercised here with a plain KerML predicate declaration instead.
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "predicate IsPositive; constraint c : IsPositive;");
    ASSERT_TRUE(errors.empty());
    const auto pred = named<KerML::Entities::Predicate>(elements, "IsPositive");
    const auto c = named<SysMLv2::Entities::ConstraintUsage>(elements, "c");
    ASSERT_NE(pred, nullptr);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->constraintDefinition(), pred);
}

namespace {
// Counts how many parsed elements carry the given declaredName. Used below to confirm that
// a nested declaration's name is NOT leaking onto some other (usually enclosing) element -
// the symptom of review defect B, where an empty enter/exit handler for the enclosing
// construct let exitUsage_declaration/exitDefinition_declaration apply identification to
// the wrong element on the ParentStack.
int countNamed(const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements, const std::string& name) {
    int count = 0;
    for (const auto& element : elements) {
        if (element && element->declaredName().value_or("") == name) ++count;
    }
    return count;
}
}

// Regression tests for review defect B: 15 (+1) SysMLv2ListenerImplementation handlers had
// empty enter/exit bodies. Because exitUsage_declaration/exitDefinition_declaration apply
// identification to ParentStack.top(), an empty handler for the enclosing construct let a
// nested declaration's name overwrite the enclosing element's name instead of its own. Each
// test below checks: (1) the outer package is still named "P", (2) the expected element
// exists with the expected metaclass and name, and (3) no other element in the model carries
// the inner declaration's name (i.e. it was not misapplied to the enclosing element).

TEST(TestSysMLParser, UseCaseDefinitionWithActorAndObjectiveKeepsOwnIdentity) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { use case def U { actor a; objective o; } }");
    ASSERT_TRUE(errors.empty());

    const auto pkg = named<KerML::Entities::Package>(elements, "P");
    ASSERT_NE(pkg, nullptr);

    const auto useCaseDef = named<SysMLv2::Entities::UseCaseDefinition>(elements, "U");
    ASSERT_NE(useCaseDef, nullptr);

    const auto actor = named<SysMLv2::Entities::PartUsage>(elements, "a");
    ASSERT_NE(actor, nullptr);
    const auto objective = named<SysMLv2::Entities::RequirementUsage>(elements, "o");
    ASSERT_NE(objective, nullptr);

    // Before the fix, "U" (the use case definition's own name) was overwritten by "a" or "o"
    // (the last-exited nested declaration), because Use_case_definition/Actor_usage/
    // Objective_requirement_usage had empty handlers.
    EXPECT_EQ(countNamed(elements, "U"), 1);
    EXPECT_EQ(countNamed(elements, "a"), 1);
    EXPECT_EQ(countNamed(elements, "o"), 1);
}

TEST(TestSysMLParser, RequirementDefinitionWithConstraintKeepsOwnIdentity) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { requirement def R { require constraint c; } }");
    ASSERT_TRUE(errors.empty());

    const auto pkg = named<KerML::Entities::Package>(elements, "P");
    ASSERT_NE(pkg, nullptr);

    const auto reqDef = named<SysMLv2::Entities::RequirementDefinition>(elements, "R");
    ASSERT_NE(reqDef, nullptr);

    const auto constraint = named<SysMLv2::Entities::ConstraintUsage>(elements, "c");
    ASSERT_NE(constraint, nullptr);

    // Before the fix, "R" was overwritten by "c" because Requirement_constraint_usage had an
    // empty handler and did not push its own ConstraintUsage onto the ParentStack.
    EXPECT_EQ(countNamed(elements, "R"), 1);
    EXPECT_EQ(countNamed(elements, "c"), 1);
}

TEST(TestSysMLParser, RequirementDefinitionWithFramedConcernKeepsOwnIdentity) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { requirement def R { frame constraint c; } }");
    ASSERT_TRUE(errors.empty());

    const auto pkg = named<KerML::Entities::Package>(elements, "P");
    ASSERT_NE(pkg, nullptr);

    const auto reqDef = named<SysMLv2::Entities::RequirementDefinition>(elements, "R");
    ASSERT_NE(reqDef, nullptr);

    const auto concern = named<SysMLv2::Entities::ConcernUsage>(elements, "c");
    ASSERT_NE(concern, nullptr);

    EXPECT_EQ(countNamed(elements, "R"), 1);
    EXPECT_EQ(countNamed(elements, "c"), 1);
}

TEST(TestSysMLParser, StateDefinitionWithEntryActionKeepsOwnIdentity) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { state def S { entry; } }");
    ASSERT_TRUE(errors.empty());

    const auto pkg = named<KerML::Entities::Package>(elements, "P");
    ASSERT_NE(pkg, nullptr);

    const auto stateDef = named<SysMLv2::Entities::StateDefinition>(elements, "S");
    ASSERT_NE(stateDef, nullptr);

    // Before the fix, State_perform_action_uage (the rule actually matched by a bare
    // "entry;") had an empty handler, so identification from its inner action_body could
    // corrupt whichever element was on top of the ParentStack (here, the enclosing
    // StateDefinition itself would lose its name "S").
    EXPECT_EQ(countNamed(elements, "S"), 1);
}

TEST(TestSysMLParser, UseCaseDefinitionWithSeparateUsageKeepsOwnIdentity) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { use case def U; use case u : U; }");
    ASSERT_TRUE(errors.empty());

    const auto pkg = named<KerML::Entities::Package>(elements, "P");
    ASSERT_NE(pkg, nullptr);

    const auto useCaseDef = named<SysMLv2::Entities::UseCaseDefinition>(elements, "U");
    ASSERT_NE(useCaseDef, nullptr);
    const auto useCaseUsage = named<SysMLv2::Entities::UseCaseUsage>(elements, "u");
    ASSERT_NE(useCaseUsage, nullptr);

    // Before the fix, Use_case_definition had an empty handler, so exitDefinition_declaration
    // applied "U"'s identification to the enclosing Package instead of a UseCaseDefinition.
    EXPECT_EQ(countNamed(elements, "P"), 1);
    EXPECT_EQ(countNamed(elements, "U"), 1);
    EXPECT_EQ(countNamed(elements, "u"), 1);
}


// ---- AP8: expression grammar in SysML v2 textual notation ----
namespace {
std::shared_ptr<KerML::Entities::Expression> sysmlAttributeValue(const std::string& expression) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("attribute x = " + expression + ";");
    if (!errors.empty()) {
        ADD_FAILURE() << "syntax error in '" << expression << "': " << errors.front()->description();
        return nullptr;
    }
    for (const auto& element : elements) {
        // The feature value of the attribute (the arguments of an invocation own feature values of their own).
        if (auto value = std::dynamic_pointer_cast<KerML::Entities::FeatureValue>(element)) {
            if (value->featureWithValue() && value->featureWithValue()->declaredName() == "x") return value->value();
        }
    }
    ADD_FAILURE() << "no feature value for '" << expression << "'";
    return nullptr;
}
}

TEST(TestSysMLExpressions, PrecedenceOfArithmeticAndLogicalOperators) {
    using namespace KerML::Entities;
    const auto sum = std::dynamic_pointer_cast<OperatorExpression>(sysmlAttributeValue("2 * 3 + 1"));
    ASSERT_NE(sum, nullptr);
    EXPECT_EQ(sum->operatorName(), "+");
    ASSERT_EQ(sum->argument().size(), 2u);
    const auto product = std::dynamic_pointer_cast<OperatorExpression>(sum->argument()[0]);
    ASSERT_NE(product, nullptr);
    EXPECT_EQ(product->operatorName(), "*");
    ASSERT_EQ(product->argument().size(), 2u);
    EXPECT_NE(std::dynamic_pointer_cast<LiteralInteger>(sum->argument()[1]), nullptr);

    const auto disjunction = std::dynamic_pointer_cast<OperatorExpression>(sysmlAttributeValue("a or b and c"));
    ASSERT_NE(disjunction, nullptr);
    EXPECT_EQ(disjunction->operatorName(), "or");
    ASSERT_EQ(disjunction->argument().size(), 2u);
    EXPECT_NE(std::dynamic_pointer_cast<FeatureReferenceExpression>(disjunction->argument()[0]), nullptr);
    const auto conjunction = std::dynamic_pointer_cast<OperatorExpression>(disjunction->argument()[1]);
    ASSERT_NE(conjunction, nullptr);
    EXPECT_EQ(conjunction->operatorName(), "and");
}

TEST(TestSysMLExpressions, CastUnaryConditionalIndexAndUnits) {
    using namespace KerML::Entities;
    const auto power = std::dynamic_pointer_cast<OperatorExpression>(sysmlAttributeValue("-x ** 2"));
    ASSERT_NE(power, nullptr);
    EXPECT_EQ(power->operatorName(), "**");
    const auto negation = std::dynamic_pointer_cast<OperatorExpression>(power->argument()[0]);
    ASSERT_NE(negation, nullptr);
    EXPECT_EQ(negation->operatorName(), "-");
    EXPECT_EQ(negation->argument().size(), 1u);

    const auto cast = std::dynamic_pointer_cast<OperatorExpression>(sysmlAttributeValue("x as T"));
    ASSERT_NE(cast, nullptr);
    EXPECT_EQ(cast->operatorName(), "as");
    ASSERT_EQ(cast->argument().size(), 2u);
    const auto type = std::dynamic_pointer_cast<InstantiationExpression>(cast->argument()[1]);
    ASSERT_NE(type, nullptr);
    ASSERT_NE(type->instantiatedType(), nullptr);
    EXPECT_EQ(type->instantiatedType()->declaredName().value_or(""), "T");

    const auto conditional = std::dynamic_pointer_cast<OperatorExpression>(sysmlAttributeValue("if a ? 1 else 2"));
    ASSERT_NE(conditional, nullptr);
    EXPECT_EQ(conditional->operatorName(), "if");
    EXPECT_EQ(conditional->argument().size(), 3u);

    const auto index = std::dynamic_pointer_cast<IndexExpression>(sysmlAttributeValue("a#(1)"));
    ASSERT_NE(index, nullptr);
    EXPECT_EQ(index->argument().size(), 2u);

    const auto bracket = std::dynamic_pointer_cast<OperatorExpression>(sysmlAttributeValue("273.15 [K]"));
    ASSERT_NE(bracket, nullptr);
    EXPECT_EQ(bracket->operatorName(), "[");
    ASSERT_EQ(bracket->argument().size(), 2u);
    const auto number = std::dynamic_pointer_cast<LiteralRational>(bracket->argument()[0]);
    ASSERT_NE(number, nullptr);
    EXPECT_DOUBLE_EQ(number->value(), 273.15);
}

TEST(TestSysMLExpressions, InvocationsAndCollectionOperators) {
    using namespace KerML::Entities;
    const auto call = std::dynamic_pointer_cast<InvocationExpression>(sysmlAttributeValue("f(1, 2 + 3)"));
    ASSERT_NE(call, nullptr);
    ASSERT_NE(call->instantiatedType(), nullptr);
    EXPECT_EQ(call->instantiatedType()->declaredName().value_or(""), "f");
    EXPECT_EQ(call->argument().size(), 2u);
    // The abstract syntax: a membership of the invoked type, then one parameter membership per argument.
    ASSERT_EQ(call->ownedRelationship().size(), 3u);
    const auto typeMembership = std::dynamic_pointer_cast<Membership>(call->ownedRelationship()[0]);
    ASSERT_NE(typeMembership, nullptr);
    EXPECT_EQ(std::dynamic_pointer_cast<OwningMembership>(typeMembership), nullptr);
    EXPECT_EQ(typeMembership->memberElement().get(), call->instantiatedType().get());
    EXPECT_NE(std::dynamic_pointer_cast<ParameterMembership>(call->ownedRelationship()[1]), nullptr);
    EXPECT_NE(std::dynamic_pointer_cast<ParameterMembership>(call->ownedRelationship()[2]), nullptr);

    const auto select = std::dynamic_pointer_cast<OperatorExpression>(sysmlAttributeValue("s->select {in x; x > 0}"));
    ASSERT_NE(select, nullptr);
    EXPECT_EQ(select->operatorName(), "->");
    ASSERT_EQ(select->argument().size(), 2u);

    const auto chain = std::dynamic_pointer_cast<FeatureChainExpression>(sysmlAttributeValue("a.b.c"));
    ASSERT_NE(chain, nullptr);
    ASSERT_NE(chain->targetFeature(), nullptr);
    EXPECT_EQ(chain->targetFeature()->declaredName().value_or(""), "c");
}

TEST(TestSysMLExpressions, ExpressionsInConstraintsAndCalculations) {
    const auto result = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { attribute def Mass; part def V { attribute m : Mass = 1.5 [kg]; attribute n = m * 2 + 1;"
        " constraint limit { m <= 10 [kg] and n > 0 } } "
        "calc def Half { in x : Real; x / 2 } "
        "action def A { in n : Integer; if n > 0 { } else { } } }");
    EXPECT_TRUE(result.second.empty()) << (result.second.empty() ? "" : result.second.front()->description());
}

// ---- Phase 2 gate: constructs of the standard library that the grammar used to reject ----
namespace {
template<class T>
std::shared_ptr<T> gateNamed(const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements, const std::string& name) {
    for (const auto& element : elements) {
        if (element && element->declaredName() == name) {
            if (auto typed = std::dynamic_pointer_cast<T>(element)) return typed;
        }
    }
    return nullptr;
}
}

TEST(TestSysMLListener, EndUsageOwnsItsCrossFeature) {
    // SysML 8.2.2.6: EndUsagePrefix = 'end' ( OwnedCrossFeatureMember )?
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "part def Hub; connection def C { end connectingHub [1..*] part hub : Hub; }");
    ASSERT_TRUE(errors.empty());
    const auto hub = gateNamed<SysMLv2::Entities::PartUsage>(elements, "hub");
    const auto cross = gateNamed<SysMLv2::Entities::ReferenceUsage>(elements, "connectingHub");
    ASSERT_NE(hub, nullptr);
    ASSERT_NE(cross, nullptr);
    EXPECT_TRUE(hub->isEnd());
    EXPECT_FALSE(cross->isEnd());
    EXPECT_EQ(cross->owner(), hub);
    ASSERT_TRUE(hub->crossFeature().has_value());
    EXPECT_EQ(hub->crossFeature().value(), cross);
    EXPECT_TRUE(cross->multiplicity().has_value());
    EXPECT_FALSE(hub->multiplicity().has_value());
}

TEST(TestSysMLListener, DirectedAttributeCalcAndReferenceUsagesKeepDirection) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "action def A { in attribute a : Real = 1.0; out ref r : Real; inout x = 2; }");
    ASSERT_TRUE(errors.empty());
    const auto action = gateNamed<SysMLv2::Entities::ActionDefinition>(elements, "A");
    const auto a = gateNamed<SysMLv2::Entities::AttributeUsage>(elements, "a");
    const auto r = gateNamed<SysMLv2::Entities::ReferenceUsage>(elements, "r");
    const auto x = gateNamed<SysMLv2::Entities::ReferenceUsage>(elements, "x");
    ASSERT_NE(action, nullptr);
    ASSERT_NE(a, nullptr);
    ASSERT_NE(r, nullptr);
    ASSERT_NE(x, nullptr);
    EXPECT_EQ(a->direction(), KerML::Entities::IN);
    EXPECT_EQ(r->direction(), KerML::Entities::OUT);
    EXPECT_EQ(x->direction(), KerML::Entities::IN_OUT);
    EXPECT_EQ(a->owner(), action);
    EXPECT_EQ(r->owner(), action);
    bool hasValue = false;
    for (const auto& child : a->ownedElements()) {
        if (std::dynamic_pointer_cast<KerML::Entities::FeatureValue>(child)) hasValue = true;
    }
    EXPECT_TRUE(hasValue);
}

TEST(TestSysMLListener, StateDefinitionWithSeveralBodyItems) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "state def S { entry action init; state a; state b; transition first a then b; }");
    ASSERT_TRUE(errors.empty());
    const auto s = gateNamed<SysMLv2::Entities::StateDefinition>(elements, "S");
    const auto a = gateNamed<SysMLv2::Entities::StateUsage>(elements, "a");
    const auto b = gateNamed<SysMLv2::Entities::StateUsage>(elements, "b");
    ASSERT_NE(s, nullptr);
    ASSERT_NE(a, nullptr);
    ASSERT_NE(b, nullptr);
    EXPECT_EQ(a->owner(), s);
    EXPECT_EQ(b->owner(), s);
}

TEST(TestSysMLListener, ReturnParameterInCaseDefinition) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "case def K { subject s; return result : Real; }");
    ASSERT_TRUE(errors.empty());
    const auto k = gateNamed<SysMLv2::Entities::CaseDefinition>(elements, "K");
    const auto result = gateNamed<SysMLv2::Entities::Usage>(elements, "result");
    ASSERT_NE(k, nullptr);
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->owner(), k);
}

TEST(TestSysMLListener, SatisfyWithoutAssertIsARequirementUsage) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "requirement def R; part def P { satisfy requirement req : R; }");
    ASSERT_TRUE(errors.empty());
    const auto p = gateNamed<SysMLv2::Entities::PartDefinition>(elements, "P");
    const auto req = gateNamed<SysMLv2::Entities::SatisfyRequirementUsage>(elements, "req");
    ASSERT_NE(p, nullptr);
    ASSERT_NE(req, nullptr);
    EXPECT_EQ(req->owner(), p);
}

TEST(TestSysMLListener, KerMLOnlyKeywordsAreUsableAsNames) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "part def P { attribute step; attribute bool; attribute function; attribute type; attribute feature; }");
    ASSERT_TRUE(errors.empty());
    for (const char* n : {"step", "bool", "function", "type", "feature"}) {
        const auto u = gateNamed<SysMLv2::Entities::AttributeUsage>(elements, n);
        EXPECT_NE(u, nullptr) << n;
    }
}

TEST(TestSysMLListener, UsageWithBodyExpression) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "calc def C { in x : Real; attribute y = { in z; z + 1 }; }");
    EXPECT_TRUE(errors.empty());
    EXPECT_NE(gateNamed<SysMLv2::Entities::CalculationDefinition>(elements, "C"), nullptr);
    EXPECT_NE(gateNamed<SysMLv2::Entities::AttributeUsage>(elements, "y"), nullptr);
}

namespace {
std::vector<std::shared_ptr<SysMLv2::Entities::MetadataUsage>> metadataUsagesOf(const std::shared_ptr<KerML::Entities::Element>& owner) {
    std::vector<std::shared_ptr<SysMLv2::Entities::MetadataUsage>> result;
    for (const auto& child : owner->ownedElements()) {
        if (auto candidate = std::dynamic_pointer_cast<SysMLv2::Entities::MetadataUsage>(child)) result.push_back(candidate);
    }
    return result;
}

void expectPrefixMetadata(const std::shared_ptr<SysMLv2::Entities::MetadataUsage>& metadata, const std::shared_ptr<KerML::Entities::Element>& owner,
                          const std::string& definitionName) {
    ASSERT_NE(metadata, nullptr);
    ASSERT_NE(metadata->metadataDefinition(), nullptr);
    EXPECT_EQ(metadata->metadataDefinition()->declaredName(), definitionName);
    ASSERT_EQ(metadata->annotatedElements().size(), 1u);
    EXPECT_EQ(metadata->annotatedElements()[0], owner);
    EXPECT_EQ(metadata->owner(), owner);
    EXPECT_FALSE(metadata->owningType().has_value());
    const auto membership = metadata->owningMembership();
    ASSERT_NE(membership, nullptr);
    EXPECT_NE(std::dynamic_pointer_cast<KerML::Entities::OwningMembership>(membership), nullptr);
    EXPECT_EQ(std::dynamic_pointer_cast<KerML::Entities::FeatureMembership>(membership), nullptr);
}
}

TEST(TestSysMLParser, PrefixMetadataOnUsage) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { metadata def measurable; part def A { #measurable attribute x1 : Real := 0.0; } }");
    ASSERT_TRUE(errors.empty());
    const auto x1 = named<SysMLv2::Entities::AttributeUsage>(elements, "x1");
    ASSERT_NE(x1, nullptr);
    const auto found = metadataUsagesOf(x1);
    ASSERT_EQ(found.size(), 1u);
    const auto measurable = std::dynamic_pointer_cast<KerML::Entities::Metaclass>(named<SysMLv2::Entities::MetadataDefinition>(elements, "measurable"));
    ASSERT_NE(measurable, nullptr);
    EXPECT_EQ(found[0]->metadataDefinition(), measurable);
    expectPrefixMetadata(found[0], x1, "measurable");
    EXPECT_TRUE(x1->nestedUsage().empty());
    for (const auto& type : x1->type()) EXPECT_NE(type, measurable);
    EXPECT_EQ(x1->type().size(), 1u);
}

TEST(TestSysMLParser, PrefixMetadataOnDefinition) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { metadata def measurable; #measurable part def B; }");
    ASSERT_TRUE(errors.empty());
    const auto b = named<SysMLv2::Entities::PartDefinition>(elements, "B");
    ASSERT_NE(b, nullptr);
    const auto found = metadataUsagesOf(b);
    ASSERT_EQ(found.size(), 1u);
    expectPrefixMetadata(found[0], b, "measurable");
    EXPECT_TRUE(b->ownedUsage().empty());
}

TEST(TestSysMLParser, PrefixMetadataForwardReference) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { #measurable part def B; metadata def measurable; }");
    ASSERT_TRUE(errors.empty());
    const auto b = named<SysMLv2::Entities::PartDefinition>(elements, "B");
    ASSERT_NE(b, nullptr);
    const auto found = metadataUsagesOf(b);
    ASSERT_EQ(found.size(), 1u);
    expectPrefixMetadata(found[0], b, "measurable");
    EXPECT_TRUE(b->ownedUsage().empty());
}

TEST(TestSysMLParser, PrefixMetadataImportedAndQualified) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package Q { metadata def measurable; } package P { import Q::*; #Q::measurable part def B; #measurable part def C; }");
    ASSERT_TRUE(errors.empty());
    for (const char* name : {"B", "C"}) {
        const auto def = named<SysMLv2::Entities::PartDefinition>(elements, name);
        ASSERT_NE(def, nullptr);
        const auto found = metadataUsagesOf(def);
        ASSERT_EQ(found.size(), 1u) << name;
        expectPrefixMetadata(found[0], def, "measurable");
    }
}

TEST(TestSysMLParser, PrefixMetadataMultiple) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { metadata def a; metadata def b; part def D { #a #b part p; } }");
    ASSERT_TRUE(errors.empty());
    const auto p = named<SysMLv2::Entities::PartUsage>(elements, "p");
    ASSERT_NE(p, nullptr);
    const auto found = metadataUsagesOf(p);
    ASSERT_EQ(found.size(), 2u);
    expectPrefixMetadata(found[0], p, "a");
    expectPrefixMetadata(found[1], p, "b");
    EXPECT_TRUE(p->nestedUsage().empty());
}

TEST(TestSysMLParser, PrefixMetadataOnControlNodeDoesNotAnnotateAction) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { metadata def m; action def Act { #m merge mm; #m terminate; } }");
    ASSERT_TRUE(errors.empty());
    const auto act = named<SysMLv2::Entities::ActionDefinition>(elements, "Act");
    ASSERT_NE(act, nullptr);
    EXPECT_TRUE(metadataUsagesOf(act).empty());
    for (const auto& element : elements) {
        if (auto metadata = std::dynamic_pointer_cast<SysMLv2::Entities::MetadataUsage>(element)) {
            for (const auto& annotated : metadata->annotatedElements()) EXPECT_NE(annotated, act);
        }
    }
    // The control node is an element of its own, so the prefix metadata annotates it (the `terminate` node still creates no element).
    const auto mm = named<SysMLv2::Entities::MergeNode>(elements, "mm");
    ASSERT_NE(mm, nullptr);
    EXPECT_EQ(metadataUsagesOf(mm).size(), 1u);
}

TEST(TestSysMLParser, ControlNodesCreateElements) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("action def A { merge m; decide d; join j; fork f; }");
    ASSERT_TRUE(errors.empty());
    const auto act = named<SysMLv2::Entities::ActionDefinition>(elements, "A");
    ASSERT_NE(act, nullptr);
    const auto m = named<SysMLv2::Entities::MergeNode>(elements, "m");
    const auto d = named<SysMLv2::Entities::DecisionNode>(elements, "d");
    const auto j = named<SysMLv2::Entities::JoinNode>(elements, "j");
    const auto f = named<SysMLv2::Entities::ForkNode>(elements, "f");
    ASSERT_NE(m, nullptr);
    ASSERT_NE(d, nullptr);
    ASSERT_NE(j, nullptr);
    ASSERT_NE(f, nullptr);
    EXPECT_EQ(m->owner(), act);
    EXPECT_EQ(d->owner(), act);
    EXPECT_EQ(j->owner(), act);
    EXPECT_EQ(f->owner(), act);
    EXPECT_TRUE(m->isComposite());
    EXPECT_TRUE(d->isComposite());
    EXPECT_TRUE(j->isComposite());
    EXPECT_TRUE(f->isComposite());
    EXPECT_EQ(act->declaredName().value_or(""), "A");
}

TEST(TestSysMLParser, ControlNodePrefixConstant) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("action def A { constant merge m1; merge m2; }");
    ASSERT_TRUE(errors.empty());
    const auto m1 = named<SysMLv2::Entities::MergeNode>(elements, "m1");
    const auto m2 = named<SysMLv2::Entities::MergeNode>(elements, "m2");
    ASSERT_NE(m1, nullptr);
    ASSERT_NE(m2, nullptr);
    EXPECT_TRUE(m1->isConstant());
    EXPECT_FALSE(m2->isConstant());
}

TEST(TestSysMLParser, ControlNodeRequiresKeyword) {
    // Without the keyword `x;` is a default reference usage (and no longer a control node), a bare `merge m` lacks the body.
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("action def A { x; }");
    ASSERT_TRUE(errors.empty());
    EXPECT_EQ(named<SysMLv2::Entities::MergeNode>(elements, "x"), nullptr);
    EXPECT_EQ(named<SysMLv2::Entities::DecisionNode>(elements, "x"), nullptr);
    EXPECT_EQ(named<SysMLv2::Entities::JoinNode>(elements, "x"), nullptr);
    EXPECT_EQ(named<SysMLv2::Entities::ForkNode>(elements, "x"), nullptr);
    EXPECT_NE(named<SysMLv2::Entities::ReferenceUsage>(elements, "x"), nullptr);
    const auto [elements2, errors2] = SysMLv2::Files::Parser::parseSysMLv2("action def A { merge m }");
    EXPECT_FALSE(errors2.empty());
}

TEST(TestSysMLParser, AnonymousControlNodes) {
    // UsageDeclaration may be empty, so the control nodes need no name.
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("action def A { merge; decide; join; fork; merge named; decide { } }");
    ASSERT_TRUE(errors.empty());
    const auto act = named<SysMLv2::Entities::ActionDefinition>(elements, "A");
    ASSERT_NE(act, nullptr);
    size_t merges = 0, decisions = 0, joins = 0, forks = 0, anonymousMerges = 0, anonymousDecisions = 0;
    for (const auto& element : elements) {
        if (element->owner() != act) continue;
        if (std::dynamic_pointer_cast<SysMLv2::Entities::MergeNode>(element)) {
            ++merges;
            if (!element->declaredName().has_value()) ++anonymousMerges;
        } else if (std::dynamic_pointer_cast<SysMLv2::Entities::DecisionNode>(element)) {
            ++decisions;
            if (!element->declaredName().has_value()) ++anonymousDecisions;
        } else if (std::dynamic_pointer_cast<SysMLv2::Entities::JoinNode>(element)) {
            ++joins;
            EXPECT_FALSE(element->declaredName().has_value());
        } else if (std::dynamic_pointer_cast<SysMLv2::Entities::ForkNode>(element)) {
            ++forks;
            EXPECT_FALSE(element->declaredName().has_value());
        } else {
            continue;
        }
        const auto usage = std::dynamic_pointer_cast<SysMLv2::Entities::Usage>(element);
        ASSERT_NE(usage, nullptr);
        EXPECT_TRUE(usage->isComposite());
    }
    EXPECT_EQ(merges, 2u);
    EXPECT_EQ(anonymousMerges, 1u);
    EXPECT_EQ(decisions, 2u);
    EXPECT_EQ(anonymousDecisions, 2u);
    EXPECT_EQ(joins, 1u);
    EXPECT_EQ(forks, 1u);
    EXPECT_NE(named<SysMLv2::Entities::MergeNode>(elements, "named"), nullptr);
}

TEST(TestSysMLParser, AnonymousControlNodeSpecializationBelongsToNode) {
    // `fork :> x;` and `merge : T;` have an empty UsageDeclaration identification; the specialization / typing belongs to the node.
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "action def T; action def A { action x; fork :> x; merge : T; }");
    ASSERT_TRUE(errors.empty());
    const auto act = named<SysMLv2::Entities::ActionDefinition>(elements, "A");
    const auto x = named<SysMLv2::Entities::ActionUsage>(elements, "x");
    const auto t = named<SysMLv2::Entities::ActionDefinition>(elements, "T");
    ASSERT_NE(act, nullptr);
    ASSERT_NE(x, nullptr);
    ASSERT_NE(t, nullptr);
    std::shared_ptr<SysMLv2::Entities::ForkNode> fork;
    std::shared_ptr<SysMLv2::Entities::MergeNode> merge;
    size_t forks = 0, merges = 0;
    for (const auto& element : elements) {
        if (element->owner() != act) continue;
        if (auto f = std::dynamic_pointer_cast<SysMLv2::Entities::ForkNode>(element)) { fork = f; ++forks; }
        if (auto m = std::dynamic_pointer_cast<SysMLv2::Entities::MergeNode>(element)) { merge = m; ++merges; }
    }
    ASSERT_EQ(forks, 1u);
    ASSERT_EQ(merges, 1u);
    EXPECT_FALSE(fork->declaredName().has_value());
    EXPECT_FALSE(merge->declaredName().has_value());
    ASSERT_EQ(fork->ownedSubsetting().size(), 1u);
    EXPECT_EQ(fork->ownedSubsetting()[0]->subsettedFeature(), x);
    EXPECT_TRUE(merge->ownedSubsetting().empty());
    ASSERT_EQ(merge->ownedTyping().size(), 1u);
    EXPECT_EQ(merge->ownedTyping()[0]->type(), t);
    EXPECT_TRUE(fork->ownedTyping().empty());
    // The enclosing definition keeps its name and receives neither the specialization nor the typing.
    EXPECT_EQ(act->declaredName().value_or(""), "A");
    EXPECT_TRUE(act->ownedSpecialization().empty());
    EXPECT_TRUE(act->ownedSubclassification().empty());
    EXPECT_TRUE(x->ownedSubsetting().empty());
    EXPECT_TRUE(x->ownedTyping().empty());
}

TEST(TestSysMLParser, ThenMergeAfterSourceSuccession) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "action def A { action a; action b; first a; then merge; then b; }");
    ASSERT_TRUE(errors.empty());
    const auto act = named<SysMLv2::Entities::ActionDefinition>(elements, "A");
    ASSERT_NE(act, nullptr);
    size_t merges = 0;
    for (const auto& element : elements) {
        if (element->owner() != act) continue;
        if (std::dynamic_pointer_cast<SysMLv2::Entities::MergeNode>(element)) {
            ++merges;
            EXPECT_FALSE(element->declaredName().has_value());
        }
    }
    EXPECT_EQ(merges, 1u);
    EXPECT_EQ(act->declaredName().value_or(""), "A");
}

TEST(TestSysMLParser, AttributeInitialValueFlags) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "part def P { attribute a = 1; attribute b := 1; attribute c default = 1; attribute d default := 1; }");
    ASSERT_TRUE(errors.empty());
    const auto check = [&](const std::string& name, bool initial, bool isDefault) {
        const auto attribute = named<SysMLv2::Entities::AttributeUsage>(elements, name);
        ASSERT_NE(attribute, nullptr) << name;
        std::shared_ptr<KerML::Entities::FeatureValue> value;
        for (const auto& child : attribute->ownedElements()) {
            if (auto candidate = std::dynamic_pointer_cast<KerML::Entities::FeatureValue>(child)) value = candidate;
        }
        ASSERT_NE(value, nullptr) << name;
        EXPECT_EQ(value->isInitial(), initial) << name;
        EXPECT_EQ(value->isDefault(), isDefault) << name;
    };
    check("a", false, false);
    check("b", true, false);
    check("c", false, true);
    check("d", true, true);
}

TEST(TestSysMLParser, ConstantUsagePrefix) {
    // RefPrefix = direction? derived? ( abstract | variation )? ( isConstant ?= 'constant' )?
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "part def P { constant attribute a = 1; attribute b = 2; }");
    ASSERT_TRUE(errors.empty());
    const auto a = named<SysMLv2::Entities::AttributeUsage>(elements, "a");
    const auto b = named<SysMLv2::Entities::AttributeUsage>(elements, "b");
    ASSERT_NE(a, nullptr);
    ASSERT_NE(b, nullptr);
    EXPECT_TRUE(a->isConstant());
    EXPECT_FALSE(b->isConstant());
    // 'const' is a KerML keyword only; it stays usable as a name in SysML.
    EXPECT_TRUE(SysMLv2::Files::Parser::parseSysMLv2("part def Q { attribute const; }").second.empty());
}

TEST(TestSysMLParser, ConstantOccurrenceAndReferenceUsagePrefix) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "part def P { constant part p1; part p2; } part def R { constant ref r1 : P; ref r2 : P; }");
    ASSERT_TRUE(errors.empty());
    const auto p1 = named<SysMLv2::Entities::PartUsage>(elements, "p1");
    const auto p2 = named<SysMLv2::Entities::PartUsage>(elements, "p2");
    const auto r1 = named<SysMLv2::Entities::ReferenceUsage>(elements, "r1");
    const auto r2 = named<SysMLv2::Entities::ReferenceUsage>(elements, "r2");
    ASSERT_NE(p1, nullptr);
    ASSERT_NE(p2, nullptr);
    ASSERT_NE(r1, nullptr);
    ASSERT_NE(r2, nullptr);
    EXPECT_TRUE(p1->isConstant());
    EXPECT_FALSE(p2->isConstant());
    EXPECT_TRUE(r1->isConstant());
    EXPECT_FALSE(r2->isConstant());
}

TEST(TestSysMLParser, ConstantOnCrossFeature) {
    // OwnedCrossFeature = BasicUsagePrefix UsageDeclaration: the 'constant' belongs to the cross feature, not to the end feature.
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "part def Hub; connection def C { end constant connectingHub [1..*] part hub : Hub; end otherCross [1] part other : Hub; }");
    ASSERT_TRUE(errors.empty());
    const auto hub = named<SysMLv2::Entities::PartUsage>(elements, "hub");
    const auto cross = named<SysMLv2::Entities::ReferenceUsage>(elements, "connectingHub");
    const auto other = named<SysMLv2::Entities::ReferenceUsage>(elements, "otherCross");
    ASSERT_NE(hub, nullptr);
    ASSERT_NE(cross, nullptr);
    ASSERT_NE(other, nullptr);
    EXPECT_TRUE(cross->isConstant());
    EXPECT_FALSE(hub->isConstant());
    EXPECT_FALSE(other->isConstant());
}

namespace {
/// The errors of the given type among the errors of a parse.
std::vector<std::shared_ptr<SysMLv2::Files::ParserError>> errorsOfType(const std::vector<std::shared_ptr<SysMLv2::Files::ParserError>>& errors,
                                                                      SysMLv2::Files::ErrorType type) {
    std::vector<std::shared_ptr<SysMLv2::Files::ParserError>> result;
    for (const auto& error : errors) {
        if (error->errorType() == type) result.push_back(error);
    }
    return result;
}
}

TEST(TestSysMLParser, KeywordMisuseReservedWordAsName) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("action def T {\n  then action send { in cs : Integer; }\n}");
    const auto misuse = errorsOfType(errors, SysMLv2::Files::ErrorType::KEYWORD_MISUSE);
    ASSERT_EQ(misuse.size(), 1u);
    EXPECT_NE(misuse[0]->description().find("'send' is a reserved keyword"), std::string::npos) << misuse[0]->description();
    EXPECT_EQ(misuse[0]->getLine(), 2);
    EXPECT_EQ(misuse[0]->getColumn(), 14);
    // the follow-up errors of the statement are suppressed
    EXPECT_TRUE(errorsOfType(errors, SysMLv2::Files::ErrorType::SYNTAX_ERROR).empty());
}

TEST(TestSysMLParser, KeywordMisuseReservedWordInFeatureChain) {
    const auto errors = SysMLv2::Files::Parser::parseSysMLv2("part def P { part a { port b; } flow a.b to send.cs; }").second;
    const auto misuse = errorsOfType(errors, SysMLv2::Files::ErrorType::KEYWORD_MISUSE);
    ASSERT_EQ(misuse.size(), 1u);
    EXPECT_NE(misuse[0]->description().find("'send'"), std::string::npos) << misuse[0]->description();
}

TEST(TestSysMLParser, KeywordMisusePerformAfterStateAction) {
    for (const char* keyword : {"entry", "do", "exit"}) {
        const std::string text = std::string("state def R { ") + keyword + " perform action init : Init; }";
        const auto errors = SysMLv2::Files::Parser::parseSysMLv2(text).second;
        const auto misuse = errorsOfType(errors, SysMLv2::Files::ErrorType::KEYWORD_MISUSE);
        ASSERT_EQ(misuse.size(), 1u) << text;
        EXPECT_NE(misuse[0]->description().find(std::string("'perform' is not written after '") + keyword + "'; write e.g."), std::string::npos)
            << misuse[0]->description();
    }
}

TEST(TestSysMLParser, KeywordMisuseInvocationInTyping) {
    const auto errors = SysMLv2::Files::Parser::parseSysMLv2("action def T { action c : C(payload); }").second;
    const auto misuse = errorsOfType(errors, SysMLv2::Files::ErrorType::KEYWORD_MISUSE);
    ASSERT_EQ(misuse.size(), 1u);
    EXPECT_NE(misuse[0]->description().find("invocation is not allowed in a typing"), std::string::npos) << misuse[0]->description();
}

TEST(TestSysMLParser, KeywordMisuseIsNotReportedForValidTextOrOtherErrors) {
    // reserved words as unrestricted names, KerML-only keywords as names, the correct state action forms: no error at all
    EXPECT_TRUE(SysMLv2::Files::Parser::parseSysMLv2("action def T { then action 'send' { in cs : Integer; } }").second.empty());
    EXPECT_TRUE(SysMLv2::Files::Parser::parseSysMLv2("part def P { part feature; part step; }").second.empty());
    EXPECT_TRUE(SysMLv2::Files::Parser::parseSysMLv2("state def R { entry action init : Init; entry init2; } action def Init;").second.empty());
    // an ordinary syntax error keeps the message of the parser
    const auto errors = SysMLv2::Files::Parser::parseSysMLv2("part def A { attribute x [0..*] = ; }").second;
    ASSERT_FALSE(errors.empty());
    EXPECT_TRUE(errorsOfType(errors, SysMLv2::Files::ErrorType::KEYWORD_MISUSE).empty());
}

TEST(TestSysMLParser, KeywordMisusePositions) {
    for (const char* keyword : {"entry", "do", "exit"}) {
        const std::string text = std::string("state def R { ") + keyword + " perform action init : Init; }";
        const auto misuse = errorsOfType(SysMLv2::Files::Parser::parseSysMLv2(text).second, SysMLv2::Files::ErrorType::KEYWORD_MISUSE);
        ASSERT_EQ(misuse.size(), 1u) << text;
        EXPECT_EQ(misuse[0]->getLine(), 1);
        EXPECT_EQ(misuse[0]->getColumn(), static_cast<int>(text.find("perform"))) << text;
    }
    const std::string typing = "action def T { action c : C(payload); }";
    const auto misuse = errorsOfType(SysMLv2::Files::Parser::parseSysMLv2(typing).second, SysMLv2::Files::ErrorType::KEYWORD_MISUSE);
    ASSERT_EQ(misuse.size(), 1u);
    EXPECT_EQ(misuse[0]->getLine(), 1);
    EXPECT_EQ(misuse[0]->getColumn(), static_cast<int>(typing.find('(')));
}

TEST(TestSysMLParser, KeywordMisuseInvocationInTypedBy) {
    for (const char* text : {"action def T { action c typed by C(1); }"}) {   // the grammar has no "defined by"
        const auto misuse = errorsOfType(SysMLv2::Files::Parser::parseSysMLv2(text).second, SysMLv2::Files::ErrorType::KEYWORD_MISUSE);
        ASSERT_EQ(misuse.size(), 1u) << text;
        EXPECT_NE(misuse[0]->description().find("invocation is not allowed in a typing"), std::string::npos) << text;
        EXPECT_EQ(misuse[0]->getColumn(), static_cast<int>(std::string(text).find('(')));
    }
    // an invocation as a value, 'typed by' and 'defined by' are valid
    EXPECT_TRUE(SysMLv2::Files::Parser::parseSysMLv2(
        "attribute def C { attribute v : Integer; } part def P { attribute c : C = C(1); part d typed by P; }").second.empty());
}

TEST(TestSysMLParser, KeywordMisuseInChainsAndQualifiedNamesReplacesThePlainError) {
    for (const char* text : {"part def P { part a; attribute x = a.send; }", "part def P { part x : Q::part; }", "part def P { part b :> P::part; }"}) {
        const auto errors = SysMLv2::Files::Parser::parseSysMLv2(text).second;
        ASSERT_EQ(errors.size(), 1u) << text;   // no plain error of the same statement next to the diagnosis
        EXPECT_EQ(errors[0]->errorType(), SysMLv2::Files::ErrorType::KEYWORD_MISUSE) << text << ": " << errors[0]->description();
    }
}

TEST(TestSysMLParser, KeywordMisuseAtTheEndOfTheText) {
    // the parser stops at the end of the text: the diagnosis is reported there, too
    const auto errors = SysMLv2::Files::Parser::parseSysMLv2("part def P { part loop").second;
    ASSERT_FALSE(errors.empty());
    EXPECT_EQ(errors[0]->errorType(), SysMLv2::Files::ErrorType::KEYWORD_MISUSE);
    EXPECT_NE(errors[0]->description().find("'loop' is a reserved keyword"), std::string::npos);
    // the suppression of the follow-up errors ends with the statement: a later error is reported
    const auto later = SysMLv2::Files::Parser::parseSysMLv2("part def P { part loop; attribute x [0..*] = ; }").second;
    ASSERT_GE(later.size(), 2u);
    EXPECT_EQ(later[0]->errorType(), SysMLv2::Files::ErrorType::KEYWORD_MISUSE);
    EXPECT_EQ(later.back()->errorType(), SysMLv2::Files::ErrorType::SYNTAX_ERROR);
}

TEST(TestSysMLParser, MissingSemicolonOrNameIsNoKeywordMisuse) {
    const std::vector<std::string> texts = {
        "state def S { entry action a do action b; }", "state def S { entry state a; }", "state def S { entry then off; state off; }",
        "action def A { fork then b; }", "action def A { decide then b; action b; }", "package P { alias A for B part def C; }",
        "part def P { attribute def part def X; }", "part def P { part x :> part y; }", "part def P { abstract abstract part b; }",
        // KerML-only keywords are names in SysML v2 and are not flagged, also when the text is broken elsewhere
        "part def P { part feature; attribute x [0..*] = ; }",
        // SysML v2 has no invariants: 'inv' is an ordinary name
        "part def P { attribute inv : Boolean; constraint c { inv not true } }"};
    for (const auto& text : texts) {
        const auto errors = SysMLv2::Files::Parser::parseSysMLv2(text).second;
        EXPECT_FALSE(errors.empty()) << text;
        EXPECT_TRUE(errorsOfType(errors, SysMLv2::Files::ErrorType::KEYWORD_MISUSE).empty()) << text << ": " << (errors.empty() ? "" : errors[0]->description());
    }
}

TEST(TestSysMLParser, KeywordMisuseDiagnoserFindsTheGrammarElementsItDependsOn) {
    antlr4::ANTLRInputStream input("");
    SysMLv2Lexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    SysMLv2Parser parser(&tokens);
    EXPECT_TRUE(SysMLv2::Files::KeywordMisuseDiagnoser::missingGrammarElements(parser).empty());
    EXPECT_TRUE(SysMLv2::Files::KeywordMisuseDiagnoser::isReservedKeyword(parser, "KEYWORD_SEND"));
    EXPECT_TRUE(SysMLv2::Files::KeywordMisuseDiagnoser::isReservedKeyword(parser, "KEYWORD_LOOP"));
    EXPECT_FALSE(SysMLv2::Files::KeywordMisuseDiagnoser::isReservedKeyword(parser, "KEYWORD_INV"));      // a name in SysML v2
    EXPECT_FALSE(SysMLv2::Files::KeywordMisuseDiagnoser::isReservedKeyword(parser, "KEYWORD_FEATURE"));  // KerML-only keyword
}

namespace {
std::shared_ptr<KerML::Entities::FeatureValue> featureValueOf(const std::shared_ptr<KerML::Entities::Element>& owner) {
    for (const auto& child : owner->ownedElements()) {
        if (auto candidate = std::dynamic_pointer_cast<KerML::Entities::FeatureValue>(child)) return candidate;
    }
    return nullptr;
}
}

// `metadata M { name = value; ... }` (annotating element, body with several redefining features) used to fail with "expecting 'about'".
TEST(TestSysMLParser, MetadataUsageWithBody) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(R"(
        enum def ObdTrigger { Startup; Cyclic; }
        metadata def ObdSignal {
            attribute serviceId : Natural;
            attribute pid : Natural[0..1];
            attribute trigger : ObdTrigger[0..1];
            attribute startOrder : Natural[0..1];
        }
        part def SUPPORTED_PIDS_01_20 {
            metadata ObdSignal {
                serviceId = 1;
                pid = 0;
                trigger = ObdTrigger::Startup;
                startOrder = 1;
            }
        }
    )");
    EXPECT_TRUE(errors.empty());
    const auto pids = named<SysMLv2::Entities::PartDefinition>(elements, "SUPPORTED_PIDS_01_20");
    const auto signal = named<SysMLv2::Entities::MetadataDefinition>(elements, "ObdSignal");
    ASSERT_NE(pids, nullptr);
    ASSERT_NE(signal, nullptr);
    const auto found = metadataUsagesOf(pids);
    ASSERT_EQ(found.size(), 1u);
    const auto& metadata = found[0];
    ASSERT_NE(metadata->metadataDefinition(), nullptr);
    EXPECT_EQ(metadata->metadataDefinition(), signal);
    EXPECT_EQ(metadata->metadataDefinition()->declaredName(), "ObdSignal");
    ASSERT_EQ(metadata->annotatedElements().size(), 1u);
    EXPECT_EQ(metadata->annotatedElements()[0], pids);
    EXPECT_FALSE(metadata->owningType().has_value());

    const auto features = metadata->ownedFeature();
    ASSERT_EQ(features.size(), 4u);
    const auto signalFeatures = signal->ownedFeature();
    const std::vector<std::string> redefined = {"serviceId", "pid", "trigger", "startOrder"};
    for (size_t i = 0; i < features.size(); ++i) {
        ASSERT_EQ(features[i]->ownedRedefinition().size(), 1u);
        const auto target = features[i]->ownedRedefinition()[0]->redefinedFeature();
        ASSERT_NE(target, nullptr);
        EXPECT_EQ(target->declaredName(), redefined[i]);
        EXPECT_TRUE(std::find(signalFeatures.begin(), signalFeatures.end(), target) != signalFeatures.end());
        EXPECT_NE(featureValueOf(features[i]), nullptr);
    }
    const auto serviceId = std::dynamic_pointer_cast<KerML::Entities::LiteralInteger>(featureValueOf(features[0])->value());
    ASSERT_NE(serviceId, nullptr);
    EXPECT_EQ(serviceId->value(), 1);
    const auto pid = std::dynamic_pointer_cast<KerML::Entities::LiteralInteger>(featureValueOf(features[1])->value());
    ASSERT_NE(pid, nullptr);
    EXPECT_EQ(pid->value(), 0);
    const auto startOrder = std::dynamic_pointer_cast<KerML::Entities::LiteralInteger>(featureValueOf(features[3])->value());
    ASSERT_NE(startOrder, nullptr);
    EXPECT_EQ(startOrder->value(), 1);
    // `ObdTrigger::Startup` is a reference expression, not a literal.
    EXPECT_EQ(std::dynamic_pointer_cast<KerML::Entities::LiteralInteger>(featureValueOf(features[2])->value()), nullptr);
}

TEST(TestSysMLParser, MetadataUsageForms) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "metadata def M; part def A; part def B; part def P { metadata M; @M; metadata m : M; metadata n typed by M; } "
        "metadata M about A, B;");
    EXPECT_TRUE(errors.empty());
    const auto p = named<SysMLv2::Entities::PartDefinition>(elements, "P");
    ASSERT_NE(p, nullptr);
    const auto found = metadataUsagesOf(p);
    ASSERT_EQ(found.size(), 4u);
    for (const auto& metadata : found) expectPrefixMetadata(metadata, p, "M");
    EXPECT_EQ(found[2]->declaredName(), "m");
    EXPECT_EQ(found[3]->declaredName(), "n");
    const auto a = named<SysMLv2::Entities::PartDefinition>(elements, "A");
    const auto b = named<SysMLv2::Entities::PartDefinition>(elements, "B");
    std::shared_ptr<SysMLv2::Entities::MetadataUsage> trailing;
    for (const auto& element : elements) {
        if (auto candidate = std::dynamic_pointer_cast<SysMLv2::Entities::MetadataUsage>(element)) {
            if (candidate->owner() != p) trailing = candidate;
        }
    }
    ASSERT_NE(trailing, nullptr);
    ASSERT_EQ(trailing->annotatedElements().size(), 2u);
    EXPECT_EQ(trailing->annotatedElements()[0], a);
    EXPECT_EQ(trailing->annotatedElements()[1], b);
}

// KerML-style metadata stays valid in SysML text: `typed by` and `feature x = 1;` body members.
TEST(TestSysMLParser, MetadataUsageKerMLStyle) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "metadata def M { attribute x : Natural; } part def A; "
        "part def P { metadata m typed by M; metadata M about A { feature x = 1; } }");
    EXPECT_TRUE(errors.empty());
    const auto p = named<SysMLv2::Entities::PartDefinition>(elements, "P");
    const auto a = named<SysMLv2::Entities::PartDefinition>(elements, "A");
    const auto definition = named<SysMLv2::Entities::MetadataDefinition>(elements, "M");
    ASSERT_NE(p, nullptr);
    ASSERT_NE(definition, nullptr);
    const auto found = metadataUsagesOf(p);
    ASSERT_EQ(found.size(), 2u);
    EXPECT_EQ(found[0]->declaredName(), "m");
    EXPECT_EQ(found[0]->metadataDefinition(), definition);
    EXPECT_EQ(found[1]->metadataDefinition(), definition);
    ASSERT_EQ(found[1]->annotatedElements().size(), 1u);
    EXPECT_EQ(found[1]->annotatedElements()[0], a);
    const auto features = found[1]->ownedFeature();
    ASSERT_EQ(features.size(), 1u);
    ASSERT_EQ(features[0]->ownedRedefinition().size(), 1u);
    const auto target = features[0]->ownedRedefinition()[0]->redefinedFeature();
    ASSERT_NE(target, nullptr);
    EXPECT_EQ(target->declaredName(), "x");
    const auto value = featureValueOf(features[0]);
    ASSERT_NE(value, nullptr);
    const auto literal = std::dynamic_pointer_cast<KerML::Entities::LiteralInteger>(value->value());
    ASSERT_NE(literal, nullptr);
    EXPECT_EQ(literal->value(), 1);
}

// `b = 1;`, `:>> b = 2;` and `redefines b = 3;` are all metadata body usages (unnamed redefining ReferenceUsages); a body can be nested.
TEST(TestSysMLParser, MetadataBodyUsageForms) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "metadata def M { attribute b : Natural; attribute c : Natural; attribute d : Natural; } "
        "part def P { metadata M { b = 1; :>> b = 2; redefines b = 3; c { d = 3; } } }");
    EXPECT_TRUE(errors.empty());
    const auto p = named<SysMLv2::Entities::PartDefinition>(elements, "P");
    ASSERT_NE(p, nullptr);
    const auto found = metadataUsagesOf(p);
    ASSERT_EQ(found.size(), 1u);
    const auto features = found[0]->ownedFeature();
    ASSERT_EQ(features.size(), 4u);
    const std::vector<std::string> redefined = {"b", "b", "b", "c"};
    for (size_t i = 0; i < features.size(); ++i) {
        EXPECT_NE(std::dynamic_pointer_cast<SysMLv2::Entities::ReferenceUsage>(features[i]), nullptr);
        EXPECT_TRUE(features[i]->declaredName().value_or("").empty());
        ASSERT_EQ(features[i]->ownedRedefinition().size(), 1u);
        const auto target = features[i]->ownedRedefinition()[0]->redefinedFeature();
        ASSERT_NE(target, nullptr);
        EXPECT_EQ(target->declaredName(), redefined[i]);
    }
    for (size_t i = 0; i < 3; ++i) {
        const auto value = featureValueOf(features[i]);
        ASSERT_NE(value, nullptr);
        const auto literal = std::dynamic_pointer_cast<KerML::Entities::LiteralInteger>(value->value());
        ASSERT_NE(literal, nullptr);
        EXPECT_EQ(literal->value(), static_cast<std::int64_t>(i + 1));
    }
    const auto nested = features[3]->ownedFeature();
    ASSERT_EQ(nested.size(), 1u);
    ASSERT_EQ(nested[0]->ownedRedefinition().size(), 1u);
    ASSERT_NE(nested[0]->ownedRedefinition()[0]->redefinedFeature(), nullptr);
    EXPECT_EQ(nested[0]->ownedRedefinition()[0]->redefinedFeature()->declaredName(), "d");
}

// `#X metadata Y;`: the prefix metadata annotates the metadata usage `Y`, which annotates the namespace.
TEST(TestSysMLParser, PrefixMetadataOnMetadataUsage) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("metadata def X; metadata def Y; part def P { #X metadata Y; }");
    EXPECT_TRUE(errors.empty());
    const auto p = named<SysMLv2::Entities::PartDefinition>(elements, "P");
    const auto x = named<SysMLv2::Entities::MetadataDefinition>(elements, "X");
    const auto y = named<SysMLv2::Entities::MetadataDefinition>(elements, "Y");
    ASSERT_NE(p, nullptr);
    const auto outer = metadataUsagesOf(p);
    ASSERT_EQ(outer.size(), 1u);
    expectPrefixMetadata(outer[0], p, "Y");
    EXPECT_EQ(outer[0]->metadataDefinition(), y);
    const auto inner = metadataUsagesOf(outer[0]);
    ASSERT_EQ(inner.size(), 1u);
    expectPrefixMetadata(inner[0], outer[0], "X");
    EXPECT_EQ(inner[0]->metadataDefinition(), x);
}

TEST(TestSysMLParser, MetadataUsageAboutAnnotatesTheTargets) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("metadata def M; part def A; part def B; metadata M about A, B;");
    EXPECT_TRUE(errors.empty());
    const auto a = named<SysMLv2::Entities::PartDefinition>(elements, "A");
    const auto b = named<SysMLv2::Entities::PartDefinition>(elements, "B");
    ASSERT_NE(a, nullptr);
    ASSERT_NE(b, nullptr);
    std::shared_ptr<SysMLv2::Entities::MetadataUsage> metadata;
    for (const auto& element : elements) {
        if (auto candidate = std::dynamic_pointer_cast<SysMLv2::Entities::MetadataUsage>(element)) metadata = candidate;
    }
    ASSERT_NE(metadata, nullptr);
    ASSERT_EQ(metadata->annotatedElements().size(), 2u);
    EXPECT_EQ(metadata->annotatedElements()[0], a);
    EXPECT_EQ(metadata->annotatedElements()[1], b);
}

TEST(TestSysMLParser, MetadataUsageWithoutTypeIsAnError) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("part def P { metadata ; }");
    EXPECT_FALSE(errors.empty());
}

// `metadata n defined by M;` is not SysML (only `:` or `typed by`).
TEST(TestSysMLParser, MetadataUsageDefinedByIsAnError) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("metadata def M; part def P { metadata n defined by M; }");
    EXPECT_FALSE(errors.empty());
}

// `#N dependency d from A to B;`: the prefix metadata annotates and belongs to the dependency.
TEST(TestSysMLParser, PrefixMetadataAnnotationOnDependency) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "metadata def N; part def A; part def B; #N dependency d from A to B;");
    EXPECT_TRUE(errors.empty());
    const auto n = named<SysMLv2::Entities::MetadataDefinition>(elements, "N");
    const auto dependency = named<KerML::Entities::Dependency>(elements, "d");
    ASSERT_NE(n, nullptr);
    ASSERT_NE(dependency, nullptr);
    const auto found = metadataUsagesOf(dependency);
    ASSERT_EQ(found.size(), 1u);
    // A dependency is a relationship, not a namespace: the metadata belongs to it without a membership.
    ASSERT_NE(found[0]->metadataDefinition(), nullptr);
    EXPECT_EQ(found[0]->metadataDefinition()->declaredName(), "N");
    ASSERT_EQ(found[0]->annotatedElements().size(), 1u);
    EXPECT_EQ(found[0]->annotatedElements()[0], dependency);
    EXPECT_EQ(found[0]->owner(), dependency);
    EXPECT_EQ(found[0]->metadataDefinition(), n);
}

// The targets of `about` are resolved after parsing; they must not replace the owner of the annotating element.
TEST(TestSysMLParser, MetadataUsageAboutKeepsOwner) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "metadata def M { attribute b : Natural; } part def A; part def B; "
        "part def P { metadata m : M about A, B { b = 1; } comment c about A /* x */ }");
    EXPECT_TRUE(errors.empty());
    const auto p = named<SysMLv2::Entities::PartDefinition>(elements, "P");
    const auto a = named<SysMLv2::Entities::PartDefinition>(elements, "A");
    const auto b = named<SysMLv2::Entities::PartDefinition>(elements, "B");
    ASSERT_NE(p, nullptr);
    const auto found = metadataUsagesOf(p);
    ASSERT_EQ(found.size(), 1u);
    EXPECT_EQ(found[0]->owner(), p);
    ASSERT_EQ(found[0]->annotatedElements().size(), 2u);
    EXPECT_EQ(found[0]->annotatedElements()[0], a);
    EXPECT_EQ(found[0]->annotatedElements()[1], b);
    const auto comment = named<KerML::Entities::Comment>(elements, "c");
    ASSERT_NE(comment, nullptr);
    EXPECT_EQ(comment->owner(), p);
    ASSERT_EQ(comment->annotatedElements().size(), 1u);
    EXPECT_EQ(comment->annotatedElements()[0], a);
}

// Without `about`, a top level annotating element annotates its owning namespace, i.e. the root namespace.
TEST(TestSysMLParser, TopLevelMetadataAnnotatesRoot) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "metadata def M { attribute b : Natural; } @M { b = 1; } comment c /* x */");
    EXPECT_TRUE(errors.empty());
    std::shared_ptr<SysMLv2::Entities::MetadataUsage> metadata;
    for (const auto& element : elements) {
        if (auto candidate = std::dynamic_pointer_cast<SysMLv2::Entities::MetadataUsage>(element)) metadata = candidate;
    }
    ASSERT_NE(metadata, nullptr);
    ASSERT_NE(metadata->owner(), nullptr);
    ASSERT_EQ(metadata->annotatedElements().size(), 1u);
    EXPECT_EQ(metadata->annotatedElements()[0], metadata->owner());
    const auto comment = named<KerML::Entities::Comment>(elements, "c");
    ASSERT_NE(comment, nullptr);
    ASSERT_NE(comment->owner(), nullptr);
    ASSERT_EQ(comment->annotatedElements().size(), 1u);
    EXPECT_EQ(comment->annotatedElements()[0], comment->owner());
}

// KerML features (`feature`) in the bodies of SysML definitions and usages.
namespace {
std::vector<std::shared_ptr<KerML::Entities::Feature>> featuresNamed(const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements, const std::string& name) {
    std::vector<std::shared_ptr<KerML::Entities::Feature>> result;
    for (const auto& element : elements) {
        if (element->declaredName() != name) continue;
        if (auto feature = std::dynamic_pointer_cast<KerML::Entities::Feature>(element)) result.push_back(feature);
    }
    return result;
}

bool isKerMLFeature(const std::shared_ptr<KerML::Entities::Feature>& feature) {
    return typeid(*feature) == typeid(KerML::Entities::Feature);
}
}

TEST(TestSysMLParser, KerMLFeatureInDefinitionBody) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("attribute def Integer; part def P { in feature x : Integer; }");
    EXPECT_TRUE(errors.empty());
    const auto p = named<SysMLv2::Entities::PartDefinition>(elements, "P");
    const auto integer = named<SysMLv2::Entities::AttributeDefinition>(elements, "Integer");
    const auto candidates = featuresNamed(elements, "x");
    ASSERT_NE(p, nullptr);
    ASSERT_EQ(candidates.size(), 1u);
    const auto x = candidates[0];
    EXPECT_TRUE(isKerMLFeature(x));
    ASSERT_TRUE(x->direction().has_value());
    EXPECT_EQ(*x->direction(), KerML::Entities::IN);
    ASSERT_EQ(x->ownedTyping().size(), 1u);
    EXPECT_EQ(x->ownedTyping()[0]->type(), integer);
    ASSERT_TRUE(x->owningType().has_value());
    EXPECT_EQ(*x->owningType(), p);
    EXPECT_EQ(x->owner(), p);
    ASSERT_TRUE(x->owningFeatureMembership().has_value());
    EXPECT_NE(*x->owningFeatureMembership(), nullptr);
}

TEST(TestSysMLParser, KerMLFeatureModifiersInBodies) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "part def P { out feature a : Real[0..1]; derived feature b; abstract feature c; inout feature d; }");
    EXPECT_TRUE(errors.empty());
    const auto a = featuresNamed(elements, "a");
    const auto b = featuresNamed(elements, "b");
    const auto c = featuresNamed(elements, "c");
    const auto d = featuresNamed(elements, "d");
    ASSERT_EQ(a.size(), 1u);
    ASSERT_EQ(b.size(), 1u);
    ASSERT_EQ(c.size(), 1u);
    ASSERT_EQ(d.size(), 1u);
    EXPECT_EQ(*a[0]->direction(), KerML::Entities::OUT);
    EXPECT_EQ(*d[0]->direction(), KerML::Entities::IN_OUT);
    EXPECT_TRUE(b[0]->isDerived());
    EXPECT_FALSE(a[0]->isDerived());
    EXPECT_TRUE(c[0]->isAbstract());
    EXPECT_FALSE(a[0]->isAbstract());
    bool hasMultiplicity = false;
    for (const auto& child : a[0]->ownedElements()) {
        if (std::dynamic_pointer_cast<KerML::Entities::Multiplicity>(child)) hasMultiplicity = true;
    }
    EXPECT_TRUE(hasMultiplicity);
}

TEST(TestSysMLParser, KerMLFeatureInUsageAndBehaviorBodies) {
    for (const char* text : {"part p { in feature x : Integer; }", "interface def I { in feature x : Integer; }", "action def A { in feature x : Integer; }",
                             "state def S { in feature x : Integer; }", "case def K { in feature x : Integer; }", "requirement def R { in feature x : Integer; }",
                             "calc c { in feature x : Integer; }"}) {
        const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(text);
        EXPECT_TRUE(errors.empty()) << text;
        const auto x = featuresNamed(elements, "x");
        ASSERT_EQ(x.size(), 1u) << text;
        EXPECT_TRUE(isKerMLFeature(x[0])) << text;
        ASSERT_TRUE(x[0]->owningType().has_value()) << text;
        EXPECT_EQ(x[0]->owner(), *x[0]->owningType()) << text;
    }
}

// Where an input reads both ways, SysML wins: `feature` stays the name of a usage.
TEST(TestSysMLParser, FeatureAsNameInBodyStaysAUsage) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("part def P { in feature : Integer; feature; ref feature :>> function::expr; }");
    EXPECT_TRUE(errors.empty());
    const auto features = featuresNamed(elements, "feature");
    ASSERT_EQ(features.size(), 3u);
    for (const auto& feature : features) EXPECT_FALSE(isKerMLFeature(feature));
    EXPECT_NE(std::dynamic_pointer_cast<SysMLv2::Entities::ReferenceUsage>(features[0]), nullptr);
    EXPECT_EQ(*features[0]->direction(), KerML::Entities::IN);
}

// A directed KerML feature in a calculation gets the same direction, owner and membership as the SysML `in y : T;`.
TEST(TestSysMLParser, KerMLFeatureInCalculationIsTreatedLikeASysMLDirectedUsage) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("calc def C { in feature x : Integer; in y : Integer; }");
    EXPECT_TRUE(errors.empty());
    const auto c = named<SysMLv2::Entities::CalculationDefinition>(elements, "C");
    const auto x = featuresNamed(elements, "x");
    const auto y = featuresNamed(elements, "y");
    ASSERT_NE(c, nullptr);
    ASSERT_EQ(x.size(), 1u);
    ASSERT_EQ(y.size(), 1u);
    EXPECT_EQ(x[0]->direction(), y[0]->direction());
    EXPECT_EQ(x[0]->owner(), y[0]->owner());
    EXPECT_EQ(typeid(*x[0]->owningFeatureMembership().value()), typeid(*y[0]->owningFeatureMembership().value()));
}

TEST(TestSysMLParser, KerMLFeatureWithMissingTypeOrSemicolonIsAnError) {
    EXPECT_FALSE(SysMLv2::Files::Parser::parseSysMLv2("part def P { in feature x : ; }").second.empty());
    EXPECT_FALSE(SysMLv2::Files::Parser::parseSysMLv2("part def P { feature x : Integer }").second.empty());
}

TEST(TestSysMLParser, KerMLFeaturePrefixFlagsAtPackageLevel) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("package Q { abstract feature a; var feature b; const feature c; }");
    EXPECT_TRUE(errors.empty());
    const auto a = featuresNamed(elements, "a");
    const auto b = featuresNamed(elements, "b");
    const auto c = featuresNamed(elements, "c");
    ASSERT_EQ(a.size(), 1u);
    ASSERT_EQ(b.size(), 1u);
    ASSERT_EQ(c.size(), 1u);
    EXPECT_TRUE(a[0]->isAbstract());
    EXPECT_FALSE(a[0]->isVariable());
    EXPECT_TRUE(b[0]->isVariable());
    EXPECT_FALSE(b[0]->isConstant());
    EXPECT_TRUE(c[0]->isConstant());
    EXPECT_TRUE(c[0]->isVariable());
}

TEST(TestSysMLParser, ConstEndKerMLFeatureInInterfaceAndConnectionDefinitions) {
    for (const char* text : {"interface def I { const end feature x; }", "connection def C { const end feature x; }"}) {
        const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(text);
        EXPECT_TRUE(errors.empty()) << text;
        const auto x = featuresNamed(elements, "x");
        ASSERT_EQ(x.size(), 1u) << text;
        EXPECT_TRUE(x[0]->isEnd()) << text;
        EXPECT_TRUE(x[0]->isConstant()) << text;
        EXPECT_TRUE(x[0]->isVariable()) << text;
    }
}

TEST(TestSysMLParser, KerMLFeatureValueBelongsToTheFeature) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("part def P { feature x : Integer = 1; }");
    EXPECT_TRUE(errors.empty());
    const auto x = featuresNamed(elements, "x");
    ASSERT_EQ(x.size(), 1u);
    std::shared_ptr<KerML::Entities::FeatureValue> value;
    for (const auto& element : elements) {
        if (auto candidate = std::dynamic_pointer_cast<KerML::Entities::FeatureValue>(element)) value = candidate;
    }
    ASSERT_NE(value, nullptr);
    ASSERT_NE(value->featureWithValue(), nullptr);
    EXPECT_EQ(value->featureWithValue(), x[0]);
}

// A misspelled `feature` is still reported as before (no accidental recovery into a KerML feature).
TEST(TestSysMLParser, MisspelledFeatureKeywordInBodyIsStillAnError) {
    const auto errors = SysMLv2::Files::Parser::parseSysMLv2("part def P { featur x : Integer; }").second;
    ASSERT_FALSE(errors.empty());
    EXPECT_EQ(errors[0]->errorType(), SysMLv2::Files::ErrorType::SYNTAX_ERROR);
}

TEST(TestSysMLParser, LexerErrorHintsToQuoteANameWithSpecialCharacters) {
    // "°" cannot be part of a basic name: the lexer fails there; the message tells how to write the name (KerML 8.2.2.3).
    const std::string degree = "\xC2\xB0";
    const auto errors = SysMLv2::Files::Parser::parseSysMLv2("attribute t = 20 [" + degree + "C];").second;
    ASSERT_FALSE(errors.empty());
    EXPECT_EQ(errors[0]->getLine(), 1);
    EXPECT_EQ(errors[0]->getColumn(), 18);   // (unchanged: the position of the character)
    EXPECT_EQ(errors[0]->description().find("token recognition error at: '" + degree + "'"), 0u);
    EXPECT_NE(errors[0]->description().find("unless they are quoted; write '" + degree + "C'"), std::string::npos);
    // Only the first special character of a word has the hint; the word is read up to the next delimiter.
    const auto several = SysMLv2::Files::Parser::parseSysMLv2("attribute t = 1 [" + degree + degree + "C^-1];").second;
    size_t hints = 0;
    for (const auto& error : several) hints += error->description().find("write '" + degree + degree + "C'") != std::string::npos ? 1 : 0;
    EXPECT_EQ(hints, 1u);
    // A number in front of the character is not part of the name; the quoted name is no error.
    const auto number = SysMLv2::Files::Parser::parseSysMLv2("attribute t = 20" + degree + "C;").second;
    ASSERT_FALSE(number.empty());
    EXPECT_NE(number[0]->description().find("write '" + degree + "C'"), std::string::npos);
    EXPECT_TRUE(SysMLv2::Files::Parser::parseSysMLv2("attribute t = 20 ['" + degree + "C'];").second.empty());
    // One hint per word, whatever the number of special characters in it; the suggestion is the escaped name of the whole word.
    const std::string dot = "\xC2\xB7";
    const std::string squared = "\xC2\xB2";
    const auto units = SysMLv2::Files::Parser::parseSysMLv2("attribute t = 1 [kg" + dot + "m" + squared + "];").second;
    size_t kgHints = 0;
    size_t otherHints = 0;
    for (const auto& error : units) {
        const auto& text = error->description();
        if (text.find("write '") == std::string::npos) continue;
        (text.find("write 'kg" + dot + "m" + squared + "'") != std::string::npos ? kgHints : otherHints)++;
    }
    EXPECT_EQ(kgHints, 1u);
    EXPECT_EQ(otherHints, 0u);
    // A backslash is escaped in the suggested name.
    const auto backslash = SysMLv2::Files::Parser::parseSysMLv2("attribute t = a\\b;").second;
    ASSERT_FALSE(backslash.empty());
    EXPECT_NE(backslash[0]->description().find("write 'a\\\\b'"), std::string::npos) << backslash[0]->description();
    // Typographic quotes are no quotes of the notation.
    const std::string open = "\xE2\x80\x98";
    const std::string close = "\xE2\x80\x99";
    const auto smart = SysMLv2::Files::Parser::parseSysMLv2("attribute t = 1 [" + open + degree + "C" + close + "];").second;
    ASSERT_FALSE(smart.empty());
    EXPECT_NE(smart[0]->description().find("ASCII apostrophe"), std::string::npos) << smart[0]->description();
    EXPECT_NE(smart[0]->description().find("write '" + degree + "C'"), std::string::npos) << smart[0]->description();
    // A very long run is answered quickly, with one explanation per word and without a suggestion.
    std::string run;
    for (int i = 0; i < 5000; ++i) run += degree + "a";
    const auto start = std::chrono::steady_clock::now();
    const auto longRun = SysMLv2::Files::Parser::parseSysMLv2("attribute t = 1 [" + run + "];").second;
    EXPECT_LT(std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count(), 20.0);
    size_t explained = 0;
    for (const auto& error : longRun) {
        const auto& text = error->description();
        if (text.find("unless they are quoted") == std::string::npos) continue;
        ++explained;
        EXPECT_EQ(text.find("write"), std::string::npos) << text;
    }
    EXPECT_EQ(explained, 1u);
    // The special character is the last character of the text.
    const auto atEnd = SysMLv2::Files::Parser::parseSysMLv2("attribute t = 1" + degree).second;
    bool reported = false;
    for (const auto& error : atEnd) reported = reported || error->description().find("token recognition error at: '" + degree + "'") != std::string::npos;
    EXPECT_TRUE(reported);
}

namespace {
template<class T>
std::vector<std::shared_ptr<T>> listenerElements(const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements) {
    std::vector<std::shared_ptr<T>> result;
    for (const auto& element : elements) {
        if (auto typed = std::dynamic_pointer_cast<T>(element)) result.push_back(typed);
    }
    return result;
}
}

TEST(TestSysMLParser, TextualRepresentationIsBuiltIntoTheModel) {
    // The examples of the standard: TextualRepresentationTest.sysml and the training "22. Opaque Actions".
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        R"SYSML(package TextualRepresentationTest {
	private import ScalarValues::Real;
	item def C {
	    attribute x: Real;
	    assert constraint x_constraint {
		    rep inOCL language "ocl"
		        /* self.x > 0.0 */
	    }
	}
	action def setX {
		in c : C;
		in newX : Real;
	    language "alf"
	        /* c.x = newX;
	         * WriteLine("Set new x");
	         */
	}
	action def UpdateSensors {
		in sensors : Real[*];
		language "Alf"
			/*
			 * for (sensor in sensors) {
			 *     if (sensor.ready) {
			 *         Update(sensor);
			 *     }
			 * }
			 */
	}
})SYSML");
    ASSERT_TRUE(errors.empty());

    const auto reps = listenerElements<KerML::Entities::TextualRepresentation>(elements);
    ASSERT_GE(reps.size(), 2u);
    auto ocl = named<KerML::Entities::TextualRepresentation>(elements, "inOCL");
    ASSERT_NE(ocl, nullptr);
    EXPECT_EQ(ocl->language(), "ocl");
    EXPECT_EQ(ocl->body(), "self.x > 0.0");
    EXPECT_TRUE(ocl->isLanguage("OCL"));
    EXPECT_FALSE(ocl->isLanguage("alf"));
    const auto constraint = named<KerML::Entities::Element>(elements, "x_constraint");
    ASSERT_NE(constraint, nullptr);
    EXPECT_EQ(ocl->representedElement(), constraint);
    EXPECT_EQ(ocl->owner(), constraint);
    ASSERT_EQ(constraint->textualRepresentation().size(), 1u);
    EXPECT_EQ(constraint->textualRepresentation()[0], ocl);
    ASSERT_EQ(ocl->annotatedElements().size(), 1u);
    EXPECT_EQ(ocl->annotatedElements()[0], constraint);
    const auto setX = named<KerML::Entities::Element>(elements, "setX");
    ASSERT_NE(setX, nullptr);
    ASSERT_EQ(setX->textualRepresentation().size(), 1u);
    const auto alf = setX->textualRepresentation()[0];
    EXPECT_FALSE(alf->declaredName().has_value());
    EXPECT_EQ(alf->language(), "alf");
    EXPECT_EQ(alf->body(), "c.x = newX;\nWriteLine(\"Set new x\");");
    EXPECT_EQ(alf->representedElement(), setX);
    const auto update = named<KerML::Entities::Element>(elements, "UpdateSensors");
    ASSERT_NE(update, nullptr);
    ASSERT_EQ(update->textualRepresentation().size(), 1u);
    const auto opaque = update->textualRepresentation()[0];
    EXPECT_TRUE(opaque->isLanguage("alf"));
    EXPECT_EQ(opaque->body(), "for (sensor in sensors) {\n    if (sensor.ready) {\n        Update(sensor);\n    }\n}");
}

TEST(TestSysMLParser, AnnotationTextProcessesCommentBodies) {
    using SysMLv2::Files::AnnotationText;
    EXPECT_EQ(AnnotationText::processCommentBody("/* self.x > 0.0 */"), "self.x > 0.0");
    EXPECT_EQ(AnnotationText::processCommentBody("/**/"), "");
    EXPECT_EQ(AnnotationText::processCommentBody("/* a\n * b\n */"), "a\nb");
    EXPECT_EQ(AnnotationText::processCommentBody("/*\n * a\n *  b\n */"), "a\n b");
    EXPECT_EQ(AnnotationText::processCommentBody("/*  \r\n\t* a\r\n\t*b\r\n\t*/"), "a\nb");
    EXPECT_EQ(AnnotationText::processCommentBody("/*\n   plain\n   text\n*/"), "plain\ntext");
    // Rule 3 (strip `*` and one space) applies to the lines after the first one only.
    EXPECT_EQ(AnnotationText::processCommentBody("/* *p = 0; */"), "*p = 0;");
    EXPECT_EQ(AnnotationText::processCommentBody("/** doc */"), "* doc");
    EXPECT_EQ(AnnotationText::processCommentBody("/* *a\n * *b\n */"), "*a\n*b");
}

TEST(TestSysMLParser, TopLevelTextualRepresentationRepresentsTheRoot) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(R"SYSML(language "ocl" /* x */
package P {}
)SYSML");
    ASSERT_TRUE(errors.empty());
    const auto reps = listenerElements<KerML::Entities::TextualRepresentation>(elements);
    ASSERT_EQ(reps.size(), 1u);
    const auto rep = reps[0];
    ASSERT_EQ(rep->annotatedElements().size(), 1u);
    const auto root = rep->annotatedElements()[0];
    ASSERT_NE(root, nullptr);
    ASSERT_EQ(root->textualRepresentation().size(), 1u);
    EXPECT_EQ(root->textualRepresentation()[0], rep);
    EXPECT_EQ(rep->representedElement(), root);
}

TEST(TestSysMLParser, AnnotationTextResolvesStringValues) {
    using SysMLv2::Files::AnnotationText;
    EXPECT_EQ(AnnotationText::stringValue("\"ocl\""), "ocl");
    EXPECT_EQ(AnnotationText::stringValue("\"\""), "");
    EXPECT_EQ(AnnotationText::stringValue("\"a\\\"b\\\\c\\n\\t\\'\""), "a\"b\\c\n\t'");
    EXPECT_EQ(AnnotationText::stringValue("not quoted"), "not quoted");
}

// ---- Literals: integers outside the int64 range, multiplicity bounds, real literals that overflow, string literal escapes ----
// (the same cases as TestKerMLLiterals in TestKerMLParser.cpp: the two languages give the same value or the same error)
namespace {
using SysMLv2::Files::ErrorType;

struct ParsedLiterals {
    std::vector<std::shared_ptr<KerML::Entities::Element>> elements;
    std::vector<std::shared_ptr<SysMLv2::Files::ParserError>> errors;
    template <class T> std::shared_ptr<T> only() const {
        const auto found = listenerElements<T>(elements);
        return found.size() == 1 ? found[0] : nullptr;
    }
};

// `package P { attribute x = <expression>; }`: the expression starts at column 26.
ParsedLiterals parseSysMLValue(const std::string& expression) {
    ParsedLiterals result;
    std::tie(result.elements, result.errors) = SysMLv2::Files::Parser::parseSysMLv2("package P { attribute x = " + expression + "; }");
    return result;
}
}

TEST(TestSysMLLiterals, IntegerLiteralOutOfRangeIsOneErrorAndNeverALeakedException) {
    for (const char* literal : {"9223372036854775808", "18446744073709551616", "99999999999999999999999999999999"}) {
        SCOPED_TRACE(literal);
        const auto parsed = parseSysMLValue(literal);
        ASSERT_EQ(parsed.errors.size(), 1u);
        EXPECT_EQ(parsed.errors[0]->errorType(), ErrorType::LOGICAL_ERROR);   // (was INTERNAL_ERROR "internal: stoll")
        EXPECT_NE(parsed.errors[0]->description().find("integer literal out of range"), std::string::npos) << parsed.errors[0]->description();
        EXPECT_NE(parsed.errors[0]->description().find(literal), std::string::npos) << parsed.errors[0]->description();
        EXPECT_EQ(parsed.errors[0]->description().find("internal"), std::string::npos);
        EXPECT_EQ(parsed.errors[0]->getLine(), 1);
        EXPECT_EQ(parsed.errors[0]->getColumn(), 26);
        // (the elements built before the literal are kept, and the literal has the documented placeholder 0)
        const auto integer = parsed.only<KerML::Entities::LiteralInteger>();
        ASSERT_NE(integer, nullptr);
        EXPECT_EQ(integer->value(), 0);
    }
}

TEST(TestSysMLLiterals, TheLargestIntegerLiteralIsAccepted) {
    const auto parsed = parseSysMLValue("9223372036854775807");
    EXPECT_TRUE(parsed.errors.empty());
    const auto integer = parsed.only<KerML::Entities::LiteralInteger>();
    ASSERT_NE(integer, nullptr);
    EXPECT_EQ(integer->value(), std::numeric_limits<std::int64_t>::max());
}

TEST(TestSysMLLiterals, MinusAndTheSmallestIntegerIsTheUnaryMinusOfAnOutOfRangeLiteral) {
    // `-9223372036854775808` is no literal: it is the unary minus applied to the literal 9223372036854775808, which does not fit; the same
    // error is reported for it.
    const auto parsed = parseSysMLValue("-9223372036854775808");
    ASSERT_EQ(parsed.errors.size(), 1u);
    EXPECT_NE(parsed.errors[0]->description().find("integer literal out of range"), std::string::npos);
    EXPECT_TRUE(parseSysMLValue("-9223372036854775807").errors.empty());
}

TEST(TestSysMLLiterals, MultiplicityBoundsOutOfRange) {
    {
        const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("package P { attribute y[4294967295]; }");
        EXPECT_TRUE(errors.empty());
        const auto y = named<KerML::Entities::Feature>(elements, "y");
        ASSERT_NE(y, nullptr);
        EXPECT_TRUE(y->multiplicity().has_value());
    }
    for (const char* text : {"package P { attribute y[4294967296]; }", "package P { attribute y[0..99999999999999999999]; }",
                             "package P { attribute y[99999999999999999999..*]; }", "package P { part y[4294967296]; }"}) {
        SCOPED_TRACE(text);
        const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(text);
        ASSERT_EQ(errors.size(), 1u);
        EXPECT_EQ(errors[0]->errorType(), ErrorType::LOGICAL_ERROR);
        EXPECT_NE(errors[0]->description().find("integer literal out of range"), std::string::npos) << errors[0]->description();
        const auto y = named<KerML::Entities::Feature>(elements, "y");
        ASSERT_NE(y, nullptr);
        EXPECT_FALSE(y->multiplicity().has_value());   // (no multiplicity of another number is invented)
    }
}

TEST(TestSysMLLiterals, RealLiteralThatOverflowsADoubleIsReportedLikeAnIntegerThatDoesNotFit) {
    for (const char* literal : {"1e999", "1.5e999", "9e99999999"}) {
        SCOPED_TRACE(literal);
        const auto parsed = parseSysMLValue(literal);
        ASSERT_EQ(parsed.errors.size(), 1u);
        EXPECT_EQ(parsed.errors[0]->errorType(), ErrorType::LOGICAL_ERROR);
        EXPECT_NE(parsed.errors[0]->description().find(literal), std::string::npos) << parsed.errors[0]->description();
        EXPECT_EQ(parsed.errors[0]->getColumn(), 26);
    }
    EXPECT_TRUE(parseSysMLValue("1e300").errors.empty());
}

TEST(TestSysMLLiterals, StringEscapesAreDecoded) {
    const auto string = [](const std::string& source) {
        const auto parsed = parseSysMLValue(source);
        EXPECT_TRUE(parsed.errors.empty()) << source << (parsed.errors.empty() ? "" : ": " + parsed.errors[0]->description());
        const auto text = parsed.only<KerML::Entities::LiteralString>();
        EXPECT_NE(text, nullptr) << source;
        return text ? text->value() : std::string("<no string>");
    };
    EXPECT_EQ(string(R"("plain")"), "plain");
    EXPECT_EQ(string(R"("")"), "");
    EXPECT_EQ(string(R"("a\"b")"), "a\"b");   // (was `a\`)
    EXPECT_EQ(string(R"("\"")"), "\"");
    EXPECT_EQ(string(R"("a\\b")"), "a\\b");
    EXPECT_EQ(string(R"("a\\")"), "a\\");
    EXPECT_EQ(string(R"("it\'s")"), "it's");
    EXPECT_EQ(string(R"("a\nb\tc\bd\fe\rf")"), "a\nb\tc\bd\fe\rf");
    EXPECT_EQ(string(R"("\\n")"), "\\n");
    EXPECT_EQ(string("\"a\nb\""), "a\nb");
    EXPECT_EQ(string(R"("héllo \"wörld\"")"), "héllo \"wörld\"");
    EXPECT_EQ(string(R"("//not a comment" )"), "//not a comment");
}

TEST(TestSysMLLiterals, StringWithAnUnknownEscapeIsOneError) {
    const auto parsed = parseSysMLValue(R"("a\qb")");
    ASSERT_EQ(parsed.errors.size(), 1u);
    EXPECT_EQ(parsed.errors[0]->errorType(), ErrorType::LOGICAL_ERROR);
    EXPECT_NE(parsed.errors[0]->description().find("invalid escape sequence '\\q'"), std::string::npos) << parsed.errors[0]->description();
    EXPECT_EQ(parsed.errors[0]->getLine(), 1);
    EXPECT_EQ(parsed.errors[0]->getColumn(), 28);
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("package P { attribute x = \"first\nsecond \\x\"; }");
    ASSERT_EQ(errors.size(), 1u);
    EXPECT_EQ(errors[0]->getLine(), 2);
    EXPECT_EQ(errors[0]->getColumn(), 7);
}

TEST(TestSysMLLiterals, UnterminatedStringIsALexerErrorAtTheOpeningQuote) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("package P { attribute a = \"never closed; attribute b; }");
    ASSERT_FALSE(errors.empty());
    EXPECT_NE(errors[0]->description().find("token recognition error"), std::string::npos) << errors[0]->description();
    EXPECT_EQ(errors[0]->getLine(), 1);
    EXPECT_EQ(errors[0]->getColumn(), 26);
    const auto escaped = SysMLv2::Files::Parser::parseSysMLv2("package P { attribute a = \"closed by an escape\\\"; }");
    ASSERT_FALSE(escaped.second.empty());
    EXPECT_EQ(escaped.second[0]->getColumn(), 26);
    const auto closed = SysMLv2::Files::Parser::parseSysMLv2("package P { attribute a = \"closed\"; attribute b = \"also\"; }");
    EXPECT_TRUE(closed.second.empty());
    EXPECT_NE(named<KerML::Entities::Feature>(closed.first, "b"), nullptr);
}

TEST(TestSysMLLiterals, ColumnOfAnInvalidEscapeCountsCodePointsAndABackslashBeforeALineEndIsInvalid) {
    const auto accented = SysMLv2::Files::Parser::parseSysMLv2("package P { attribute c = \"\xC3\xA9\xC3\xA9\\q\"; }");   // "éé\q"
    ASSERT_EQ(accented.second.size(), 1u);
    EXPECT_EQ(accented.second[0]->getColumn(), 29);
    const auto lineEnd = SysMLv2::Files::Parser::parseSysMLv2("package P { attribute c = \"a\\\nb\"; }");
    ASSERT_EQ(lineEnd.second.size(), 1u);
    EXPECT_NE(lineEnd.second[0]->description().find("invalid escape sequence"), std::string::npos);
    EXPECT_EQ(lineEnd.second[0]->description().find('\n'), std::string::npos) << "the message has a raw line break";
    EXPECT_NE(lineEnd.second[0]->description().find("'\\\\n'"), std::string::npos) << lineEnd.second[0]->description();
    EXPECT_EQ(lineEnd.second[0]->getColumn(), 28);
}

TEST(TestSysMLLiterals, QuotedNamesAreDecodedAndInvalidEscapesAreReported) {
    const auto quoted = SysMLv2::Files::Parser::parseSysMLv2("package P { attribute 'it\\'s' = 1; attribute 'back\\\\slash\\tx' = 2; }");
    EXPECT_TRUE(quoted.second.empty()) << (quoted.second.empty() ? "" : quoted.second[0]->description());
    EXPECT_NE(named<KerML::Entities::Feature>(quoted.first, "it's"), nullptr);
    EXPECT_NE(named<KerML::Entities::Feature>(quoted.first, "back\\slash\tx"), nullptr);
    const auto bad = SysMLv2::Files::Parser::parseSysMLv2("package P { attribute 'a\\qb'; }");
    ASSERT_EQ(bad.second.size(), 1u);
    EXPECT_NE(bad.second[0]->description().find("invalid escape sequence '\\q' in the quoted name"), std::string::npos) << bad.second[0]->description();
    EXPECT_EQ(bad.second[0]->getColumn(), 24);
    for (const std::string name : {"it's", "back\\slash", "tab\there", "quo\"te", "a b", "x\ny"}) {
        const auto again = SysMLv2::Files::Parser::parseSysMLv2("package P { attribute " + KerML::Names::escapeName(name) + "; }");
        EXPECT_TRUE(again.second.empty()) << name;
        EXPECT_NE(named<KerML::Entities::Feature>(again.first, name), nullptr) << name;
    }
}

TEST(TestSysMLLiterals, MultiplicityBoundsAreAllChecked) {
    {
        const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("package P { attribute h[n..99999999999999999999999]; }");
        ASSERT_EQ(errors.size(), 1u);
        EXPECT_EQ(errors[0]->errorType(), ErrorType::LOGICAL_ERROR);
        EXPECT_NE(errors[0]->description().find("integer literal out of range"), std::string::npos);
        EXPECT_EQ(errors[0]->getColumn(), 27);
    }
    for (const char* text : {"package P { attribute h[2.5]; }", "package P { attribute h[1e3]; }", "package P { attribute h[1..2.5]; }"}) {
        SCOPED_TRACE(text);
        const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(text);
        ASSERT_EQ(errors.size(), 1u);
        EXPECT_EQ(errors[0]->errorType(), ErrorType::WARNING);
        EXPECT_NE(errors[0]->description().find("is not a non-negative integer literal"), std::string::npos) << errors[0]->description();
    }
    EXPECT_TRUE(SysMLv2::Files::Parser::parseSysMLv2("package P { attribute h[n]; }").second.empty());
}

TEST(TestSysMLLiterals, StringTokensOfAnnotationsShareTheDecoding) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("package P { attribute f; rep r language \"a\\\"b\" /* body */ }");
    EXPECT_TRUE(errors.empty()) << (errors.empty() ? "" : errors[0]->description());
    const auto reps = listenerElements<KerML::Entities::TextualRepresentation>(elements);
    ASSERT_EQ(reps.size(), 1u);
    EXPECT_EQ(reps[0]->language(), "a\"b");
    const auto bad = SysMLv2::Files::Parser::parseSysMLv2("package P { doc locale \"x\\y\" /* body */ }");
    ASSERT_EQ(bad.second.size(), 1u);
    EXPECT_NE(bad.second[0]->description().find("invalid escape sequence"), std::string::npos);
    EXPECT_TRUE(SysMLv2::Files::Parser::parseSysMLv2("package P { doc locale \"en\" /* it says \\n and \"quotes\" */ }").second.empty());
}

// The direction of a parameter that is written in front of a redefinition or a subsetting without a name or a kind keyword (`in :>> x;`) is recorded.
TEST(TestSysMLParser, DirectionInFrontOfARedefinitionWithoutANameIsRecorded) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { part def A { in x; out y; inout z; in attribute w; } part def B :> A { in :>> x; out :>> y; inout :>> z; in attribute :>> w; in :> x; "
        "in ref :>> x; in x2 :>> x; feature f in :>> x; :>> x; } action def Act { in a; out b; } action def Act2 :> Act { in :>> a; out :>> b; } "
        "calc def C { in v; } calc def C2 :> C { in :>> v; } }");
    EXPECT_TRUE(errors.empty()) << (errors.empty() ? "" : errors[0]->description());
    // the features of B in the order of the text: the redefinitions without a name are the ones with a redefinition and no name
    const auto features = listenerElements<KerML::Entities::Feature>(elements);
    const auto directionsOfOwner = [&](const char* owner) {
        std::vector<std::string> directions;
        for (const auto& feature : features) {
            const auto parent = feature->owner();
            if (!parent || parent->declaredName() != std::string(owner) || feature->ownedRedefinition().empty() && feature->ownedSubsetting().empty()) continue;
            if (!feature->declaredName().has_value() || !feature->ownedRedefinition().empty() || !feature->ownedSubsetting().empty()) {
                directions.push_back(!feature->direction() ? "none" : *feature->direction() == KerML::Entities::IN ? "in" : *feature->direction() == KerML::Entities::OUT ? "out" : "inout");
            }
        }
        return directions;
    };
    const auto b = directionsOfOwner("B");
    ASSERT_GE(b.size(), 9u);
    // in :>> x, out :>> y, inout :>> z, in attribute :>> w, in :> x, in ref :>> x, in x2 :>> x, feature f in :>> x, :>> x
    EXPECT_EQ(std::vector<std::string>(b.begin(), b.begin() + 9), (std::vector<std::string>{"in", "out", "inout", "in", "in", "in", "in", "in", "none"}));
    EXPECT_EQ(directionsOfOwner("Act2"), (std::vector<std::string>{"in", "out"}));
    EXPECT_EQ(directionsOfOwner("C2"), (std::vector<std::string>{"in"}));
}

// Only the keyword `abstract` or `variation` in the prefix of a definition makes it abstract: not a name, a member, a comment or the name of prefix metadata.
TEST(TestSysMLParser, DefinitionIsNotAbstractOrVariationBecauseOfOtherText) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { part def abstractThing; part def variationPoint; part def X { part abstractPart; attribute variationCount; } "
        "part def Holder { abstract part inner; } item def I { doc /* this is abstract and a variation */ } "
        "metadata def abstractMeta; metadata def variationMeta; #abstractMeta part def Tagged; #variationMeta attribute def TaggedToo; "
        "attribute def abstractAttr; action def A { abstract action inner; } individual def Ind { abstract part q; } }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    for (const char* name : {"abstractThing", "variationPoint", "X", "Holder", "I", "abstractMeta", "variationMeta", "Tagged", "TaggedToo", "abstractAttr", "A", "Ind"}) {
        SCOPED_TRACE(name);
        const auto definition = named<SysMLv2::Entities::Definition>(elements, name);
        ASSERT_NE(definition, nullptr);
        EXPECT_FALSE(definition->isAbstract());
        EXPECT_FALSE(definition->isVariation());
    }
}

TEST(TestSysMLParser, AbstractPrefixMakesEveryKindOfDefinitionAbstract) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { metadata def m; abstract part def Real; abstract attribute def RealAttr; abstract constraint def Acd; abstract occurrence def Aod; "
        "abstract individual def AI; abstract #m def EX; abstract metadata def Am; abstract #m part def Tagged; }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    for (const char* name : {"Real", "RealAttr", "Acd", "Aod", "AI", "EX", "Am", "Tagged"}) {
        SCOPED_TRACE(name);
        const auto definition = named<SysMLv2::Entities::Definition>(elements, name);
        ASSERT_NE(definition, nullptr);
        EXPECT_TRUE(definition->isAbstract());
        EXPECT_FALSE(definition->isVariation());
    }
    const auto individual = named<SysMLv2::Entities::OccurrenceDefinition>(elements, "AI");
    ASSERT_NE(individual, nullptr);
    EXPECT_TRUE(individual->isIndividual());
}

// A variation is always abstract (validateDefinitionVariationIsAbstract); an enumeration definition is always a variation.
TEST(TestSysMLParser, VariationDefinitionsAreAbstract) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { metadata def m; variation part def Var; variation attribute def VA; variation individual def VI; variation #m def VX; "
        "enum def E { enum a; } }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    for (const char* name : {"Var", "VA", "VI", "VX"}) {
        SCOPED_TRACE(name);
        const auto definition = named<SysMLv2::Entities::Definition>(elements, name);
        ASSERT_NE(definition, nullptr);
        EXPECT_TRUE(definition->isVariation());
        EXPECT_TRUE(definition->isAbstract());
    }
    const auto enumeration = named<SysMLv2::Entities::EnumerationDefinition>(elements, "E");
    ASSERT_NE(enumeration, nullptr);
    EXPECT_TRUE(enumeration->isVariation());
    EXPECT_TRUE(enumeration->isAbstract());
}

namespace {
SysMLv2::Entities::Usage* usageNamed(const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements, const std::string& name) {
    return named<SysMLv2::Entities::Usage>(elements, name).get();
}
}

TEST(TestSysMLParser, UsagePrefixesAreRecorded) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "part def Plain { part p; ref part r; derived part d; abstract part a; variation part v; derived ref dr; abstract ref ar; constant attribute c = 1; }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    for (const char* name : {"p", "r", "d", "a", "v", "dr", "ar", "c"}) ASSERT_NE(usageNamed(elements, name), nullptr) << name;
    EXPECT_TRUE(usageNamed(elements, "p")->isComposite());
    EXPECT_FALSE(usageNamed(elements, "p")->isReference());
    EXPECT_FALSE(usageNamed(elements, "p")->isDerived());
    EXPECT_FALSE(usageNamed(elements, "p")->isAbstract());
    EXPECT_FALSE(usageNamed(elements, "r")->isComposite());
    EXPECT_TRUE(usageNamed(elements, "r")->isReference());
    EXPECT_TRUE(usageNamed(elements, "d")->isDerived());
    EXPECT_TRUE(usageNamed(elements, "d")->isComposite());
    EXPECT_TRUE(usageNamed(elements, "a")->isAbstract());
    EXPECT_FALSE(usageNamed(elements, "a")->isVariation());
    EXPECT_TRUE(usageNamed(elements, "v")->isVariation());
    EXPECT_TRUE(usageNamed(elements, "v")->isAbstract());
    EXPECT_NE(named<SysMLv2::Entities::ReferenceUsage>(elements, "dr"), nullptr);
    EXPECT_TRUE(usageNamed(elements, "dr")->isDerived());
    EXPECT_TRUE(usageNamed(elements, "ar")->isAbstract());
    EXPECT_TRUE(usageNamed(elements, "c")->isConstant());
    EXPECT_FALSE(usageNamed(elements, "c")->isComposite());
}

// One usage of each kind: `derived abstract` on keyword usages, redefinitions and control nodes, `ref` on individual, snapshot, extended,
// redefinition, action and connection usages.
TEST(TestSysMLParser, UsagePrefixesReachEveryKindOfUsage) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { metadata def m; part def Base { part w; attribute q; } part def D :> Base { "
        "derived abstract occurrence oc; derived abstract individual iu; derived abstract snapshot sn; derived abstract event occurrence ev; "
        "derived abstract #m ex; derived abstract attribute :>> q; derived abstract part redefines w; derived abstract action ac; "
        "derived abstract state st; derived abstract connection co; derived abstract flow fl; derived abstract succession su first ac then st; "
        "derived abstract binding bi bind ac = st; derived abstract perform action pa; derived abstract exhibit state es; "
        "ref individual riu; ref snapshot rsn; ref #m rex; ref part :>> w; ref action rac; ref connection rco; } "
        "action def A { derived abstract merge me; derived abstract decide de; derived abstract join jo; derived abstract fork fo; } }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    for (const char* name : {"oc", "iu", "sn", "ev", "ex", "ac", "st", "co", "fl", "su", "bi", "pa", "es", "me", "de", "jo", "fo"}) {
        SCOPED_TRACE(name);
        const auto usage = usageNamed(elements, name);
        ASSERT_NE(usage, nullptr);
        EXPECT_TRUE(usage->isDerived());
        EXPECT_TRUE(usage->isAbstract());
    }
    size_t redefinitions = 0;
    for (const auto& usage : listenerElements<SysMLv2::Entities::Usage>(elements)) {
        if (usage->declaredName() || usage->ownedRedefinition().empty() || !usage->isDerived()) continue;
        EXPECT_TRUE(usage->isAbstract());
        ++redefinitions;
    }
    EXPECT_EQ(redefinitions, 2u);
    size_t referentialRedefinitions = 0;
    for (const auto& usage : listenerElements<SysMLv2::Entities::Usage>(elements)) {
        if (usage->declaredName() || usage->ownedRedefinition().empty() || usage->isDerived()) continue;
        EXPECT_FALSE(usage->isComposite());
        ++referentialRedefinitions;
    }
    EXPECT_EQ(referentialRedefinitions, 1u);
    for (const char* name : {"riu", "rsn", "rex", "rac", "rco"}) {
        SCOPED_TRACE(name);
        const auto usage = usageNamed(elements, name);
        ASSERT_NE(usage, nullptr);
        EXPECT_FALSE(usage->isComposite());
    }
}

TEST(TestSysMLParser, UsagesThatAreFeaturesOfATypeAreComposite) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "part def Base { part w; } part def D :> Base { part p { part nested; } item i; action ac; state s; calc ca; constraint co; requirement rq; "
        "occurrence o; part :>> w; }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    for (const char* name : {"p", "nested", "i", "ac", "s", "ca", "co", "rq", "o"}) {
        SCOPED_TRACE(name);
        const auto usage = usageNamed(elements, name);
        ASSERT_NE(usage, nullptr);
        EXPECT_TRUE(usage->isComposite());
    }
    const auto owner = named<SysMLv2::Entities::PartDefinition>(elements, "D");
    ASSERT_NE(owner, nullptr);
    size_t anonymous = 0;
    for (const auto& usage : listenerElements<SysMLv2::Entities::PartUsage>(elements)) {
        if (usage->declaredName() || usage->owner() != owner) continue;
        EXPECT_TRUE(usage->isComposite());
        ++anonymous;
    }
    EXPECT_EQ(anonymous, 1u);
}

TEST(TestSysMLParser, ReferentialUsages) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "package P { part def D { ref item ri; ref action rac; attribute at1; enum en; x; event occurrence ev; perform action pa; exhibit state es; "
        "in part ip; out item oi; inout port iop; end part e; port po; } "
        "part inPackage; variation part def Var { variant part p2; } attribute def AD { item inAttributeDefinition; } "
        "attribute au { item inAttributeUsage; } use case def U { include use case inc; } } part topPart;");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    for (const char* name : {"ri", "rac", "at1", "en", "x", "ev", "pa", "es", "ip", "oi", "iop", "e", "po", "inPackage", "p2",
                             "inAttributeDefinition", "inAttributeUsage", "inc", "topPart"}) {
        SCOPED_TRACE(name);
        const auto usage = usageNamed(elements, name);
        ASSERT_NE(usage, nullptr);
        EXPECT_FALSE(usage->isComposite());
    }
}

TEST(TestSysMLParser, PortUsagesAreCompositeOnlyInPorts) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("port def PD { port inner; } part def X { port p { port sub; } }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    for (const char* name : {"inner", "p", "sub"}) ASSERT_NE(usageNamed(elements, name), nullptr) << name;
    EXPECT_TRUE(usageNamed(elements, "inner")->isComposite());
    EXPECT_FALSE(usageNamed(elements, "p")->isComposite());
    EXPECT_TRUE(usageNamed(elements, "sub")->isComposite());
}

// A usage owned through a parameter membership has the direction of that membership, unless one is written.
TEST(TestSysMLParser, ParametersHaveTheDirectionOfTheirMembership) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "metadata def m; requirement def R { subject s; actor ra; stakeholder #m } calc def C { return r; } use case def U { actor a; } "
        "calc def C2 { return part rp; } calc def C3 { in x; return y; } calc def C4 { return inout z; }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    const std::vector<std::pair<const char*, KerML::Entities::FeatureDirectionKind>> expected = {
        {"s", KerML::Entities::IN}, {"ra", KerML::Entities::IN}, {"r", KerML::Entities::OUT},
        {"a", KerML::Entities::IN}, {"rp", KerML::Entities::OUT}, {"x", KerML::Entities::IN}, {"y", KerML::Entities::OUT},
        {"z", KerML::Entities::IN_OUT}};
    for (const auto& [name, direction] : expected) {
        SCOPED_TRACE(name);
        const auto usage = usageNamed(elements, name);
        ASSERT_NE(usage, nullptr);
        ASSERT_TRUE(usage->direction().has_value());
        EXPECT_EQ(*usage->direction(), direction);
        EXPECT_FALSE(usage->isComposite());
    }
    // A stakeholder cannot be named: the grammar only takes prefix metadata after the keyword.
    const auto requirement = named<SysMLv2::Entities::RequirementDefinition>(elements, "R");
    ASSERT_NE(requirement, nullptr);
    size_t stakeholders = 0;
    for (const auto& usage : listenerElements<SysMLv2::Entities::PartUsage>(elements)) {
        if (usage->declaredName() || usage->owner() != requirement) continue;
        ASSERT_TRUE(usage->direction().has_value());
        EXPECT_EQ(*usage->direction(), KerML::Entities::IN);
        ++stakeholders;
    }
    EXPECT_EQ(stakeholders, 1u);
}

// Not listed by SysML 8.2.2.6.2 Note 1, but no binding or succession of the standard library's XMI is composite.
TEST(TestSysMLParser, BindingsAndSuccessionsAreNotComposite) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "part def D { part a; part b; binding bi bind a = b; bind a = b; } action def A { action a; action b; succession su first a then b; first a then b; }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    const auto bindings = listenerElements<SysMLv2::Entities::BindingConnectorAsUsage>(elements);
    const auto successions = listenerElements<SysMLv2::Entities::SuccessionAsUsage>(elements);
    ASSERT_EQ(bindings.size(), 2u);
    ASSERT_EQ(successions.size(), 2u);
    for (const auto& binding : bindings) EXPECT_FALSE(binding->isComposite());
    for (const auto& succession : successions) EXPECT_FALSE(succession->isComposite());
}

// The `else if` of an if is a parameter of that if. The first member of a body is owned through a ParameterMembership too, but is not one.
TEST(TestSysMLParser, ElseIfIsAnInputParameterAndBodyMembersStayComposite) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "action def A { attribute c; if c { action a1; ref action a2; } else if c { } while c { if c { } } }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    const auto definition = named<SysMLv2::Entities::ActionDefinition>(elements, "A");
    ASSERT_NE(definition, nullptr);
    size_t elseIfs = 0;
    size_t others = 0;
    for (const auto& usage : listenerElements<SysMLv2::Entities::IfActionUsage>(elements)) {
        const auto owner = std::dynamic_pointer_cast<SysMLv2::Entities::IfActionUsage>(usage->owner());
        if (owner) {
            ASSERT_TRUE(usage->direction().has_value());
            EXPECT_EQ(*usage->direction(), KerML::Entities::IN);
            EXPECT_FALSE(usage->isComposite());
            ++elseIfs;
        } else {
            // the outer if, and the if that is the first member of the body of the while
            EXPECT_FALSE(usage->direction().has_value());
            ++others;
        }
    }
    EXPECT_EQ(elseIfs, 1u);
    EXPECT_EQ(others, 2u);
    ASSERT_NE(usageNamed(elements, "a1"), nullptr);
    ASSERT_NE(usageNamed(elements, "a2"), nullptr);
    EXPECT_TRUE(usageNamed(elements, "a1")->isComposite());
    EXPECT_FALSE(usageNamed(elements, "a2")->isComposite());
}

// `terminate` creates no element: its prefix must not reach the enclosing action.
TEST(TestSysMLParser, PrefixOfTerminateIsNotAppliedToTheEnclosingUsage) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "action def A { in action q { derived ref terminate { derived part in2; } } }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    ASSERT_NE(usageNamed(elements, "q"), nullptr);
    ASSERT_NE(usageNamed(elements, "in2"), nullptr);
    EXPECT_FALSE(usageNamed(elements, "q")->isDerived());
    EXPECT_TRUE(usageNamed(elements, "in2")->isDerived());
}

// The prefix written behind `end` belongs to the cross feature.
TEST(TestSysMLParser, PrefixOfACrossFeatureIsNotAppliedToTheEnd) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("connection def C { end derived x2 [1] part y; end part z; }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    ASSERT_NE(usageNamed(elements, "x2"), nullptr);
    ASSERT_NE(usageNamed(elements, "y"), nullptr);
    EXPECT_TRUE(usageNamed(elements, "x2")->isDerived());
    EXPECT_FALSE(usageNamed(elements, "y")->isDerived());
}

namespace {
const char* const ShortFormTargets =
    "action a { action inner; } action other; state s; state otherState; part ev; part otherPart; requirement r0; requirement otherRequirement; "
    "use case uc0; use case otherCase; constraint c0; constraint otherConstraint; concern cn0; concern otherConcern; rendering rd0; "
    "rendering otherRendering; part subj; ";

/// The usages of the metaclass T that have a reference subsetting.
template<class T>
std::vector<std::shared_ptr<T>> referencing(const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements) {
    std::vector<std::shared_ptr<T>> result;
    for (const auto& usage : listenerElements<T>(elements)) {
        if (usage->ownedReferenceSubsetting().has_value()) result.push_back(usage);
    }
    return result;
}

/// The feature the reference subsetting of @p feature names; null without one.
std::shared_ptr<KerML::Entities::Feature> referencedBy(const std::shared_ptr<KerML::Entities::Feature>& feature) {
    if (!feature || !feature->ownedReferenceSubsetting().has_value()) return nullptr;
    return (*feature->ownedReferenceSubsetting())->subsettedFeature();
}

/// Parses the member behind the declarations of the targets: exactly one usage of the metaclass T references `target`, and the
/// specialization written behind the reference (`:> other`) belongs to it too.
template<class T>
void expectShortForm(const std::string& member, const std::string& target, const std::string& other) {
    SCOPED_TRACE(member);
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(ShortFormTargets + member);
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    const auto usages = referencing<T>(elements);
    ASSERT_EQ(usages.size(), 1u);
    EXPECT_FALSE(usages[0]->declaredName().has_value());
    // (a placeholder has the written name too: the targets must be the declared features)
    const auto referenced = referencedBy(usages[0]);
    ASSERT_NE(referenced, nullptr);
    EXPECT_FALSE(SysMLv2::Files::isUnresolved(referenced));
    EXPECT_EQ(referenced, named<KerML::Entities::Feature>(elements, target));
    const auto specialized = named<KerML::Entities::Feature>(elements, other);
    ASSERT_NE(specialized, nullptr);
    const auto specializations = usages[0]->ownedSpecialization();
    EXPECT_EQ(std::count_if(specializations.begin(), specializations.end(),
                            [&](const auto& specialization) { return specialization && specialization->general() == specialized; }), 1);
}
}

TEST(TestSysMLParser, ShortFormsHaveAReferenceSubsettingAndTheirSpecializations) {
    expectShortForm<SysMLv2::Entities::ReferenceUsage>("variation part def V { variant ev :> otherPart; }", "ev", "otherPart");
    expectShortForm<SysMLv2::Entities::PerformActionUsage>("part def M { perform a :> other; }", "a", "other");
    expectShortForm<SysMLv2::Entities::ExhibitStateUsage>("part def M { exhibit s :> otherState; }", "s", "otherState");
    expectShortForm<SysMLv2::Entities::EventOccurrenceUsage>("part def M { event ev :> otherPart; }", "ev", "otherPart");
    expectShortForm<SysMLv2::Entities::SatisfyRequirementUsage>("part def M { satisfy r0 :> otherRequirement; }", "r0", "otherRequirement");
    expectShortForm<SysMLv2::Entities::SatisfyRequirementUsage>("part def M { assert not satisfy r0 :> otherRequirement by subj; }", "r0", "otherRequirement");
    expectShortForm<SysMLv2::Entities::IncludeUseCaseUsage>("part def M { include uc0 :> otherCase; }", "uc0", "otherCase");
    expectShortForm<SysMLv2::Entities::AssertConstraintUsage>("part def M { assert c0 :> otherConstraint; }", "c0", "otherConstraint");
    expectShortForm<SysMLv2::Entities::ConstraintUsage>("requirement def R { require c0 :> otherConstraint; }", "c0", "otherConstraint");
    expectShortForm<SysMLv2::Entities::ConstraintUsage>("requirement def R { assume c0 :> otherConstraint; }", "c0", "otherConstraint");
    expectShortForm<SysMLv2::Entities::ConcernUsage>("requirement def R { frame cn0 :> otherConcern; }", "cn0", "otherConcern");
    expectShortForm<SysMLv2::Entities::RenderingUsage>("view def Vw { render rd0 :> otherRendering; }", "rd0", "otherRendering");
}

TEST(TestSysMLParser, ShortFormsKeepTheTypingWrittenBehindTheReference) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "part def T; action a; part ev; part def M { perform a : T; event ev : T; } variation part def V { variant ev : T; }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    const auto usages = referencing<SysMLv2::Entities::Usage>(elements);
    ASSERT_EQ(usages.size(), 3u);
    const auto definition = named<KerML::Entities::Type>(elements, "T");
    ASSERT_NE(definition, nullptr);
    for (const auto& usage : usages) {
        ASSERT_EQ(usage->type().size(), 1u);
        EXPECT_EQ(usage->type().front(), definition);
        const auto referenced = referencedBy(usage);
        ASSERT_NE(referenced, nullptr);
        EXPECT_FALSE(SysMLv2::Files::isUnresolved(referenced));
    }
}

TEST(TestSysMLParser, ShortFormsReferenceAFeatureChainLikeReferencesDoes) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "action a { action inner; } part def M { ref action r references a.inner; perform a.inner; }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    const auto reference = named<SysMLv2::Entities::ActionUsage>(elements, "r");
    const auto performs = referencing<SysMLv2::Entities::PerformActionUsage>(elements);
    ASSERT_NE(reference, nullptr);
    ASSERT_EQ(performs.size(), 1u);
    const auto inner = named<KerML::Entities::Feature>(elements, "inner");
    ASSERT_NE(inner, nullptr);
    EXPECT_EQ(referencedBy(reference), inner);
    EXPECT_EQ(referencedBy(performs[0]), inner);
}

TEST(TestSysMLParser, LongFormsHaveNoReferenceSubsetting) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "part def M { perform action pa; exhibit state es; event occurrence eo; satisfy requirement sr; include use case iu; "
        "assert constraint ac; } requirement def R { require constraint rc; assume constraint mc; frame constraint fc; } "
        "view def Vw { render rendering rr; } variation part def V { variant part vp; } state def S { entry action en; do action du; exit action ex; }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    for (const char* name : {"pa", "es", "eo", "sr", "iu", "ac", "rc", "mc", "fc", "rr", "vp", "en", "du", "ex"}) {
        SCOPED_TRACE(name);
        ASSERT_NE(usageNamed(elements, name), nullptr);
    }
    EXPECT_TRUE(referencing<SysMLv2::Entities::Usage>(elements).empty());
}

TEST(TestSysMLParser, ShortFormsInStateBodiesAndTransitionsLeaveTheEnclosingElementAlone) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
        "action a; state def S { entry a; do a; exit a; state s1; state s2; transition t first s1 do a then s2; }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    const auto definition = named<SysMLv2::Entities::StateDefinition>(elements, "S");
    const auto transition = named<SysMLv2::Entities::TransitionUsage>(elements, "t");
    ASSERT_NE(definition, nullptr);
    ASSERT_NE(transition, nullptr);
    const auto performs = referencing<SysMLv2::Entities::PerformActionUsage>(elements);
    ASSERT_EQ(performs.size(), 3u);
    const auto action = named<KerML::Entities::Feature>(elements, "a");
    ASSERT_NE(action, nullptr);
    for (const auto& perform : performs) {
        EXPECT_EQ(perform->owner(), definition);
        EXPECT_EQ(referencedBy(perform), action);
    }
    EXPECT_FALSE(transition->ownedReferenceSubsetting().has_value());
    EXPECT_TRUE(transition->ownedSpecialization().empty());
}

namespace {
template<class T>
std::vector<std::shared_ptr<T>> allOf(const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements) {
    std::vector<std::shared_ptr<T>> result;
    for (const auto& element : elements) {
        if (auto typed = std::dynamic_pointer_cast<T>(element)) result.push_back(typed);
    }
    return result;
}

// The annotation is owned by `owner` and annotates exactly it; a documentation also documents it.
void expectAnnotates(const std::shared_ptr<KerML::Entities::Comment>& comment, const std::shared_ptr<KerML::Entities::Element>& owner) {
    ASSERT_NE(comment, nullptr);
    ASSERT_NE(owner, nullptr);
    EXPECT_EQ(comment->owner(), owner);
    ASSERT_EQ(comment->annotatedElements().size(), 1u);
    EXPECT_EQ(comment->annotatedElements()[0], owner);
    if (const auto documentation = std::dynamic_pointer_cast<KerML::Entities::Documentation>(comment)) {
        EXPECT_EQ(documentation->documentedElement(), owner);
    }
}
}

TEST(TestSysMLParser, AnnotationsInADependencyBodyAnnotateTheDependency) {
    for (const char* body : {"doc /* x */", "/* y */", "comment c /* z */"}) {
        SCOPED_TRACE(body);
        const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(
            std::string("package P { part def a; part def b; dependency d from a to b { ") + body + " } }");
        ASSERT_TRUE(errors.empty()) << errors[0]->description();
        const auto comments = allOf<KerML::Entities::Comment>(elements);
        ASSERT_EQ(comments.size(), 1u);
        expectAnnotates(comments[0], named<KerML::Entities::Dependency>(elements, "d"));
    }
}

TEST(TestSysMLParser, AnnotationsInAnImportBodyAnnotateTheImport) {
    for (const bool membership : {true, false}) {
        for (const char* body : {"doc /* d */", "/* x */", "comment c /* z */"}) {
            const std::string import = std::string("private import P::") + (membership ? "A" : "*") + " { " + body + " }";
            SCOPED_TRACE(import);
            const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("package P { part def A; } package Q { " + import + " part x : A; }", "", true);
            EXPECT_TRUE(errors.empty()) << errors[0]->description();
            const auto imports = allOf<KerML::Entities::Import>(elements);
            ASSERT_EQ(imports.size(), 1u);
            EXPECT_EQ(allOf<KerML::Entities::MembershipImport>(elements).size(), membership ? 1u : 0u);
            EXPECT_EQ(allOf<KerML::Entities::NamespaceImport>(elements).size(), membership ? 0u : 1u);
            EXPECT_EQ(imports[0]->owner(), named<KerML::Entities::Package>(elements, "Q"));
            const auto comments = allOf<KerML::Entities::Comment>(elements);
            ASSERT_EQ(comments.size(), 1u);
            expectAnnotates(comments[0], imports[0]);
        }
    }
}

TEST(TestSysMLParser, ADocumentationAnnotatesTheDefinitionThatContainsIt) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("item def I { doc /* t */ }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    const auto documentations = allOf<KerML::Entities::Documentation>(elements);
    ASSERT_EQ(documentations.size(), 1u);
    expectAnnotates(documentations[0], named<SysMLv2::Entities::ItemDefinition>(elements, "I"));
}

TEST(TestSysMLParser, ATopLevelDocumentationAnnotatesTheRootNamespace) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("doc /* x */ /* y */ package P;");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    const auto comments = allOf<KerML::Entities::Comment>(elements);
    ASSERT_EQ(comments.size(), 2u);
    const auto root = named<KerML::Entities::Package>(elements, "P")->owner();
    ASSERT_NE(root, nullptr);
    for (const auto& comment : comments) expectAnnotates(comment, root);
}

TEST(TestSysMLParser, TheImportedMembershipOfAnElementImportIsItsOwningMembership) {
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2("package P { part def A; } package Q { import P::A; }");
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    const auto imports = allOf<KerML::Entities::MembershipImport>(elements);
    const auto imported = named<SysMLv2::Entities::PartDefinition>(elements, "A");
    ASSERT_EQ(imports.size(), 1u);
    ASSERT_NE(imported, nullptr);
    ASSERT_NE(imported->owningMembership(), nullptr);
    EXPECT_EQ(imports[0]->importedMembership(), imported->owningMembership());
}

TEST(TestSysMLParser, TheImportedMembershipOfAnAliasImportIsTheAlias) {
    for (const char* text : {"package P { part def A; alias B for A; } package Q { import P::B; }",
                             "package R { part def A; } package P { alias A for R::A; } package Q { import P::A; }",
                             "package P { part def A; alias <B> C for A; } package Q { import P::B; }",
                             "package P { part def A; alias 'x::y' for A; } package Q { import P::'x::y'; }"}) {
        SCOPED_TRACE(text);
        const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(text);
        ASSERT_TRUE(errors.empty()) << errors[0]->description();
        const auto imports = allOf<KerML::Entities::MembershipImport>(elements);
        ASSERT_EQ(imports.size(), 1u);
        const auto membership = imports[0]->importedMembership();
        ASSERT_NE(membership, nullptr);
        EXPECT_EQ(std::dynamic_pointer_cast<KerML::Entities::OwningMembership>(membership), nullptr);
        EXPECT_NE(membership->owner(), nullptr);
        EXPECT_EQ(membership->memberElement(), named<SysMLv2::Entities::PartDefinition>(elements, "A"));
    }
}

namespace {
// The annotating element in the body of a relationship has its own members: they are owned as everywhere else.
void expectMetadataInABodyOwnsItsMembers(const std::string& text) {
    SCOPED_TRACE(text);
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(text, "", true);
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    const auto usages = allOf<SysMLv2::Entities::MetadataUsage>(elements);
    ASSERT_EQ(usages.size(), 1u);
    const auto members = allOf<KerML::Entities::Feature>(usages[0]->ownedElements());
    ASSERT_EQ(members.size(), 1u);
    EXPECT_NE(members[0]->owningMembership(), nullptr);
    EXPECT_EQ(members[0]->owner(), usages[0]);
    const auto values = allOf<KerML::Entities::FeatureValue>(elements);
    ASSERT_EQ(values.size(), 1u);
    EXPECT_EQ(values[0]->owner(), members[0]);
    EXPECT_EQ(values[0]->owningRelatedElement(), members[0]);
    const auto owned = members[0]->ownedElements();
    EXPECT_FALSE(owned.empty());
    for (const auto& element : owned) EXPECT_EQ(element->owner(), members[0]) << element->getType();
}
}

TEST(TestSysMLParser, AMetadataAnnotationInARelationshipBodyOwnsItsMembers) {
    expectMetadataInABodyOwnsItsMembers("package P { metadata def T { attribute x; } part def a; part def b; dependency d from a to b { @T { x = 1; } } }");
    expectMetadataInABodyOwnsItsMembers("package P { metadata def T { attribute x; } part def A; } package Q { private import P::A { @P::T { x = 1; } } }");
}

namespace {
// Parses the text without errors and expects the named feature to have the given isOrdered / isUnique.
void expectOrderedAndUnique(const std::string& text, const std::string& name, bool ordered, bool unique) {
    SCOPED_TRACE(text);
    const auto [elements, errors] = SysMLv2::Files::Parser::parseSysMLv2(text);
    ASSERT_TRUE(errors.empty()) << errors[0]->description();
    const auto feature = named<KerML::Entities::Feature>(elements, name);
    ASSERT_NE(feature, nullptr);
    EXPECT_EQ(feature->isOrdered(), ordered);
    EXPECT_EQ(feature->isUnique(), unique);
}
}

TEST(TestSysMLParser, ANameInAMultiplicityBoundIsNotTheKeywordOrdered) {
    expectOrderedAndUnique("part def P { attribute orderedCount; part a [1..orderedCount]; }", "a", false, true);
    expectOrderedAndUnique("part def P { attribute reordered; part e [reordered]; }", "e", false, true);
    expectOrderedAndUnique("part def P { attribute orderedCount; attribute a [orderedCount..*] nonunique; }", "a", false, false);
}

TEST(TestSysMLParser, ANameInAMultiplicityBoundIsNotTheKeywordNonunique) {
    expectOrderedAndUnique("part def P { attribute nonuniqueN; part b [nonuniqueN] ordered; }", "b", true, true);
    expectOrderedAndUnique("part def P { attribute nonuniqueN; item b [1..nonuniqueN]; }", "b", false, true);
}

TEST(TestSysMLParser, TheMultiplicityKeywordsSetOrderedAndUnique) {
    expectOrderedAndUnique("part a [2];", "a", false, true);
    expectOrderedAndUnique("part a [2] ordered;", "a", true, true);
    expectOrderedAndUnique("part a [2] nonunique;", "a", false, false);
    expectOrderedAndUnique("part a [2] ordered nonunique;", "a", true, false);
    expectOrderedAndUnique("part a [2] nonunique ordered;", "a", true, false);
    expectOrderedAndUnique("part a ordered;", "a", true, true);
    expectOrderedAndUnique("part a nonunique;", "a", false, false);
    expectOrderedAndUnique("part a ordered nonunique;", "a", true, false);
    expectOrderedAndUnique("part a nonunique ordered;", "a", true, false);
    expectOrderedAndUnique("part def P { attribute a [0..*] ordered nonunique; }", "a", true, false);
    expectOrderedAndUnique("item def I { item a [1..*] nonunique; }", "a", false, false);
}

// A multiplicity part without the keyword does not take back the 'ordered' that another part of the same feature wrote.
TEST(TestSysMLParser, ALaterMultiplicityPartKeepsOrdered) {
    expectOrderedAndUnique("part def Q { part y; } part def P :> Q { end x ordered :>> y [2]; }", "x", true, true);
    expectOrderedAndUnique("item def T; part def Q { part y; } part def P :> Q { end x : T [1] ordered :>> y [2] nonunique; }", "x", true, false);
    expectOrderedAndUnique("part def P { part b; part z ordered { subset z subsets b [2]; } }", "z", true, true);
}

TEST(TestSysMLParser, APayloadMultiplicityKeepsTheFlowOrdered) {
    for (const char* kind : {"flow", "succession flow", "message"}) {
        expectOrderedAndUnique(std::string("item def T; part def P { part a; part b; ") + kind + " f ordered of x : T [2] from a to b; }", "f", true, true);
    }
}

TEST(TestSysMLParser, AFeatureWithoutTheKeywordIsNotOrdered) {
    expectOrderedAndUnique("part a [2];", "a", false, true);
}
