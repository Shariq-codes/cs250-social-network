#ifndef RANKING_H
#define RANKING_H

#include "record.h"
#include "record_list.h"

// Component 4 (track B): merge-sort ranking report.
// Holds pointers into the store in ranked order; records are not copied.
class Ranking {
public:
    explicit Ranking(const RecordList& list);
    ~Ranking();
    Ranking(const Ranking&) = delete;
    Ranking& operator=(const Ranking&) = delete;

    int size() const { return size_; }

    // position 0 is the top; position must be in 0..size()-1.
    const Record& at(int position) const { return *items_[position]; }

    // Higher score first; equal scores are ordered by smaller ID.
    static bool ranksBefore(const Record& a, const Record& b);

private:
    void mergeSort(const Record** buffer, int low, int high);
    void merge(const Record** buffer, int low, int mid, int high);

    const Record** items_;
    int size_;
};

#endif
