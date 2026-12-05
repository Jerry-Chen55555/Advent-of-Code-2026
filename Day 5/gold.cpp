#include <bits/stdc++.h>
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

int calculateTruncate4(string command, int value) {
    int newVal = calculate(command, value);
    if (newVal >= 10000) {
        return value;
    } else {
        return newVal;
    }
}

void generatePossibleVals(bool (&possibleVals)[10000], const vector<string>& commands) {
    // bfs

    queue<int> q;
    q.push(0);

    while (!q.empty()) {
        int curr = q.front();
        q.pop();

        for (string command : commands) {
            int next = calculateTruncate4(command, curr);

            if (!possibleVals[next]) {
                possibleVals[next] = true;
                q.push(next);
            }
        }
    }
}

int main() {
    freopen("day5.in", "r", stdin);

    string next;
    vector<string> commands;
    while (cin >> next)
        commands.push_back(next);
    
    bool possibleVals[10000] = {};
    // initial value 0, at most 3 button presses
    generatePossibleVals(possibleVals, commands);

    long long sum = 0;
    int size = 0;
    for (int i = 0; i < 10000; i++) {
        if (possibleVals[i]) {
            sum += i;
            size++;
        }
    }
        
    cout << "size: " << size << endl;
    cout << "sum: " << sum << endl;
}