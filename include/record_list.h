#ifndef RECORD_LIST_H
#define RECORD_LIST_H

#include "record.h"

// Component 1: singly linked list that owns every record.
class RecordList {
public:
    struct Node {
        Record record;
        Node* next;
    };

    RecordList() = default;
    ~RecordList();
    RecordList(const RecordList&) = delete;
    RecordList& operator=(const RecordList&) = delete;

    // Appends a copy at the tail and returns the stored record. O(1).
    Record* append(const Record& record);

    // Linear search by ID, nullptr if absent. O(n).
    Record* find(int id) const;

    const Node* head() const { return head_; }
    int size() const { return size_; }

private:
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    int size_ = 0;
};

#endif
