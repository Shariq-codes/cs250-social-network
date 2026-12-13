#ifndef RELATION_H
#define RELATION_H

#include <string>

// The kind of link between two people. Any is only used to filter searches.
enum class Relation { Friend, Family, Colleague, Any };

// Metadata of each relation: its name, its color and how to read it from a file.
class RelationInfo {
public:
    static const int COUNT = 3;  // Friend, Family, Colleague

    static const char* name(Relation relation);
    static const char* colorName(Relation relation);
    static const char* ansiCode(Relation relation);

    // Reads "friend", "family" or "colleague" (any letter case).
    static bool parse(const std::string& text, Relation& relation);
};

#endif
