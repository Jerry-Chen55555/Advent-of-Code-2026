#include <bits/stdc++.h>
using namespace std;

int main() {
    freopen("day2.in", "r", stdin);
    // freopen("cow.out", "w", stdout);

    unordered_map<char, int> colors = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5},
    };

    int prev = 0;

    string in;
    cin >> in;

    int dist = 0;
    for (char c : in) {
        if (colors[c] > prev) {
            dist += colors[c] - prev;
        } else {
            dist += colors[c] - prev + 6;
        }
        prev = colors[c];
    }

    cout << dist << "\n";
}