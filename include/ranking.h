// Component 4: merge-sort ranking by score (ties by ID) over the shared store.
#ifndef RANKING_H
#define RANKING_H

#include "record.h"
#include "record_list.h"

class Ranking {
public:
    explicit Ranking(const RecordList& list);
    ~Ranking();
    Ranking(const Ranking&) = delete;
    Ranking& operator=(const Ranking&) = delete;

    int size() const { return size_; }

    const Record& at(int position) const { return *items_[position]; }

    static bool ranksBefore(const Record& a, const Record& b);

private:
    void mergeSort(const Record** buffer, int low, int high);
    void merge(const Record** buffer, int low, int mid, int high);

    const Record** items_;
    int size_;
};

#endif
