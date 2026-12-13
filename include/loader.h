#ifndef LOADER_H
#define LOADER_H

#include <istream>
#include <ostream>
#include <string>

#include "network.h"

// Reads the CSV files into a Network and reports every rejected line.
// Load records first, then edges. Each load returns the number of rejected lines.
class Loader {
public:
    Loader(Network& network, std::ostream& log) : network_(network), log_(log) {}

    int loadRecords(std::istream& in);  // id,name,interest,score
    int loadEdges(std::istream& in);    // source_id,target_id,relation

    // Strict non-negative integer parser used for every numeric field.
    static bool parseNumber(const std::string& text, int& value);

private:
    static std::string trim(const std::string& text);
    static bool splitFields(const std::string& line, std::string* fields, int expected);
    static bool isSkippable(const std::string& line);

    // Each returns an empty string on success, else the reason for rejection.
    std::string addRecordLine(const std::string& line);
    std::string addEdgeLine(const std::string& line);

    void report(const char* file, int line, const std::string& why);

    Network& network_;
    std::ostream& log_;
};

#endif
