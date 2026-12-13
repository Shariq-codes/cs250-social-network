#include "graph.h"

Graph::Graph(int vertexCount)
    : adjacency_(nullptr), vertexCount_(vertexCount > 0 ? vertexCount : 0) {
    adjacency_ = new Edge*[vertexCount_]();
}

Graph::~Graph() {
    for (int u = 0; u < vertexCount_; ++u) {
        Edge* edge = adjacency_[u];
        while (edge != nullptr) {
            Edge* next = edge->next;
            delete edge;
            edge = next;
        }
    }
    delete[] adjacency_;
}

const Graph::Edge* Graph::neighbours(int u) const {
    return isValid(u) ? adjacency_[u] : nullptr;
}

const Graph::Edge* Graph::findEdge(int u, int v) const {
    for (const Edge* edge = neighbours(u); edge != nullptr; edge = edge->next) {
        if (edge->to == v) {
            return edge;
        }
    }
    return nullptr;
}

bool Graph::matches(const Edge& edge, Relation filter) {
    return filter == Relation::Any || edge.relation == filter;
}

// Appends at the tail so neighbours keep the order of the edges file.
void Graph::appendNeighbour(int u, int v, Relation relation) {
    Edge** link = &adjacency_[u];
    while (*link != nullptr) {
        link = &(*link)->next;
    }
    *link = new Edge{v, relation, nullptr};
}

bool Graph::addEdge(int u, int v, Relation relation) {
    if (!isValid(u) || !isValid(v) || u == v || relation == Relation::Any ||
        findEdge(u, v) != nullptr) {
        return false;
    }
    appendNeighbour(u, v, relation);
    appendNeighbour(v, u, relation);  // undirected: store both directions
    ++edgeCount_;
    return true;
}

int Graph::degree(int u) const {
    int count = 0;
    for (const Edge* edge = neighbours(u); edge != nullptr; edge = edge->next) {
        ++count;
    }
    return count;
}

int Graph::bfs(int start, int* order, int* dist, int* parent, Relation filter) const {
    if (!isValid(start)) {
        return 0;
    }
    for (int v = 0; v < vertexCount_; ++v) {
        dist[v] = -1;  // -1 doubles as "not visited"
        parent[v] = -1;
    }

    // order[] is also the queue: each vertex enters once, so it never overflows.
    int front = 0;
    int back = 0;
    order[back++] = start;
    dist[start] = 0;

    while (front < back) {
        int u = order[front++];
        for (Edge* edge = adjacency_[u]; edge != nullptr; edge = edge->next) {
            int v = edge->to;
            if (matches(*edge, filter) && dist[v] == -1) {
                dist[v] = dist[u] + 1;
                parent[v] = u;
                order[back++] = v;
            }
        }
    }
    return back;
}

int Graph::dfs(int start, int* order, Relation filter) const {
    if (!isValid(start)) {
        return 0;
    }
    bool* visited = new bool[vertexCount_]();
    int count = 0;
    dfsVisit(start, filter, visited, order, count);
    delete[] visited;
    return count;
}

void Graph::dfsVisit(int u, Relation filter, bool* visited, int* order, int& count) const {
    visited[u] = true;
    order[count++] = u;
    for (Edge* edge = adjacency_[u]; edge != nullptr; edge = edge->next) {
        if (matches(*edge, filter) && !visited[edge->to]) {
            dfsVisit(edge->to, filter, visited, order, count);
        }
    }
}
