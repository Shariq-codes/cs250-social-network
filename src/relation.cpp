#include "relation.h"

#include <cctype>

namespace {

struct Metadata {
    const char* name;
    const char* color;
    const char* ansi;
};

// Same order as the enum. To recolor a relation, change it here only.
const Metadata TABLE[] = {
    {"Friend", "Green", "\033[32m"},
    {"Family", "Red", "\033[31m"},
    {"Colleague", "Blue", "\033[94m"},
    {"Any", "None", ""},
};

}  // namespace

const char* RelationInfo::name(Relation relation) {
    return TABLE[static_cast<int>(relation)].name;
}

const char* RelationInfo::colorName(Relation relation) {
    return TABLE[static_cast<int>(relation)].color;
}

const char* RelationInfo::ansiCode(Relation relation) {
    return TABLE[static_cast<int>(relation)].ansi;
}

bool RelationInfo::parse(const std::string& text, Relation& relation) {
    std::string lower;
    for (char c : text) {
        lower += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    if (lower == "friend") {
        relation = Relation::Friend;
    } else if (lower == "family") {
        relation = Relation::Family;
    } else if (lower == "colleague") {
        relation = Relation::Colleague;
    } else {
        return false;
    }
    return true;
}
