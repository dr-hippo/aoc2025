#include <fstream>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>
#include "aoccom.h"

using namespace std;

void countSplitsRecursive(
    vector<string> field,
    size_t row,
    size_t col,
    unordered_set<string>& visitedSplitters, 
    unordered_set<string>& visitedPositions
) {
    // Return if out of bounds (or reached bottom)
    if (row >= field.size() || col < 0 || col >= field.at(0).size()) return;

    string posKey = to_string(row) + "," + to_string(col);

    // Return if key could not be inserted (i.e. position already visited)
    if (!visitedPositions.insert(posKey).second) return;

    if (field.at(row).at(col) == '^') {
        visitedSplitters.insert(posKey);
        countSplitsRecursive(field, row + 1, col - 1, visitedSplitters, visitedPositions);
        countSplitsRecursive(field, row + 1, col + 1, visitedSplitters, visitedPositions);
    } else {
        countSplitsRecursive(field, row + 1, col, visitedSplitters, visitedPositions);
    }
}

int task2() {
    return aocc::signum(-5);
}

int main() {
    ifstream inputFile;
    string line;

    inputFile.open("input07.txt");

    vector<string> field;
    unordered_set<string> visitedSplitters;
    unordered_set<string> visitedPositions;

    // First line containing S
    getline(inputFile, line);
    size_t startPos = line.find('S');

    // int splitCount = 0;

    // vector<bool> beams(line.size(), false);
    // beams.at(startPos) = true;
    // vector<bool> prevRowBeams = beams;

    while (getline(inputFile, line)) {
        // for (size_t i = 0; i < line.size(); i++) {
        //     // Task 1: split beam if splitter is hit
        //     if (line[i] == '^' && prevRowBeams[i] == true) {
        //         beams[i] = false;
        //         beams[i-1] = true;
        //         beams[i+1] = true;
        //         splitCount++;
        //     }
        // }

        // prevRowBeams = beams;

        field.push_back(line);
    }

    countSplitsRecursive(field, 0, startPos, visitedSplitters, visitedPositions);

    cout << "Day 7" << endl;
    cout << "Task 1: " << visitedSplitters.size() << endl;
    cout << "Task 2: " << task2() << endl;

    inputFile.close();
}