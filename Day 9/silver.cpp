#include <bits/stdc++.h>
using namespace std;

enum Dir { UP = 1, DOWN = 2, LEFT = 4, RIGHT = 8 };

int charToMask(char c) {
    switch (c) {
        case '|': return UP | DOWN;
        case '-': return LEFT | RIGHT;
        case 'F': return DOWN | RIGHT;
        case '7': return DOWN | LEFT;
        case 'L': return UP | RIGHT;
        case 'J': return UP | LEFT;
        default:  return 0;
    }
}

char maskToChar(int mask) {
    // from 4-bit mask to character
    static const string lookup = "...|.J7..LF.-....";
    return lookup[mask];
}

long long computeMicrosecondsOfBoard(const vector<vector<char>>& board) {
    unordered_map<char, long long> microsecondsPerChar = {
        {'#', 0}, {'.', 0}, {'|', 2}, {'-', 3},
        {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}
    };
    long long microseconds = 0;
    for (long long i = 1; i + 1 < (long long)board.size(); ++i) {
        for (long long j = 1; j + 1 < (long long)board[0].size(); ++j) {
            microseconds += microsecondsPerChar[board[i][j]] * (1 + (i - 1) + 1000 * (j - 1));
        }
    }
    return microseconds;
}

int main() {
    freopen("day9.in", "r", stdin);
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<vector<char>> board;
    queue<pair<int, int>> q;

    int i = 0;
    string line;
    while (getline(cin, line)) {
        if (i == 0) {
            board.push_back(vector<char>(line.size() + 2, '#'));
        }
        vector<char> row = {'#'};
        for (int j = 0; j < (int)line.size(); ++j) {
            row.push_back(line[j]);
            if (line[j] == '.') {
                q.push({i + 1, j + 1});
            }
        }
        row.push_back('#');
        board.push_back(row);
        i++;
    }
    board.push_back(board[0]);

    const int dirs[4][4] = {
        {-1,  0, UP, DOWN},
        { 1,  0, DOWN, UP},
        { 0, -1, LEFT, RIGHT},
        { 0,  1, RIGHT, LEFT}
    };

    while (!q.empty()) {
        auto [x, y] = q.front();
        cout << x << " " << y << '\n';
        q.pop();

        if (board[x][y] != '.') continue;

        int mustConnect = 0;
        int blocked = 0;

        for (auto [dx, dy, bit, neighborBit] : dirs) {
            char neighbor = board[x + dx][y + dy];
            if (neighbor == '#') {
                blocked |= bit;
            } else if (neighbor != '.') {
                if (charToMask(neighbor) & neighborBit) {
                    mustConnect |= bit; // Neighbor points into us
                } else {
                    blocked |= bit;     // Neighbor is a pipe that doesn't connect to us
                }
            }
        }

        int deducedMask = 0;
        if (__builtin_popcount(mustConnect) == 2) {
            deducedMask = mustConnect;
        } else if (__builtin_popcount(blocked) == 2) {
            deducedMask = 15 ^ blocked; // Flip the 4 bits to get the 2 open directions
        }

        if (deducedMask != 0) {
            board[x][y] = maskToChar(deducedMask);
            for (auto [dx, dy, myBit, theirBit] : dirs) {
                if (board[x + dx][y + dy] == '.') {
                    q.push({x + dx, y + dy});
                }
            }
        }
    }

    cout << computeMicrosecondsOfBoard(board) << '\n';
}