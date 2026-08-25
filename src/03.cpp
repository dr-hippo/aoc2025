#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "aoccom.h"

using namespace std;

int maxJoltsTask1(vector<int> digits) {
    auto maxTensDigit_it = max_element(digits.begin(), digits.end() - 1); // Ignore last digit as there is no possible units digit after it
    int maxTensDigit = *maxTensDigit_it;
    int maxPossibleUnitsDigit = *max_element(maxTensDigit_it + 1, digits.end());
    return maxTensDigit * 10 + maxPossibleUnitsDigit;  
}

int task2() {
    return aocc::signum(-5);
}

int main() {
    ifstream inputFile;
    string line;

    inputFile.open("input03.txt");

    int maxJoltsSum = 0;
    while (getline(inputFile, line)) {
        vector<int> v;
        for (auto ch: line) {
            v.push_back((int)(ch - '0'));
        }

        maxJoltsSum += maxJoltsTask1(v);
    }

    cout << "Day 3" << endl;
    cout << "Task 1: " << maxJoltsSum << endl;
    cout << "Task 2: " << task2() << endl;

    inputFile.close();
}