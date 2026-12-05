#include <bits/stdc++.h>
using namespace std;

bool checkInstructions(string s, int len) {
    string reg = "";
    for (int i = 0; i < s.size(); i++) reg += '?';
    for (int i = 0; i < s.size(); i++) {
        if (s[i] != '?') {
            if (reg[i % len] == '?') {
                reg[i % len] = s[i];
            } else {
                if (reg[i % len] != s[i]) {
                    return false;
                }
            }
        }
    }
    
    return true;
}

int main() {
    freopen("day4.in", "r", stdin);

    int minInstructions = 0;
    string next;
    string full;
    while (getline(cin, next)) {
        full += next;
    }

    for (int i = 1; i <= full.size(); i++) {
        if (checkInstructions(full, i)) {
            minInstructions += i;
            break;
        }
    }

    cout << minInstructions << endl;
}