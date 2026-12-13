#ifndef RECORD_H
#define RECORD_H

#include <string>

// The shared record type: one person in the social network.
struct Record {
    int id = 0;            // unique, positive
    std::string name;      // label
    std::string interest;  // domain field: main interest
    int score = 0;         // domain field: activity score, 0..100
    int slot = -1;         // position in the store (0, 1, 2 ...), set by RecordList
};

#endif
