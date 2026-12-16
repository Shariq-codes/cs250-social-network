// Shared record type: one person with an id, name, interest and activity score.
#ifndef RECORD_H
#define RECORD_H

#include <string>

struct Record {
    int id = 0;
    std::string name;
    std::string interest;
    int score = 0;
    int slot = -1;
};

#endif
