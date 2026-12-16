// Merge sort on an array of record pointers, so records are never copied.
#include "ranking.h"

Ranking::Ranking(const RecordList& list)
    : items_(new const Record*[list.size()]), size_(list.size()) {
    int i = 0;
    for (const RecordList::Node* node = list.head(); node != nullptr; node = node->next) {
        items_[i++] = &node->record;
    }

    const Record** buffer = new const Record*[size_];
    mergeSort(buffer, 0, size_);
    delete[] buffer;
}

Ranking::~Ranking() {
    delete[] items_;
}

bool Ranking::ranksBefore(const Record& a, const Record& b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    return a.id < b.id;
}

void Ranking::mergeSort(const Record** buffer, int low, int high) {
    if (high - low < 2) {
        return;
    }
    int mid = low + (high - low) / 2;
    mergeSort(buffer, low, mid);
    mergeSort(buffer, mid, high);
    merge(buffer, low, mid, high);
}

void Ranking::merge(const Record** buffer, int low, int mid, int high) {
    int left = low;
    int right = mid;
    for (int out = low; out < high; ++out) {
        bool takeRight =
            left >= mid || (right < high && ranksBefore(*items_[right], *items_[left]));
        buffer[out] = takeRight ? items_[right++] : items_[left++];
    }
    for (int i = low; i < high; ++i) {
        items_[i] = buffer[i];
    }
}
