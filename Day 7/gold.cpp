#include <bits/stdc++.h>
using namespace std;


vector<string> split(const string& str, const string& delimiter) {
    vector<string> words;
    size_t start = 0;
    size_t end = str.find(delimiter);

    while (end != string::npos) {
        words.push_back(str.substr(start, end - start));
        start = end + delimiter.length();
        end = str.find(delimiter, start);
    }

    words.push_back(str.substr(start));
    return words;
}

int main() {
    freopen("day7.in", "r", stdin);
    // freopen("coords.out", "w", stdout);
    
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    

    unordered_map<string, pair<int, int>> locations;
    
    unordered_map<string, vector<tuple<string, int, int, string, string>>> instructions;

    // input handling
    string line;
    while (getline(cin, line)) {
        if (line.find("at") != string::npos) {
            int space = line.find_first_of(' ');
            int at = line.find("at ");
            int comma = line.find(",");

            string name = line.substr(0, space);
            int a = stoi(line.substr(at + 3, comma));
            int b = stoi(line.substr(comma + 1));

            locations[name] = {a, b};
        } else if (line.find("from") != string::npos) {
            int space = line.find_first_of(' ');
            int is = line.find("is ");
            int comma = line.find(",");
            int fromIndex = line.find(" from");
            string name = line.substr(0, space);
                        
            int a = stoi(line.substr(is + 3, comma));
            int b = stoi(line.substr(comma + 1, fromIndex));
            string c = line.substr(line.find_last_of(' ') + 1);

            instructions[name].push_back({"from", a, b, c, ""});
            instructions[c].push_back({"from", -a, -b, name, ""});

        } else if (line.find("between") != string::npos) {
            vector<string> words = split(line, " ");
            
            string name = words[0];
            string a = words[3];
            string b = words[5];

            instructions[name].push_back({"between", 0, 0, a, b});

            instructions[a].push_back({"to", 0, 0, name, b});
            instructions[b].push_back({"to", 0, 0, name, a});
        }
    }

    // BFS
    queue<string> q;
    for (const auto& [name, coords] : locations) {
        q.push(name);
    }

    while (!q.empty()) {
        string next = q.front();
        q.pop();
        auto [x, y] = locations[next];
        for (const auto& [instruction, offsetX, offsetY, a, b] : instructions[next]) {
            if (instruction == "from") {
                if (locations.find(a) == locations.end()) {
                    locations[a] = {x - offsetX, y - offsetY};
                    q.push(a);
                }
            } else if (instruction == "between") {
                if (locations.find(a) != locations.end() && locations.find(b) == locations.end()) {
                    auto [otherX, otherY] = locations[a];
                    locations[b] = {2*x-otherX,2*y-otherY};
                    q.push(b);

                } else if (locations.find(a) == locations.end() && locations.find(b) != locations.end()) {
                    auto [otherX, otherY] = locations[b];
                    locations[a] = {2*x-otherX,2*y-otherY};
                    q.push(a);
                }
            } else if (instruction == "to") {
                if (locations.find(a) != locations.end() && locations.find(b) == locations.end()) {
                    auto [otherX, otherY] = locations[a];
                    locations[b] = {2*otherX-x,2*otherY-y};
                    q.push(b);

                } else if (locations.find(a) == locations.end() && locations.find(b) != locations.end()) {
                    auto [otherX, otherY] = locations[b];
                    locations[a] = {(x+otherX)/2,(y+otherY)/2};
                    q.push(a);
                }
            }
        }

        if (q.empty() && locations.size() != instructions.size()) {
            cout << locations.size() << '\n';
            for (const auto& [name, coords] : locations) {
                q.push(name);
            }
        }
    }

    for (const auto& [name, coords] : locations) {
        auto [x, y] = coords;
        cout << "(" << x << ", " << y << ")" << '\n';
    }

    if (locations.find("X") == locations.end()) {
        cout << "pw" << '\n';
    }
    // auto [x, y] = locations["X"];

    // cout << "x: " << x << " y: " << y << '\n';
}
