// Timing comparison of hash lookup and linear scan at five dataset sizes.
#include <chrono>
#include <iomanip>
#include <iostream>

#include "hash_index.h"
#include "record_list.h"

namespace {

template <typename Lookup>
double timeLookups(int size, int lookups, Lookup lookup) {
    unsigned int state = 12345u;
    long long checksum = 0;
    auto begin = std::chrono::steady_clock::now();
    for (int i = 0; i < lookups; ++i) {
        state = state * 1103515245u + 12345u;
        int id = 1 + static_cast<int>((state >> 8) % static_cast<unsigned int>(size));
        checksum += lookup(id)->id;
    }
    auto end = std::chrono::steady_clock::now();
    volatile long long sink = checksum;
    (void)sink;
    return std::chrono::duration<double, std::nano>(end - begin).count() / lookups;
}

}

int main() {
    const int sizes[] = {1000, 5000, 10000, 50000, 100000};

    std::cout << std::setw(10) << "records" << std::setw(18) << "hash ns/lookup"
              << std::setw(18) << "scan ns/lookup" << '\n'
              << std::fixed << std::setprecision(1);

    for (int size : sizes) {
        RecordList list;
        HashIndex index;
        for (int id = 1; id <= size; ++id) {
            Record r;
            r.id = id;
            index.insert(list.append(r));
        }
        double hash = timeLookups(size, 1000000, [&](int id) { return index.find(id); });
        double scan = timeLookups(size, 2000, [&](int id) { return list.find(id); });
        std::cout << std::setw(10) << size << std::setw(18) << hash << std::setw(18)
                  << scan << '\n';
    }
    return 0;
}
