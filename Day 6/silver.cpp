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
    
    int nextCorner;
    for (const auto&[a, b] : edges) {
        if (b.size() == 2) {
            nextCorner = a;
        }
    }

    // find
    vector<int> nextEdges = edges[nextCorner];
    for (int i = 0; i < (sqrt(edges.size())-1)/2; ++i) {
        vector<int> e1 = edges[nextEdges[0]];
        vector<int> e2 = edges[nextEdges[1]];
        for (int i = 0; i < e1.size(); ++i) {
            if (find(e2.begin(), e2.end(), e1[i]) != e2.end()) {
                if (e1[i] != nextCorner) {
                    nextCorner = e1[i];
                    break;
                }
            }
        }

        vector<int> currEdges = nextEdges;
        nextEdges = edges[nextCorner];
        nextEdges.erase(find(nextEdges.begin(), nextEdges.end(), currEdges[0]));
        nextEdges.erase(find(nextEdges.begin(), nextEdges.end(), currEdges[1]));
    }

    cout << nextCorner << '\n';

    cout << edges.size() << '\n';
}