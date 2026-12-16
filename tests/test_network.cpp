// Unit tests for the Network class.
#include "network.h"
#include "test_framework.h"

static void addsToStoreAndIndex() {
    Network network;
    CHECK(network.addRecord(TestRunner::person(5, 10)));
    CHECK(network.records().size() == 1 && network.index().size() == 1);
    CHECK(network.find(5) == &network.records().head()->record);
}

static void graphMatchesStoreSize() {
    Network network;
    network.addRecord(TestRunner::person(1, 1));
    network.addRecord(TestRunner::person(2, 2));
    network.resetGraph();
    CHECK(network.graph()->vertexCount() == 2);
    network.addRecord(TestRunner::person(3, 3));
    CHECK(network.graph() == nullptr);
}

void runNetworkTests(TestRunner& runner) {
    if (!runner.startSuite("network", "Network")) {
        return;
    }
    runner.run("record goes into store and index", addsToStoreAndIndex);
    runner.run("graph is sized to the store", graphMatchesStoreSize);
}
