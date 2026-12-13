#include "test_framework.h"

#include <cstdlib>
#include <iostream>
#include <new>

// ---- leak check ------------------------------------------------------------
// AddressSanitizer/LeakSanitizer do this on Linux. MinGW has neither, so when
// ASan is off we count live heap blocks ourselves.
static long liveBlocks = 0;

#ifndef __SANITIZE_ADDRESS__
void* operator new(std::size_t size) {
    void* block = std::malloc(size ? size : 1);
    if (block == nullptr) {
        throw std::bad_alloc();
    }
    ++liveBlocks;
    return block;
}
void* operator new[](std::size_t size) { return operator new(size); }
void operator delete(void* block) noexcept {
    if (block != nullptr) {
        --liveBlocks;
        std::free(block);
    }
}
void operator delete[](void* block) noexcept { operator delete(block); }
void operator delete(void* block, std::size_t) noexcept { operator delete(block); }
void operator delete[](void* block, std::size_t) noexcept { operator delete(block); }
#endif

// ---- TestRunner -------------------------------------------------------------
int TestRunner::checksFailed_ = 0;

bool TestRunner::startSuite(const std::string& name, const std::string& title) {
    if (!filter_.empty() && filter_ != name) {
        return false;
    }
    std::cout << '\n' << title << '\n';
    return true;
}

void TestRunner::run(const char* name, void (*test)()) {
    int failedBefore = checksFailed_;
    long blocksBefore = liveBlocks;
    test();
    if (liveBlocks != blocksBefore) {
        ++checksFailed_;
        std::cout << "      memory leak: " << liveBlocks - blocksBefore << " block(s)\n";
    }
    bool passed = checksFailed_ == failedBefore;
    ++testsRun_;
    testsFailed_ += passed ? 0 : 1;
    std::cout << (passed ? "  PASS  " : "  FAIL  ") << name << '\n';
}

int TestRunner::summary() const {
    std::cout << "\n  " << testsRun_ - testsFailed_ << " of " << testsRun_
              << " tests passed\n";
    return (testsRun_ > 0 && testsFailed_ == 0) ? 0 : 1;
}

void TestRunner::fail(const char* expression, const char* file, int line) {
    ++checksFailed_;
    std::cout << "      failed at " << file << ":" << line << ": " << expression << '\n';
}

Record TestRunner::person(int id, int score) {
    Record r;
    r.id = id;
    r.name = "P" + std::to_string(id);
    r.interest = "Test";
    r.score = score;
    return r;
}
