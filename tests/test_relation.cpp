// Unit tests for relation parsing and colors.
#include <string>

#include "relation.h"
#include "test_framework.h"

static void parsesAllThree() {
    Relation r = Relation::Any;
    CHECK(RelationInfo::parse("friend", r) && r == Relation::Friend);
    CHECK(RelationInfo::parse("Family", r) && r == Relation::Family);
    CHECK(RelationInfo::parse("COLLEAGUE", r) && r == Relation::Colleague);
}

static void rejectsUnknownWords() {
    Relation r = Relation::Any;
    CHECK(!RelationInfo::parse("enemy", r));
    CHECK(!RelationInfo::parse("any", r));
    CHECK(r == Relation::Any);
}

static void colorsAreDifferent() {
    CHECK(std::string(RelationInfo::colorName(Relation::Friend)) == "Green");
    CHECK(std::string(RelationInfo::colorName(Relation::Family)) == "Red");
    CHECK(std::string(RelationInfo::colorName(Relation::Colleague)) == "Blue");
}

void runRelationTests(TestRunner& runner) {
    if (!runner.startSuite("relation", "Relation types and colors")) {
        return;
    }
    runner.run("parses the three relations", parsesAllThree);
    runner.run("rejects unknown words", rejectsUnknownWords);
    runner.run("each relation has its own color", colorsAreDifferent);
}
