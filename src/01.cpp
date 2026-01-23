#include <fstream>
#include <iostream>
#include <string>
#include "aoccom.h"

using namespace std;

int main() {
    ifstream inputFile;
    string line;
    int dialState = 50;
    int zeroCount = 0;

    inputFile.open("input01.txt");

    while (getline(inputFile, line)) {
        bool isRightRotation = line.at(0) == 'R';  // True if to right, false if to left
        int magnitude = stoi(line.substr(1, line.size()));

        dialState += magnitude * (isRightRotation ? 1 : -1);
        dialState %= 100;
        if (dialState < 0) {
            dialState += 100;
        }

        zeroCount += dialState == 0;
    }

    cout << "Day 1" << endl;
    cout << "Task 1: " << zeroCount << endl;
    //cout << "Task 2: " << task2() << endl;

    inputFile.close();
}