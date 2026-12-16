// Joins the three structures: one store, one hash index over it, one graph.
#ifndef NETWORK_H
#define NETWORK_H

#include "graph.h"
#include "hash_index.h"
#include "record_list.h"

class Network {
public:
    Network() = default;
    ~Network();
    Network(const Network&) = delete;
    Network& operator=(const Network&) = delete;

    bool addRecord(const Record& record);

    void resetGraph();

    const RecordList& records() const { return records_; }
    const HashIndex& index() const { return index_; }
    Graph* graph() { return graph_; }
    const Graph* graph() const { return graph_; }

    const Record* find(int id) const { return index_.find(id); }

private:
    RecordList records_;
    HashIndex index_;
    Graph* graph_ = nullptr;
};

#endif
