// Reads the CSV files into the network and reports every rejected line.
#ifndef LOADER_H
#define LOADER_H

#include <istream>
#include <ostream>
#include <string>

#include "network.h"

class Loader {
public:
    Loader(Network& network, std::ostream& log) : network_(network), log_(log) {}

    int loadRecords(std::istream& in);
    int loadEdges(std::istream& in);

    static bool parseNumber(const std::string& text, int& value);

private:
    static std::string trim(const std::string& text);
    static bool splitFields(const std::string& line, std::string* fields, int expected);
    static bool isSkippable(const std::string& line);

    std::string addRecordLine(const std::string& line);
    std::string addEdgeLine(const std::string& line);

    void report(const char* file, int line, const std::string& why);

    Network& network_;
    std::ostream& log_;
};

#endif
