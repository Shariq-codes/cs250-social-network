#include <fstream>
#include <sstream>

#include "loader.h"
#include "ranking.h"
#include "test_framework.h"

// Loads the real dataset. Expected values below were worked out by hand.
static bool loadDataset(Network& network) {
    std::ifstream records("data/records.csv"), edges("data/edges.csv");
    std::ostringstream log;
    Loader loader(network, log);
    int rejected = records && edges
                       ? loader.loadRecords(records) + loader.loadEdges(edges)
                       : -1;
    return rejected == 0 && network.records().size() == 24 &&
           network.graph()->edgeCount() == 26;
}

static void hashAgreesWithList() {
    Network network;
    CHECK(loadDataset(network));
    for (const RecordList::Node* n = network.records().head(); n != nullptr; n = n->next) {
        CHECK(network.find(n->record.id) == &n->record);
    }
}

static void bfsMatchesHandResult() {
    Network network;
    if (!loadDataset(network)) {
        CHECK(false);
        return;
    }
    // Hops from 101 to people 101..124; -1 means unreachable.
    const int expected[24] = {0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6,
                              7, 8, 7, 6, -1, -1, -1, -1, -1, -1, -1, -1};
    int order[24], dist[24], parent[24];
    CHECK(network.graph()->bfs(network.find(101)->slot, order, dist, parent) == 16);
    for (int i = 0; i < 24; ++i) {
        CHECK(dist[network.find(101 + i)->slot] == expected[i]);
    }
}

static void bfsByRelationMatchesHandResult() {
    Network network;
    if (!loadDataset(network)) {
        CHECK(false);
        return;
    }
    const Graph& graph = *network.graph();
    int order[24], dist[24], parent[24];
    int start = network.find(101)->slot;

    // Family from 101: 103, 104, 106.
    CHECK(graph.bfs(start, order, dist, parent, Relation::Family) == 4);
    CHECK(dist[network.find(106)->slot] == 3);
    // Friend from 101: 102, 104.
    CHECK(graph.bfs(start, order, dist, parent, Relation::Friend) == 3);
    CHECK(dist[network.find(104)->slot] == 2);
    // Colleague from 101: nobody. From 103: 105, 107, 109, 111.
    CHECK(graph.bfs(start, order, dist, parent, Relation::Colleague) == 1);
    CHECK(graph.bfs(network.find(103)->slot, order, dist, parent, Relation::Colleague) == 5);
    CHECK(dist[network.find(111)->slot] == 4);
}

static void rankingMatchesHandResult() {
    Network network;
    if (!loadDataset(network)) {
        CHECK(false);
        return;
    }
    const int top[5] = {106, 116, 103, 110, 101};
    Ranking ranking(network.records());
    for (int i = 0; i < 5; ++i) {
        CHECK(ranking.at(i).id == top[i]);
    }
    CHECK(ranking.at(23).id == 111);  // lowest score, 47
    for (int i = 0; i + 1 < 24; ++i) {
        if (ranking.at(i).id == 102) {
            CHECK(ranking.at(i + 1).id == 109);  // tie on 72
        }
    }
}

void runIntegrationTests(TestRunner& runner) {
    if (!runner.startSuite("integration", "Integration on the real dataset")) {
        return;
    }
    runner.run("hash index agrees with the linked list", hashAgreesWithList);
    runner.run("BFS matches the hand-computed answer", bfsMatchesHandResult);
    runner.run("BFS by relation matches the hand-computed answer",
               bfsByRelationMatchesHandResult);
    runner.run("ranking matches the hand-computed answer", rankingMatchesHandResult);
}
