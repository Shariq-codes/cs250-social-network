// Runs all test suites, or one by name, for example: tests graph
#include "test_framework.h"

int main(int argc, char* argv[]) {
    TestRunner runner(argc > 1 ? argv[1] : "");
    runRecordListTests(runner);
    runHashIndexTests(runner);
    runGraphTests(runner);
    runRankingTests(runner);
    runRelationTests(runner);
    runLoaderTests(runner);
    runNetworkTests(runner);
    runEdgeCaseTests(runner);
    runIntegrationTests(runner);
    return runner.summary();
}
