#include <algorithm>
#include <fstream>
#include <iostream>
#include <cmath>
#include <string>
#include <vector>
#include "aoccom.h"

using namespace std;

// Calculates the maximum value obtainable by selecting `digitCount` digits from `digits` then concatenating without rearrangement
long long maxJolts(const vector<int>& digits, int digitCount) {
    long long jolts = 0;
    auto buffer_it = digits.begin() - 1;  // Iterator to previous selected digit
    // Get the max value each digit could take, limiting search window to the digits that would leave enough places for the remaining place values (and after any previous chosen digits)
    for (int i = digitCount - 1; i >= 0; i--) {
        auto maxDigitValue_it = max_element(buffer_it + 1, digits.end() - i);
        buffer_it = maxDigitValue_it;
        jolts += *maxDigitValue_it * pow(10, i);
    }

    return jolts;
}

int main() {
    ifstream inputFile;
    string line;

    inputFile.open("input03.txt");

    int maxJoltsSumTask1 = 0;
    long long maxJoltsSumTask2 = 0;
    while (getline(inputFile, line)) {
        vector<int> v;
        for (auto ch: line) {
            v.push_back((int)(ch - '0'));
        }

        maxJoltsSumTask1 += maxJolts(v, 2);
        maxJoltsSumTask2 += maxJolts(v, 12);
    }

    cout << "Day 3" << endl;
    cout << "Task 1: " << maxJoltsSumTask1 << endl;
    cout << "Task 2: " << maxJoltsSumTask2 << endl;

    inputFile.close();
}