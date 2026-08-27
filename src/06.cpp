#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "aoccom.h"

using namespace std;

long long task1(const vector<int>& operands, const vector<string>& operators) {
    long long solutionsSum = 0ll;

    for (size_t i = 0; i < operators.size(); i++) {
        long long problemSum = operators[i] == "+" ? 0ll : 1ll;
        for (size_t j = i; j < operands.size(); j += operators.size()) {
            if (operators[i] == "+") {
                problemSum += operands[j];
            } else {
                problemSum *= operands[j];
            }
        }
        solutionsSum += problemSum;
    }

    return solutionsSum;
}

int task2() {
    return aocc::signum(-5);
}

int main() {
    ifstream inputFile;
    stringstream lineStream;
    string line;

    vector<int> operands;
    vector<string> operators;

    inputFile.open("input06.txt");

    while (getline(inputFile, line)) {
        lineStream << line;
        string chunk;
        while (lineStream >> chunk) {
            if (isdigit(chunk[0])) operands.push_back(stoi(chunk));
            else operators.push_back(chunk);
        }

        lineStream.clear();
    }

    cout << "Day 6" << endl;
    cout << "Task 1: " << task1(operands, operators) << endl;
    cout << "Task 2: " << task2() << endl;

    inputFile.close();
}