#include <bits/stdc++.h>
using namespace std;

int main() {
    freopen("day3.in", "r", stdin);
    
    vector<string> rows;

    string next;
    while (cin >> next) {
        rows.push_back(next);
    }
    
    int squares = 0;
    for (int i = 0; i < rows.size(); i++) {
        for (int j = i + 1; j < rows.size(); j++) {
            
            unordered_set<int> matching;
            for (int k = 0; k < rows[i].length(); k++) {
                if (rows[i][k] == '#' && rows[j][k] == '#') {
                    matching.insert(k);
                }
            }
            
            for (int a : matching) {
                squares += matching.find(a + (j - i)) != matching.end();
            }
        }
    }

    cout << squares << endl;
}