#ifndef GRAPH_H
#define GRAPH_H

#include "relation.h"

// Component 3: undirected graph stored as adjacency lists.
// Each edge carries a Relation. Vertices are 0..n-1 and match Record::slot.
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

    // Rejects self-loops, a second edge between a pair, Any, and bad vertices.
    bool addEdge(int u, int v, Relation relation);

    int vertexCount() const { return vertexCount_; }
    int edgeCount() const { return edgeCount_; }
    int degree(int u) const;
    const Edge* neighbours(int u) const;       // first edge of u, or nullptr
    const Edge* findEdge(int u, int v) const;  // nullptr if not connected

    // Breadth-first search from start, following only edges that match filter.
    // order[i]  : i-th vertex visited          (array of vertexCount ints)
    // dist[v]   : hops from start, -1 if unreachable
    // parent[v] : previous vertex on a shortest path, -1 for none
    // Returns the number of vertices visited (including start).
    int bfs(int start, int* order, int* dist, int* parent,
            Relation filter = Relation::Any) const;

    // Depth-first search; fills order and returns the number visited.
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
