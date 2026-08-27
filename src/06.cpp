#include <assert.h>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>
#include "aoccom.h"

using namespace std;

long long task1(const vector<int>& operands, const vector<string>& operators) {
    long long solutionsSum = 0;

    for (size_t i = 0; i < operators.size(); i++) {
        long long problemSum = operators[i] == "+" ? 0 : 1;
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

long long task2(const vector<string>& lines) {\
    long long solutionsSum = 0;
    vector<int> currentOperands;
    string currentToken = "";

    for (int col = lines.at(0).size() - 1; col >= 0; col--) {
        for (size_t row = 0; row < lines.size(); row++) {
            char currentChar = lines.at(row).at(col);

            if (currentChar == ' ') continue;

            if (isdigit(currentChar)) {
                currentToken.push_back(currentChar);
            } else {  // Reached the operator
                currentOperands.push_back(stoi(currentToken));
                currentToken.clear();

                if (currentChar == '*') {
                    solutionsSum += reduce(currentOperands.begin(), currentOperands.end(), 1ll, multiplies<long long>());
                } else if (currentChar == '+') {
                    solutionsSum += reduce(currentOperands.begin(), currentOperands.end(), 0ll, plus<long long>());
                } else {
                    cout << "!" << currentChar << endl;
                }

                currentOperands.clear();
                col--;  // Skip empty column to the left of the operator
            } 
        } 

        if (!currentToken.empty()) currentOperands.push_back(stoi(currentToken));
        currentToken.clear();
    }
    return solutionsSum;
}

int main() {
    ifstream inputFile;
    stringstream lineStream;
    string line;
    vector<string> lines;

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

        lines.push_back(line);
    }

    cout << "Day 6" << endl;
    cout << "Task 1: " << task1(operands, operators) << endl;
    cout << "Task 2: " << task2(lines) << endl;

    inputFile.close();
}