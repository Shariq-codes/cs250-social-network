#include <fstream>
#include <sstream>

#include "loader.h"
#include "test_framework.h"

static void parsesNumbersStrictly() {
    int value = 0;
    CHECK(Loader::parseNumber("123", value) && value == 123);
    CHECK(!Loader::parseNumber("", value));
    CHECK(!Loader::parseNumber("-4", value));
    CHECK(!Loader::parseNumber("12x", value));
    CHECK(!Loader::parseNumber("1234567890", value));
}

static void storesRelationOnEdge() {
    Network network;
    std::istringstream records("1,A,Chess,10\n2,B,Art,20\n"), edges("1,2,family\n");
    std::ostringstream log;
    Loader loader(network, log);
    CHECK(loader.loadRecords(records) == 0);
    CHECK(loader.loadEdges(edges) == 0);
    CHECK(network.graph()->findEdge(0, 1)->relation == Relation::Family);
    CHECK(network.graph()->findEdge(1, 0)->relation == Relation::Family);
}

static void rejectsBadFilesLineByLine() {
    Network network;
    std::ifstream records("data/bad_records.csv"), edges("data/bad_edges.csv");
    CHECK(records && edges);
    std::ostringstream log;
    Loader loader(network, log);
    CHECK(loader.loadRecords(records) == 3);  // duplicate + 2 malformed
    CHECK(loader.loadEdges(edges) == 5);  // unknown ID, self, repeat, relation, fields
    CHECK(network.records().size() == 2 && network.graph()->edgeCount() == 1);
    CHECK(log.str().find("duplicate ID 1") != std::string::npos);
    CHECK(log.str().find("unknown ID 99") != std::string::npos);
    CHECK(log.str().find("unknown relation enemy") != std::string::npos);
}

void runLoaderTests(TestRunner& runner) {
    if (!runner.startSuite("loader", "Loader and validation")) {
        return;
    }
    runner.run("numbers are parsed strictly", parsesNumbersStrictly);
    runner.run("relation is stored on the edge", storesRelationOnEdge);
    runner.run("bad input files are rejected line by line", rejectsBadFilesLineByLine);
}
