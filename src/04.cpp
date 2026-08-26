#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "aoccom.h"

using namespace std;

bool isOccupied(const vector<string>& grid, int row, int col) {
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

int countOccupiedNeighbors(const vector<string>& grid, int row, int col) {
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

bool isAccessibleRoll(const vector<string>& grid, int row, int col) {
    return isOccupied(grid, row, col) && countOccupiedNeighbors(grid, row, col) < 4;
}

int countAccessibleRollPositions(const vector<string>& grid) {
    int accessibleCount = 0;

    for (int r = 0; r < (int)(grid.size()); r++) {
        for (int c = 0; c < (int)(grid[0].length()); c++) {
            accessibleCount += isAccessibleRoll(grid, r, c);
        }
    }

    return accessibleCount;
}

// Replace accessible rolls (@) with a .
// Returns number of rolls removed
int rmAccessibleRolls(vector<string>& grid) {
    int rmCount = 0;
    for (int r = 0; r < (int)(grid.size()); r++) {
        for (int c = 0; c < (int)(grid[0].length()); c++) {
            if (isAccessibleRoll(grid, r, c)) {
                grid.at(r).at(c) = '.';
                rmCount++;
            }
        }
    }

    return rmCount;
}

int main() {
    ifstream inputFile;
    string line;
    vector<string> v;

    inputFile.open("input04.txt");

    while (getline(inputFile, line)) {
        v.push_back(line);
    }

    int accessibleRollCount = countAccessibleRollPositions(v);
    int rmBuf = rmAccessibleRolls(v);
    int totalRemovable = rmBuf;

    while (rmBuf > 0) {
        rmBuf = rmAccessibleRolls(v);
        totalRemovable += rmBuf;
    }

    cout << "Day 4" << endl;
    cout << "Task 1: " << accessibleRollCount << endl;
    cout << "Task 2: " << totalRemovable << endl;

    inputFile.close();
}