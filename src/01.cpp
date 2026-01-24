#include <fstream>
#include <iostream>
#include <string>
#include "aoccom.h"

using namespace std;

int main() {
    ifstream inputFile;
    string line;
    char lastDirection = 'R';
    int dialState = 50;
    int turnEndZeroCount = 0;
    int zeroCount = 0;

    inputFile.open("input01.txt");

    while (getline(inputFile, line)) {
        char direction = line.at(0);
        int magnitude = stoi(line.substr(1, line.size()));

        // Flip dial
        if (direction != lastDirection) {
            dialState = (100 - dialState)  // 70 -> 30, 10 -> 90
                % 100;  // ... but 0 -> 0
            lastDirection = direction;
        }
        
        dialState += magnitude;
        zeroCount += dialState / 100;
        dialState %= 100;

        turnEndZeroCount += dialState == 0;
    }

    cout << "Day 1" << endl;
    cout << "Task 1: " << turnEndZeroCount << endl;
    cout << "Task 2: " << zeroCount << endl;

    inputFile.close();
}