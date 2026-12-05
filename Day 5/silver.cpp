#include <bits/stdc++.h>
#include <cmath>
using namespace std;

int calculate(const string& command, int value) {

    // assume numbers in command are digits because all of them are
    if (command.length() == 3) {
        return value * 10 + (command[1] - '0');
    } else if (command == "[bksp]") {
        return value / 10;
    } else if (command.find('*') != string::npos) {
        return value * (command[2] - '0');
    } else if (command.find('/') != string::npos) {
        return value / (command[2] - '0');
    } else if (command.find("->") != string::npos) {
        string s = to_string(value);
        replace(s.begin(), s.end(), command[1], command[4]);
        return stoi(s);
    } else if (command == "[oct]") {
        int newVal = 0;
        for (int i = 0; value != 0; i++) {
            newVal += (value % 8) * pow(10, i);
            value /= 8;
        }
        return newVal;
    }

    return 0;
}

void generatePossibleVals(unordered_set<int>& possibleVals, const vector<string>& commands, int value, int buttonPresses) {
    // recursion

    possibleVals.insert(value);

    if (buttonPresses == 0) return;
    
    for (string command : commands) {
        generatePossibleVals(possibleVals, commands, calculate(command, value), buttonPresses - 1);
    }
}

int main() {
    freopen("day5.in", "r", stdin);

    string next;
    vector<string> commands;
    while (cin >> next)
        commands.push_back(next);
    
    unordered_set<int> possibleVals;
    // initial value 0, at most 3 button presses
    generatePossibleVals(possibleVals, commands, 0, 3);

    long long sum = 0;
    for (int a : possibleVals) {
        sum += a;
    }
    cout << "size: " << possibleVals.size() << endl;
    cout << "sum: " << sum << endl;
}