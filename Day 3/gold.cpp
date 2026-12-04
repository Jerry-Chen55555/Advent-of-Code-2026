#include <bits/stdc++.h>
using namespace std;

int main() {
    freopen("day3.in", "r", stdin);

    vector<string> grid;
    
    string line;
    while (getline(cin, line)) {
        grid.push_back(line);
    }

    int n = grid.size();
    int m = grid[0].length();

    vector<pair<int, int>> points;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '#') {
                points.push_back({i, j});
            }
        }
    }
        

    int ans = 0;

    // brute force
    for (int i = 0; i < points.size(); i++) {
        for (int j = i + 1; j < points.size(); j++) {
            auto [x1, y1] = points[i];
            auto [x2, y2] = points[j];

            // avoid overcounting (dividing ans by 2 at the end will suffice as well)
            if (y2 <= y1) continue;

            int dx = x2 - x1;
            int dy = y2 - y1;

            // clockwise
            int x3 = x2 - dy;
            int y3 = y2 + dx;
            int x4 = x1 - dy;
            int y4 = y1 + dx;

            if (x3 >= 0 && x3 < n &&
                y3 >= 0 && y3 < m &&
                x4 >= 0 && x4 < n &&
                y4 >= 0 && y4 < m &&
                grid[x3][y3] == '#' &&
                grid[x4][y4] == '#') {
                    ans++;
                }
        }
    }

    cout << ans << '\n';

    return 0;
}