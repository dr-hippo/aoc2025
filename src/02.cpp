#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <vector>
#include "aoccom.h"

using namespace std;

long long unsigned int task1(vector<pair<long long unsigned int, long long unsigned int>> ranges) {
    long long unsigned int invalidSum = 0;

    for (auto const &range : ranges) {
        for (long long unsigned int i = range.first; i <= range.second; i++) {
            string s = to_string(i);

            if (s.substr(0, s.length() / 2) == s.substr(s.length() / 2)) {
                invalidSum += i;
            }
        }
    }

    return invalidSum;
}

long long unsigned int task2(vector<pair<long long unsigned int, long long unsigned int>> ranges) {
    regex invalidIdPattern(R"((\d+?)\1+)");
    long long unsigned int invalidSum = 0;

    for (auto const &range : ranges) {
        for (long long unsigned int i = range.first; i <= range.second; i++) {
            string s = to_string(i);

            if (regex_match(s, invalidIdPattern)) {
                invalidSum += i;
            }
        }
    }
    return invalidSum;
}

int main() {
    ifstream inputFile;
    string line;
    vector<pair<long long unsigned int, long long unsigned int>> idRanges;

    inputFile.open("input02.txt");

    while (getline(inputFile, line)) {
        size_t pos = 0;
        while (pos <= line.size() - 1) {
            pos = line.find(",");
            string idRange = line.substr(0, pos);
            line.erase(0, pos + 1);

            size_t hyphenPos = idRange.find("-");
            auto rangePair = make_pair(stoull(idRange.substr(0, hyphenPos)), stoll(idRange.substr(hyphenPos+1)));
            idRanges.push_back(rangePair);
        }
    }

    cout << "Day 2" << endl;
    cout << "Task 1: " << task1(idRanges) << endl;
    cout << "Task 2: " << task2(idRanges) << endl;

    inputFile.close();
}