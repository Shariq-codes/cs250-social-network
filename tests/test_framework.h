// Small test harness; each tests/test_*.cpp file checks one part.
#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <string>

#include "record.h"

class TestRunner {
public:
    explicit TestRunner(const std::string& filter) : filter_(filter) {}

    bool startSuite(const std::string& name, const std::string& title);
    void run(const char* name, void (*test)());

    int summary() const;

    static void fail(const char* expression, const char* file, int line);
    static Record person(int id, int score);

private:
    static int checksFailed_;

    std::string filter_;
    int testsRun_ = 0;
    int testsFailed_ = 0;
};

#define CHECK(condition)                                   \
    do {                                                   \
        if (!(condition)) {                                \
            TestRunner::fail(#condition, __FILE__, __LINE__); \
        }                                                  \
    } while (false)

void runRecordListTests(TestRunner& runner);
void runHashIndexTests(TestRunner& runner);
void runGraphTests(TestRunner& runner);
void runRankingTests(TestRunner& runner);
void runRelationTests(TestRunner& runner);
void runLoaderTests(TestRunner& runner);
void runNetworkTests(TestRunner& runner);
void runEdgeCaseTests(TestRunner& runner);
void runIntegrationTests(TestRunner& runner);

#endif
