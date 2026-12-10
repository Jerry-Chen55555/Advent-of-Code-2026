#include <bits/stdc++.h>

using namespace std;

int main() {
    freopen("day6.in", "r", stdin);
    
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string next;

    unordered_map<int, vector<int>> edges;
    while (getline(cin, next)) {
        int dash = next.find('-');

        int a = stoi(next.substr(0, dash));

        stringstream ss(next.substr(dash + 1));

        string nextInt;
        while (getline(ss, nextInt, ',')) {
            int b = stoi(nextInt);

            edges[a].push_back(b);
            edges[b].push_back(a);
        }
    }
    
    int nextNode;
    for (const auto&[a, b] : edges) {
        if (b.size() == 2) {
            nextNode = a;
        }
    }


    unordered_set<int> searched;
    searched.insert(nextNode);
    int edgeLength = sqrt(edges.size());
    int board[edgeLength][edgeLength] = {};
    board[0][0] = nextNode;

    // create first line
    for (int i = 1; i < edgeLength; ++i) {
        for (int adj : edges[nextNode]) {
            if (edges[adj].size() <= 3 && searched.find(adj) == searched.end()) {
                nextNode = adj;
                board[0][i] = nextNode;
                searched.insert(nextNode);
                break;
            }
        }
    }

    for (int i = 1; i < edgeLength; ++i) {
        for (int j = 0; j < edgeLength; ++j) {
            nextNode = board[i - 1][j];
            for (int adj : edges[nextNode]) {
                if (searched.find(adj) == searched.end()) {
                    nextNode = adj;
                    board[i][j] = nextNode;
                    searched.insert(nextNode);
                    break;
                }
            }
        }
    }

    for (int i = 0; i < edgeLength; i++) {
        for (int j = 0; j < edgeLength; j++) {
            cout << setfill(' ') << setw(4) << board[i][j] << " ";
        }
        cout << '\n';
    }

    for (int i = 0; i < edgeLength; i++) {
        for (int j = 0; j < edgeLength; j++) {
            if (board[i][j] <= 3 || board[i][j] == 2026) {
                cout << board[i][j] << ": " << i << ", " << j << '\n';
            }
        }
    }

    // used desmos to determine the formula from here
}