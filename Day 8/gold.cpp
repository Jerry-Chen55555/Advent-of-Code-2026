#include <bits/stdc++.h>
using namespace std;

// i = L + ((i)(i-1))/2 + 1
long long startingIndex(long long index, long long seedLength) {
    return seedLength + (index * (index - 1))/2 + 1;
}

// returns starting index of range (lower) given current index (higher)
long long binarySearch(long long index, long long seedLength) {
    long long low = 1;
    long long high = 1000000000LL;

    while (low < high) {
        long long mid = low + (high - low + 1) / 2;
        if (startingIndex(mid, seedLength) <= index) {
            low = mid;
        } else {
            high = mid - 1;
        }
    }
    return low;
}

long long getEquivIndex(long long index, long long seedLength) {
    if (index <= seedLength) {
        return index;
    }
    long long rangeStartIndex = binarySearch(index, seedLength);
    long long offset = index - startingIndex(rangeStartIndex, seedLength);
    long long equivIndex = 2 * rangeStartIndex - 1 - offset;
    return getEquivIndex(equivIndex, seedLength);
}

int main() {
    freopen("day8.in", "r", stdin);
    
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string line;
    
    getline(cin, line);
    // seed is 1-indexed
    string seed = " " + line.substr(line.find_last_of(' ') + 1);

    getline(cin, line);
    long long start = stoi(line.substr(line.find_last_of(' ') + 1)) + 100000000000000LL;
    
    getline(cin, line);
    long long length = stoi(line.substr(line.find_last_of(' ') + 1));

    long long size = seed.size();
    long long i = 1;

    string ans = "";
    for (long long i = start; i < start + length; i++) {
        ans += seed[getEquivIndex(i, seed.size() - 1)];
    }
    cout << ans << '\n';
}