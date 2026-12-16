// Unit tests for the linked list.
#include "record_list.h"
#include "test_framework.h"

static void appendKeepsOrder() {
    RecordList list;
    list.append(TestRunner::person(7, 10));
    list.append(TestRunner::person(3, 20));
    CHECK(list.size() == 2);
    CHECK(list.head()->record.id == 7);
    CHECK(list.head()->next->record.id == 3);
}

static void appendAssignsSlots() {
    RecordList list;
    CHECK(list.append(TestRunner::person(50, 1))->slot == 0);
    CHECK(list.append(TestRunner::person(40, 1))->slot == 1);
}

static void linearFind() {
    RecordList list;
    list.append(TestRunner::person(1, 11));
    list.append(TestRunner::person(2, 22));
    CHECK(list.find(2) != nullptr && list.find(2)->score == 22);
    CHECK(list.find(9) == nullptr);
}

void runRecordListTests(TestRunner& runner) {
    if (!runner.startSuite("list", "Component 1 - linked list")) {
        return;
    }
    runner.run("append keeps order", appendKeepsOrder);
    runner.run("append assigns slots", appendAssignsSlots);
    runner.run("linear find", linearFind);
}
