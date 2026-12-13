#include "graph.h"
#include "test_framework.h"

static void bfsDistances() {
    Graph g(4);  // chain 0-1-2, vertex 3 alone
    g.addEdge(0, 1, Relation::Friend);
    g.addEdge(1, 2, Relation::Family);
    int order[4], dist[4], parent[4];
    CHECK(g.bfs(0, order, dist, parent) == 3);
    CHECK(dist[2] == 2 && parent[2] == 1);
    CHECK(dist[3] == -1);
}

static void cycleDoesNotHang() {
    Graph g(3);
    g.addEdge(0, 1, Relation::Friend);
    g.addEdge(1, 2, Relation::Friend);
    g.addEdge(2, 0, Relation::Friend);
    int order[3], dist[3], parent[3];
    CHECK(g.bfs(0, order, dist, parent) == 3);  // terminates, no repeats
    CHECK(g.dfs(0, order) == 3);
}

static void dfsOrder() {
    Graph g(4);  // 0-1, 0-2, 1-3
    g.addEdge(0, 1, Relation::Friend);
    g.addEdge(0, 2, Relation::Friend);
    g.addEdge(1, 3, Relation::Friend);
    int order[4];
    CHECK(g.dfs(0, order) == 4);
    CHECK(order[0] == 0 && order[1] == 1 && order[2] == 3 && order[3] == 2);
}

static void searchFollowsOneRelation() {
    Graph g(4);  // 0 -friend- 1 -family- 2,  0 -family- 3
    g.addEdge(0, 1, Relation::Friend);
    g.addEdge(1, 2, Relation::Family);
    g.addEdge(0, 3, Relation::Family);
    int order[4], dist[4], parent[4];
    CHECK(g.bfs(0, order, dist, parent, Relation::Family) == 2);
    CHECK(dist[3] == 1 && dist[1] == -1 && dist[2] == -1);
    CHECK(g.dfs(0, order, Relation::Friend) == 2);
    CHECK(g.bfs(0, order, dist, parent, Relation::Colleague) == 1);
}

static void rejectsBadEdges() {
    Graph g(3);
    CHECK(g.addEdge(0, 1, Relation::Friend));
    CHECK(!g.addEdge(1, 0, Relation::Family));  // pair already connected
    CHECK(!g.addEdge(2, 2, Relation::Friend));  // self-loop
    CHECK(!g.addEdge(0, 3, Relation::Friend));  // out of range
    CHECK(!g.addEdge(0, 2, Relation::Any));     // Any is only a filter
    CHECK(g.edgeCount() == 1 && g.degree(0) == 1 && g.degree(2) == 0);
}

void runGraphTests(TestRunner& runner) {
    if (!runner.startSuite("graph", "Component 3 - graph")) {
        return;
    }
    runner.run("BFS distances and unreachable vertex", bfsDistances);
    runner.run("cycle does not hang BFS/DFS", cycleDoesNotHang);
    runner.run("DFS visiting order", dfsOrder);
    runner.run("search follows only the chosen relation", searchFollowsOneRelation);
    runner.run("bad edges rejected", rejectsBadEdges);
}
