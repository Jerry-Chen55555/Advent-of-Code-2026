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

    string in;
    cin >> in;

    unordered_map<char, int> colorFreq = {
        {'r', 0},
        {'v', 0},
        {'b', 0},
        {'g', 0},
        {'y', 0},
        {'o', 0},
    };
    vector<char> sortOrder = {'r', 'v', 'b', 'g', 'y', 'o'};
    
    for (char c : in) {
        ++colorFreq[c];
    }

    for (const auto& [c, freq] : colorFreq) {
        cout << c << ":" << freq << "\n";
    }


    int dist = 0;
    int prev = 0;
    for (char c : sortOrder) {
        int freq = colorFreq[c];
        if (freq == 0) continue;

        dist += (freq - 1) * 6;

        if (colors[c] > prev) {
            dist += colors[c] - prev;
        } else {
            dist += colors[c] - prev + 6;
        }
        prev = colors[c];
    }

    cout << dist << "\n";
}