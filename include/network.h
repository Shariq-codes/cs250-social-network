#ifndef NETWORK_H
#define NETWORK_H

#include "graph.h"
#include "hash_index.h"
#include "record_list.h"

// Ties the components together: one store, one index over it, one graph.
class Network {
public:
    Network() = default;
    ~Network();
    Network(const Network&) = delete;
    Network& operator=(const Network&) = delete;

    // Adds a record to the store and the index. False if the ID already exists.
    // Discards the graph, so add all records before connecting them.
    bool addRecord(const Record& record);

    // Creates an empty graph sized to the current records.
    void resetGraph();

    const RecordList& records() const { return records_; }
    const HashIndex& index() const { return index_; }
    Graph* graph() { return graph_; }  // nullptr until resetGraph()
    const Graph* graph() const { return graph_; }

    const Record* find(int id) const { return index_.find(id); }

private:
    RecordList records_;
    HashIndex index_;
    Graph* graph_ = nullptr;
};

#endif
