#include "hash_index.h"

HashIndex::HashIndex(int bucketCount)
    : buckets_(nullptr), bucketCount_(bucketCount > 0 ? bucketCount : 1) {
    buckets_ = new Entry*[bucketCount_]();  // () sets every bucket to nullptr
}

HashIndex::~HashIndex() {
    for (int i = 0; i < bucketCount_; ++i) {
        Entry* entry = buckets_[i];
        while (entry != nullptr) {
            Entry* next = entry->next;
            delete entry;
            entry = next;
        }
    }
    delete[] buckets_;
}

int HashIndex::bucketOf(int id) const {
    // Division method. The cast keeps the result non-negative for any input.
    return static_cast<int>(static_cast<unsigned int>(id) %
                            static_cast<unsigned int>(bucketCount_));
}

bool HashIndex::insert(Record* record) {
    if (find(record->id) != nullptr) {
        return false;
    }
    // Keep the load factor at or below 0.75 so chains stay short.
    if ((size_ + 1) * 4 > bucketCount_ * 3) {
        grow();
    }
    int bucket = bucketOf(record->id);
    buckets_[bucket] = new Entry{record, buckets_[bucket]};
    ++size_;
    return true;
}

Record* HashIndex::find(int id) const {
    for (Entry* entry = buckets_[bucketOf(id)]; entry != nullptr; entry = entry->next) {
        if (entry->record->id == id) {
            return entry->record;
        }
    }
    return nullptr;
}

// Doubles the table and relinks the existing entries (no new allocations per entry).
void HashIndex::grow() {
    int oldCount = bucketCount_;
    Entry** oldBuckets = buckets_;

    bucketCount_ = oldCount * 2 + 1;
    buckets_ = new Entry*[bucketCount_]();

    for (int i = 0; i < oldCount; ++i) {
        Entry* entry = oldBuckets[i];
        while (entry != nullptr) {
            Entry* next = entry->next;
            int bucket = bucketOf(entry->record->id);
            entry->next = buckets_[bucket];
            buckets_[bucket] = entry;
            entry = next;
        }
    }
    delete[] oldBuckets;
}

int HashIndex::chainLength(int bucket) const {
    if (bucket < 0 || bucket >= bucketCount_) {
        return 0;
    }
    int length = 0;
    for (Entry* entry = buckets_[bucket]; entry != nullptr; entry = entry->next) {
        ++length;
    }
    return length;
}

int HashIndex::longestChain() const {
    int longest = 0;
    for (int i = 0; i < bucketCount_; ++i) {
        int length = chainLength(i);
        if (length > longest) {
            longest = length;
        }
    }
    return longest;
}
