#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "aoccom.h"

using namespace std;

int task2() {
    return aocc::signum(-5);
}

int main() {
    ifstream inputFile;
    string line;

    inputFile.open("input07.txt");

    // First line containing S
    getline(inputFile, line);

    size_t startPos = line.find('S');
    int splitCount = 0;

    vector<bool> beams(line.size(), false);
    beams.at(startPos) = true;
    vector<bool> prevRowBeams = beams;

    while (getline(inputFile, line)) {
        for (size_t i = 0; i < line.size(); i++) {
            // Task 1: split beam if splitter is hit
            if (line[i] == '^' && prevRowBeams[i] == true) {
                beams[i] = false;
                beams[i-1] = true;
                beams[i+1] = true;
                splitCount++;
            }
        }

        prevRowBeams = beams;
    }

    cout << "Day 7" << endl;
    cout << "Task 1: " << splitCount << endl;
    cout << "Task 2: " << task2() << endl;

    inputFile.close();
}