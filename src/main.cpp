#include <fstream>
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#include "console_menu.h"
#include "loader.h"

namespace {

// True when output is a real terminal that can show ANSI colors.
bool enableColor() {
#ifdef _WIN32
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    return GetConsoleMode(console, &mode) &&
           SetConsoleMode(console, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#else
    return isatty(STDOUT_FILENO) != 0;
#endif
}

}  // namespace

int main(int argc, char* argv[]) {
    std::string recordsPath = argc > 1 ? argv[1] : "data/records.csv";
    std::string edgesPath = argc > 2 ? argv[2] : "data/edges.csv";

    std::ifstream records(recordsPath);
    std::ifstream edges(edgesPath);
    if (!records || !edges) {
        std::cerr << "Cannot open " << (!records ? recordsPath : edgesPath) << '\n';
        return 1;
    }

    Network network;
    Loader loader(network, std::cout);
    int rejected = loader.loadRecords(records);
    rejected += loader.loadEdges(edges);
    std::cout << "  Loaded " << network.records().size() << " people and "
              << network.graph()->edgeCount() << " connections; " << rejected
              << " line(s) rejected.\n";

    ConsoleMenu(network, std::cin, std::cout, enableColor()).run();
    return 0;
}
