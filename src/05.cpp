#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "aoccom.h"

using namespace std;

bool idInRange(long long id, const pair<long long, long long>& range) {
    return id >= range.first && id <= range.second;
}

// Count number of IDs in at least 1 range (inclusive)
int task1(const vector<pair<long long, long long>>& ranges, const vector<long long>& ids) {
    int freshIdCount = 0;
    for (auto id : ids) {
        bool isInRange = false;
        for (const auto& range : ranges) {
            isInRange |= idInRange(id, range);
        }
        freshIdCount += (int)isInRange;
    }

    return freshIdCount;
}

int task2() {
    return aocc::signum(-5);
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
            ranges.push_back(aocc::parseRange(line));
        } else {
            ids.push_back(stoll(line));
        }
    }

    cout << "Day 5" << endl;
    cout << "Task 1: " << task1(ranges, ids) << endl;
    cout << "Task 2: " << task2() << endl;

    inputFile.close();
}