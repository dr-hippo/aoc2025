#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <vector>
#include "aoccom.h"

using namespace std;

long long sumInvalids(regex invalidPattern, const vector<pair<long long, long long>>& ranges) {
    long long invalidSum = 0;

    for (auto const &range : ranges) {
        for (long long i = range.first; i <= range.second; i++) {
            string s = to_string(i);

            if (regex_match(s, invalidPattern)) {
                invalidSum += i;
            }
        }
    }

    return invalidSum;
}

int main() {
    ifstream inputFile;
    string line;
    vector<pair<long long, long long>> idRanges;

    inputFile.open("input02.txt");

    while (getline(inputFile, line)) {
        size_t pos = 0;
        while (pos <= line.size() - 1) {
            pos = line.find(",");
            string idRange = line.substr(0, pos);
            line.erase(0, pos + 1);

            size_t hyphenPos = idRange.find("-");
            auto rangePair = make_pair(stoll(idRange.substr(0, hyphenPos)), stoll(idRange.substr(hyphenPos+1)));
            idRanges.push_back(rangePair);
        }
    }

    regex repeatsTwiceExactly(R"((\d+?)\1)");
    regex repeatsAnyCount(R"((\d+?)\1+)");

    cout << "Day 2" << endl;
    cout << "Task 1: " << sumInvalids(repeatsTwiceExactly, idRanges) << endl;
    cout << "Task 2: " << sumInvalids(repeatsAnyCount, idRanges) << endl;

    inputFile.close();
}