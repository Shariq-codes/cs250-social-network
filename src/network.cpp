// Adding a record updates store and index, and discards the now outdated graph.
#include "network.h"

Network::~Network() {
    delete graph_;
}

bool Network::addRecord(const Record& record) {
    if (index_.find(record.id) != nullptr) {
        return false;
    }
    index_.insert(records_.append(record));
    delete graph_;
    graph_ = nullptr;
    return true;
}

void Network::resetGraph() {
    delete graph_;
    graph_ = new Graph(records_.size());
}
