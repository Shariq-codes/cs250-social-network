// The three relation types (Friend, Family, Colleague) and their colors.
#ifndef RELATION_H
#define RELATION_H

#include <string>

enum class Relation { Friend, Family, Colleague, Any };

class RelationInfo {
public:
    static const int COUNT = 3;

    static const char* name(Relation relation);
    static const char* colorName(Relation relation);
    static const char* ansiCode(Relation relation);

    static bool parse(const std::string& text, Relation& relation);
};

#endif
