// Unit tests for the merge-sort ranking.
#include "ranking.h"
#include "test_framework.h"

static void sortsByScore() {
    RecordList list;
    list.append(TestRunner::person(1, 10));
    list.append(TestRunner::person(2, 90));
    list.append(TestRunner::person(3, 50));
    Ranking ranking(list);
    CHECK(ranking.at(0).id == 2 && ranking.at(1).id == 3 && ranking.at(2).id == 1);
}

static void breaksTiesById() {
    RecordList list;
    list.append(TestRunner::person(9, 70));
    list.append(TestRunner::person(4, 70));
    Ranking ranking(list);
    CHECK(ranking.at(0).id == 4 && ranking.at(1).id == 9);
}

static void usesSharedStore() {
    RecordList list;
    Record* stored = list.append(TestRunner::person(1, 10));
    Ranking ranking(list);
    CHECK(&ranking.at(0) == stored);
}

void runRankingTests(TestRunner& runner) {
    if (!runner.startSuite("ranking", "Component 4 - merge-sort ranking")) {
        return;
    }
    runner.run("sorts by score", sortsByScore);
    runner.run("ties broken by ID", breaksTiesById);
    runner.run("ranks the shared store", usesSharedStore);
}
