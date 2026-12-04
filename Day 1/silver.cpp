#include <bits/stdc++.h>
using namespace std;

int main() {
    freopen("day1.in", "r", stdin);
    unordered_map<int, int> freq;

    int next;

    while (cin >> next) {
        ++freq[next];
    }

    int maxFreq = 0;
    for (const auto& [id, count] : freq) {
        maxFreq = max(maxFreq, count);
    }

    for (const auto& [id, count] : freq) {
        if (count == maxFreq || count == maxFreq - 1) {
            cout << id << ":" << count << "\n";
        }
    }
    
    cout << maxFreq << "\n";
}