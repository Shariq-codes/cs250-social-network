// Component 3: undirected adjacency-list graph whose edges carry a relation type.
#ifndef GRAPH_H
#define GRAPH_H

#include "relation.h"

class Graph {
public:
    struct Edge {
        int to;
        Relation relation;
        Edge* next;
    };

    explicit Graph(int vertexCount);
    ~Graph();
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

    bool addEdge(int u, int v, Relation relation);

    int vertexCount() const { return vertexCount_; }
    int edgeCount() const { return edgeCount_; }
    int degree(int u) const;
    const Edge* neighbours(int u) const;
    const Edge* findEdge(int u, int v) const;

    int bfs(int start, int* order, int* dist, int* parent,
            Relation filter = Relation::Any) const;

    int dfs(int start, int* order, Relation filter = Relation::Any) const;

private:
    bool isValid(int u) const { return u >= 0 && u < vertexCount_; }
    static bool matches(const Edge& edge, Relation filter);
    void appendNeighbour(int u, int v, Relation relation);
    void dfsVisit(int u, Relation filter, bool* visited, int* order, int& count) const;

    Edge** adjacency_;
    int vertexCount_;
    int edgeCount_ = 0;
};

#endif
