// Unit tests for the hash index.
#include "hash_index.h"
#include "record_list.h"
#include "test_framework.h"

static void findsInsertedRecord() {
    Record a = TestRunner::person(42, 5);
    HashIndex index;
    CHECK(index.insert(&a));
    CHECK(index.find(42) == &a);
}

static void survivesGrowth() {
    RecordList list;
    HashIndex index(3);
    for (int id = 1; id <= 100; ++id) {
        CHECK(index.insert(list.append(TestRunner::person(id, 0))));
    }
    CHECK(index.size() == 100);
    CHECK(index.bucketCount() > 100);
    for (int id = 1; id <= 100; ++id) {
        CHECK(index.find(id) != nullptr && index.find(id)->id == id);
    }
}

static void bucketsUseModulo() {
    HashIndex index(11);
    CHECK(index.bucketOf(5) == 5);
    CHECK(index.bucketOf(16) == 5);
    CHECK(index.chainLength(5) == 0);
}

void runHashIndexTests(TestRunner& runner) {
    if (!runner.startSuite("hash", "Component 2 - hash index")) {
        return;
    }
    runner.run("finds inserted record", findsInsertedRecord);
    runner.run("survives growth to 100 records", survivesGrowth);
    runner.run("bucket is id mod bucket count", bucketsUseModulo);
}
