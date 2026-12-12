#include <bits/stdc++.h>
using namespace std;

int main() {
    freopen("day8.in", "r", stdin);
    
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string line;
    getline(cin, line);
    string seed = line.substr(line.find_last_of(' ') + 1);
    getline(cin, line);
    int start = stoi(line.substr(line.find_last_of(' ') + 1));
    getline(cin, line);
    int length = stoi(line.substr(line.find_last_of(' ') + 1));

    int i = 1;
    while (seed.size() < start + length) {
        string add = seed.substr(i - 1, i);
        reverse(add.begin(), add.end());
        seed += add;
        i++;
    }

    cout << seed.substr(start - 1, length) << '\n';
}