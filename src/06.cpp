#include <assert.h>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>
#include "aoccom.h"

using namespace std;

long long reduceByOperator(const vector<int>& operands, const char& _operator) {
    switch (_operator) {
        case '+':
            return reduce(operands.begin(), operands.end(), 0ll, plus<long long>());
        case '*':
            return reduce(operands.begin(), operands.end(), 1ll, multiplies<long long>());
        default:
            exit(1);
    }
}

long long task1(const vector<vector<int>>& problems, const vector<char>& operators) {
    long long solutionsSum = 0;

    for (size_t i = 0; i < problems.size(); i++) {
        solutionsSum += reduceByOperator(problems.at(i), operators.at(i));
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

                solutionsSum += reduceByOperator(currentOperands, currentChar);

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

    vector<vector<int>> operands;
    vector<char> operators;

    inputFile.open("input06.txt");

    while (getline(inputFile, line)) {
        lineStream << line;
        string chunk;
        size_t chunkIndex = 0;
        while (lineStream >> chunk) {
            if (isdigit(chunk[0])) {
                // If the inner vector for the problem operands doesn't exist, create it
                if (chunkIndex >= operands.size()) {
                    operands.push_back(vector<int>());
                }
                operands.at(chunkIndex).push_back(stoi(chunk));
                chunkIndex++;
            }
            else operators.push_back(chunk.at(0));
        }

        lineStream.clear();

        lines.push_back(line);
    }

    cout << "Day 6" << endl;
    cout << "Task 1: " << task1(operands, operators) << endl;
    cout << "Task 2: " << task2(lines) << endl;

    inputFile.close();
}