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

pair<int, int> find(const string& name, const unordered_map<string, pair<int, int>>& locations, const unordered_map<string, tuple<int, int, string>>& from, const unordered_map<string, tuple<string, string>> between) {
    if (locations.find(name) != locations.end()) {
        return locations.at(name);
    } else if (from.find(name) != from.end()) {
        auto [offsetX, offsetY, otherName] = from.at(name);
        auto [otherX, otherY] = find(otherName, locations, from, between);
        return {offsetX+otherX, offsetY+otherY};
    } else if (between.find(name) != between.end()) {
        auto [a, b] = between.at(name);
        auto [ax, ay] = find(a, locations, from, between);
        auto [bx, by] = find(b, locations, from, between);
        return {(ax+bx)/2, (ay+by)/2};
    }

    return {0,0};
}

int main() {
    freopen("day7.in", "r", stdin);
    
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    

    unordered_map<string, pair<int, int>> locations;
    unordered_map<string, tuple<int, int, string>> from;
    unordered_map<string, tuple<string, string>> between;

    // input handling
    string next;
    while (getline(cin, next)) {
        if (next.find("at") != string::npos) {
            int space = next.find_first_of(' ');
            int at = next.find("at ");
            int comma = next.find(",");

            string name = next.substr(0, space);
            int a = stoi(next.substr(at + 3, comma));
            int b = stoi(next.substr(comma + 1));

            locations[name] = {a, b};
        } else if (next.find("from") != string::npos) {
            int space = next.find_first_of(' ');
            int is = next.find("is ");
            int comma = next.find(",");
            int fromIndex = next.find(" from");
            string name = next.substr(0, space);
                        
            int a = stoi(next.substr(is + 3, comma));
            int b = stoi(next.substr(comma + 1, fromIndex));
            string c = next.substr(next.find_last_of(' ') + 1);

            from[name] = {a, b, c};
        } else if (next.find("between") != string::npos) {
            vector<string> words = split(next, " ");
            
            string name = words[0];
            string a = words[3];
            string b = words[5];

            between[name] = {a, b};
        }
    }

    auto [x, y] = find("X", locations, from, between);

    cout << "x: " << x << " y: " << y << '\n';
}
