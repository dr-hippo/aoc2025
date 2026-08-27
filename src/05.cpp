#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "aoccom.h"

using namespace std;

bool numInRange(long long num, const pair<long long, long long>& range) {
    return num >= range.first && num <= range.second;
}

// Count number of IDs in at least 1 range (inclusive)
int task1(const vector<pair<long long, long long>>& ranges, const vector<long long>& ids) {
    int freshIdCount = 0;
    for (auto id : ids) {
        bool isInRange = false;
        for (const auto& range : ranges) {
            isInRange |= numInRange(id, range);
        }
        freshIdCount += (int)isInRange;
    }

    return freshIdCount;
}

// Add `newRange` to list of ranges, making sure there are no overlapping ranges
void smartAdd(vector<pair<long long, long long>>& ranges, pair<long long, long long> newRange) {
    pair<long long, long long>* rangeContainingNewRangeMin = nullptr;
    pair<long long, long long>* rangeContainingNewRangeMax = nullptr;

    for (auto& range : ranges) {
        // Set range entirely contained within newRange to (-1, -1) so it's not counted later
        if (numInRange(range.first, newRange) && numInRange(range.second, newRange)) {
            range = make_pair<long long, long long>(-1ll, -1ll);
        }

        if (numInRange(newRange.first, range)) {
            rangeContainingNewRangeMin = &range;

            // No-op if newRange is fully contained within an existing range
            if (numInRange(newRange.second, range)) return;
        }

        if (numInRange(newRange.second, range)) {
            rangeContainingNewRangeMax = &range;

            // No-op if newRange is fully contained within an existing range
            if (numInRange(newRange.first, range)) return;
        }
    }

    if (rangeContainingNewRangeMin != nullptr) {
        // Expand new range to encompass all of the range overlapping its minimum, and invalidate the latter
        newRange.first = rangeContainingNewRangeMin->first;
        *rangeContainingNewRangeMin = make_pair<long long, long long>(-1ll, -1ll);
    }

    if (rangeContainingNewRangeMax != nullptr) {
        // Expand new range to encompass all of the range overlapping its maximum, and invalidate the latter
        newRange.second = rangeContainingNewRangeMax->second;
        *rangeContainingNewRangeMax = make_pair<long long, long long>(-1ll, -1ll);
    }

    ranges.push_back(newRange);
}

// Sum lengths of ranges
long long task2(const vector<pair<long long, long long>>& ranges) {
    long long freshIdTotal = 0;
    for (const auto& range : ranges) {
        if (range.first >= 0 && range.second >= 0) {
            freshIdTotal += (range.second - range.first + 1);
        }
    }

    return freshIdTotal;
}

int main() {
    ifstream inputFile;
    string line;
    vector<pair<long long, long long>> ranges;
    vector<long long> ids;

    inputFile.open("input05.txt");
    
    bool readingRanges = true;
    while (getline(inputFile, line)) {
        if (line == ""){
            readingRanges = false;
            continue;
        }
        
        if (readingRanges) {
            smartAdd(ranges, aocc::parseRange(line));
        } else {
            ids.push_back(stoll(line));
        }
    }

    cout << "Day 5" << endl;
    cout << "Task 1: " << task1(ranges, ids) << endl;
    cout << "Task 2: " << task2(ranges) << endl;

    inputFile.close();
}