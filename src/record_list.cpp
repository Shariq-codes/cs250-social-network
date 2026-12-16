// Linked list: O(1) append using a tail pointer, O(n) search by ID.
#include "record_list.h"

RecordList::~RecordList() {
    while (head_ != nullptr) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
}

Record* RecordList::append(const Record& record) {
    Node* node = new Node{record, nullptr};
    node->record.slot = size_;

    if (tail_ == nullptr) {
        head_ = node;
    } else {
        tail_->next = node;
    }
    tail_ = node;
    ++size_;
    return &node->record;
}

Record* RecordList::find(int id) const {
    for (Node* node = head_; node != nullptr; node = node->next) {
        if (node->record.id == id) {
            return &node->record;
        }
    }
    return nullptr;
}
