#include "loader.h"

std::string Loader::trim(const std::string& text) {
    const char* blanks = " \t\r\n";
    std::size_t first = text.find_first_not_of(blanks);
    if (first == std::string::npos) {
        return "";
    }
    std::size_t last = text.find_last_not_of(blanks);
    return text.substr(first, last - first + 1);
}

// Splits a comma separated line into exactly `expected` trimmed, non-empty fields.
bool Loader::splitFields(const std::string& line, std::string* fields, int expected) {
    std::size_t start = 0;
    for (int i = 0; i < expected; ++i) {
        std::size_t comma = line.find(',', start);
        bool isLast = (i == expected - 1);
        if (isLast != (comma == std::string::npos)) {
            return false;  // too few or too many fields
        }
        std::size_t length = isLast ? std::string::npos : comma - start;
        fields[i] = trim(line.substr(start, length));
        if (fields[i].empty()) {
            return false;
        }
        start = comma + 1;
    }
    return true;
}

// Blank lines and lines starting with '#' carry no data.
bool Loader::isSkippable(const std::string& line) {
    std::string text = trim(line);
    return text.empty() || text[0] == '#';
}

bool Loader::parseNumber(const std::string& text, int& value) {
    if (text.empty() || text.size() > 9) {  // 9 digits always fit in an int
        return false;
    }
    int result = 0;
    for (char c : text) {
        if (c < '0' || c > '9') {
            return false;
        }
        result = result * 10 + (c - '0');
    }
    value = result;
    return true;
}

void Loader::report(const char* file, int line, const std::string& why) {
    log_ << "  [rejected] " << file << " line " << line << ": " << why << '\n';
}

std::string Loader::addRecordLine(const std::string& line) {
    std::string fields[4];
    Record record;
    if (!splitFields(line, fields, 4) || !parseNumber(fields[0], record.id) ||
        record.id == 0 || !parseNumber(fields[3], record.score) || record.score > 100) {
        return "malformed record";
    }
    record.name = fields[1];
    record.interest = fields[2];

    return network_.addRecord(record) ? "" : "duplicate ID " + fields[0];
}

std::string Loader::addEdgeLine(const std::string& line) {
    std::string fields[3];
    int source = 0;
    int target = 0;
    if (!splitFields(line, fields, 3) || !parseNumber(fields[0], source) ||
        !parseNumber(fields[1], target)) {
        return "malformed edge";
    }
    Relation relation = Relation::Any;
    if (!RelationInfo::parse(fields[2], relation)) {
        return "unknown relation " + fields[2];
    }
    const Record* a = network_.find(source);
    const Record* b = network_.find(target);
    if (a == nullptr || b == nullptr) {
        return "unknown ID " + std::to_string(a == nullptr ? source : target);
    }
    if (a == b) {
        return "self-loop on ID " + fields[0];
    }
    if (!network_.graph()->addEdge(a->slot, b->slot, relation)) {
        return "repeated edge " + fields[0] + "-" + fields[1];
    }
    return "";
}

int Loader::loadRecords(std::istream& in) {
    std::string line;
    int lineNumber = 0;
    int rejected = 0;
    while (std::getline(in, line)) {
        ++lineNumber;
        if (isSkippable(line)) {
            continue;
        }
        std::string why = addRecordLine(line);
        if (!why.empty()) {
            report("records", lineNumber, why);
            ++rejected;
        }
    }
    return rejected;
}

int Loader::loadEdges(std::istream& in) {
    network_.resetGraph();

    std::string line;
    int lineNumber = 0;
    int rejected = 0;
    while (std::getline(in, line)) {
        ++lineNumber;
        if (isSkippable(line)) {
            continue;
        }
        std::string why = addEdgeLine(line);
        if (!why.empty()) {
            report("edges", lineNumber, why);
            ++rejected;
        }
    }
    return rejected;
}
