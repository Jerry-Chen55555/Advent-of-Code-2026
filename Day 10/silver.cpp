#include <bits/stdc++.h>
using namespace std;


vector<vector<int>> floodfill(const vector<string>& grid, pair<int, int> start) {
    int rows = static_cast<int>(grid.size());
    int cols = static_cast<int>(grid[0].size());
    vector<vector<int>> dist(rows, vector<int>(cols, -1));

    queue<pair<int, int>> q;
    dist[start.first][start.second] = 0;
    q.push(start);

    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();

        for (int i = 0; i < 4; ++i) {
            int nr = x + dr[i];
            int nc = y + dc[i];

            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            if (grid[nr][nc] == '#' || dist[nr][nc] != -1) continue;

            dist[nr][nc] = dist[x][y] + 1;
            q.push({nr, nc});
        }
    }

    return dist;
}

long long minRegionSteps(const vector<string>& grid) {
    vector<pair<int,int>> robots;
    vector<pair<int,int>> shelters;

    for (int r = 0; r < grid.size(); ++r) {
        for (int c = 0; c < grid[r].size(); ++c) {
            if (grid[r][c] == '@') robots.push_back({r, c});
            else if (grid[r][c] == 'S') shelters.push_back({r, c});
        }
    }

    long long minSteps = 0;
    for (int i = 0; i < robots.size(); ++i) {
        auto dist = floodfill(grid, robots[i]);
        for (int j = 0; j < shelters.size(); ++j) {
            int d = dist[shelters[j].first][shelters[j].second];
            if (d != -1) {
                minSteps += d;
            }
        }
    }

    return minSteps;
}

int main() {
    freopen("day10.in", "r", stdin);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> region;
    string line;
    long long product = 1;

    while (getline(cin, line)) {
        if (line.empty()) {
            product *= minRegionSteps(region);
            region.clear();
        } else {
            region.push_back(line);
        }
    }
    product *= minRegionSteps(region);
    region.clear();

    cout << product << '\n';
    return 0;
}