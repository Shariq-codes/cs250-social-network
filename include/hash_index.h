#ifndef HASH_INDEX_H
#define HASH_INDEX_H

#include "record.h"

// Component 2: hash table with separate chaining.
// It is an index: it points at records owned by RecordList and never copies them.
class HashIndex {
public:
    explicit HashIndex(int bucketCount = 11);
    ~HashIndex();
    HashIndex(const HashIndex&) = delete;
    HashIndex& operator=(const HashIndex&) = delete;

    // Returns false (and changes nothing) if the ID is already indexed.
    bool insert(Record* record);

    // nullptr if the ID is not indexed.
    Record* find(int id) const;

    int size() const { return size_; }
    int bucketCount() const { return bucketCount_; }
    int bucketOf(int id) const;
    int chainLength(int bucket) const;
    int longestChain() const;

private:
    struct Entry {
        Record* record;
        Entry* next;
    };

    void grow();

    Entry** buckets_;
    int bucketCount_;
    int size_ = 0;
};

#endif
