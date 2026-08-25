#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "aoccom.h"

using namespace std;

bool isOccupied(vector<string> grid, int row, int col) {
    int width = grid.at(0).length();
    int height = grid.size();

    if (row < 0 || col >= width || col < 0 || row >= height) {
        return false;
    } 

    if (grid[row].at(col) == '@') {
        return true;
    }

    return false;
}

int countOccupiedNeighbors(vector<string> grid, int row, int col) {
    int occupiedSum = 0;

    occupiedSum += isOccupied(grid, row-1, col-1);
    occupiedSum += isOccupied(grid, row, col-1);
    occupiedSum += isOccupied(grid, row+1, col-1);

    occupiedSum += isOccupied(grid, row-1, col);
    occupiedSum += isOccupied(grid, row+1, col);

    occupiedSum += isOccupied(grid, row-1, col+1);
    occupiedSum += isOccupied(grid, row, col+1);
    occupiedSum += isOccupied(grid, row+1, col+1);

    return occupiedSum;
}

int countAccessibleRollPositions(vector<string> grid) {
    int accessibleCount = 0;

    for (int r = 0; r < (int)(grid.size()); r++) {
        for (int c = 0; c < (int)(grid[0].length()); c++) {
            if (isOccupied(grid, r, c) && countOccupiedNeighbors(grid, r, c) < 4) {
                accessibleCount += 1;
            }
        }
    }

    return accessibleCount;
}

int task1() {
    return -50 / 100;
}

int task2() {
    return aocc::signum(-5);
}

int main() {
    ifstream inputFile;
    string line;
    vector<string> v;

    inputFile.open("input04.txt");

    while (getline(inputFile, line)) {
        v.push_back(line);
    }

    /*vector<string> test = {
        "..@@.@@@@.",
        "@@@.@.@.@@",
        "@@@@@.@.@@",
        "@.@@@@..@.",
        "@@.@@@@.@@",
        ".@@@@@@@.@",
        ".@.@.@.@@@",
        "@.@@@.@@@@",
        ".@@@@@@@@.",
        "@.@.@@@.@."
    };
    cout << countOccupiedNeighbors(test, 1, 9) << endl;*/

    cout << "Day 4" << endl;
    cout << "Task 1: " << countAccessibleRollPositions(v) << endl;
    cout << "Task 2: " << task2() << endl;

    inputFile.close();
}