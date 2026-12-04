#include <bits/stdc++.h>
using namespace std;

int main() {
    freopen("day1.in", "r", stdin);
    unordered_map<int, int> freq;

    int next;

    while (cin >> next) {
        ++freq[next];
    }

    int minFreq = INT_MAX;
    for (const auto& [id, count] : freq) {
        minFreq = min(minFreq, count);
    }

    for (const auto& [id, count] : freq) {
        if (count == minFreq || count == minFreq + 1) {
            cout << id << ":" << count << "\n";
        }
    }
    
    cout << minFreq << "\n";
}