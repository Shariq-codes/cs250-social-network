#include <sstream>

#include "loader.h"
#include "ranking.h"
#include "test_framework.h"

// The five edge cases required by the handout.

static void emptyDataset() {
    Network network;
    std::istringstream records(""), edges("");
    std::ostringstream log;
    Loader loader(network, log);
    CHECK(loader.loadRecords(records) == 0);
    CHECK(loader.loadEdges(edges) == 0);
    CHECK(network.records().size() == 0 && network.graph()->edgeCount() == 0);
    CHECK(network.find(1) == nullptr);
    CHECK(Ranking(network.records()).size() == 0);
}

static void singleRecord() {
    Network network;
    CHECK(network.addRecord(TestRunner::person(1, 50)));
    network.resetGraph();
    int order[1], dist[1], parent[1];
    CHECK(network.graph()->bfs(0, order, dist, parent) == 1);
    Ranking ranking(network.records());
    CHECK(ranking.at(0).id == 1);
}

static void duplicateIdRejected() {
    Network network;
    CHECK(network.addRecord(TestRunner::person(1, 10)));
    CHECK(!network.addRecord(TestRunner::person(1, 99)));
    CHECK(network.records().size() == 1);
    CHECK(network.find(1)->score == 10);  // original untouched
}

static void missingIdLookup() {
    Network network;
    network.addRecord(TestRunner::person(1, 10));
    CHECK(network.find(999) == nullptr);
    CHECK(network.records().find(999) == nullptr);
}

static void forcedCollision() {
    Record a = TestRunner::person(1, 10);
    Record b = TestRunner::person(12, 20);  // 1 % 11 == 12 % 11 == 1
    HashIndex index(11);
    index.insert(&a);
    index.insert(&b);
    CHECK(index.bucketOf(1) == index.bucketOf(12));
    CHECK(index.chainLength(1) == 2);
    CHECK(index.find(1) == &a);
    CHECK(index.find(12) == &b);
    CHECK(index.find(23) == nullptr);  // same bucket, not present
}

void runEdgeCaseTests(TestRunner& runner) {
    if (!runner.startSuite("edge", "Required edge cases")) {
        return;
    }
    runner.run("empty dataset", emptyDataset);
    runner.run("single record", singleRecord);
    runner.run("duplicate ID rejected", duplicateIdRejected);
    runner.run("missing ID lookup", missingIdLookup);
    runner.run("forced hash collision", forcedCollision);
}
