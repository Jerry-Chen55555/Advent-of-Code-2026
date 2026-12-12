#include <bits/stdc++.h>
#include <z3++.h>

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

// tests if var has one value given current restraints
bool isUniquelyFixed(z3::solver& s, const z3::expr& var, const z3::expr& val) {
    s.push();
    s.add(var != val);
    bool unique = (s.check() == z3::unsat);
    s.pop();
    return unique;
}

int main() {
    freopen("day7.in", "r", stdin);
    freopen("coords.out", "w", stdout);

    z3::context ctx;
    z3::solver s(ctx);

    unordered_map<string, z3::expr> x_vars;
    unordered_map<string, z3::expr> y_vars;
    vector<string> all_names;

    // maps each point name to x and y
    auto get_vars = [&](const string& name) -> pair<z3::expr, z3::expr> {
        auto it = x_vars.find(name);
        if (it == x_vars.end()) {
            all_names.push_back(name);
            // using real values in case decimals are necessary
            z3::expr xv = ctx.real_const((name + "_x").c_str());
            z3::expr yv = ctx.real_const((name + "_y").c_str());
            x_vars.emplace(name, xv);
            y_vars.emplace(name, yv);
            return {xv, yv};
        }
        return {it->second, y_vars.at(name)};
    };

    string line;

    // parse input
    while (getline(cin, line)) {
        size_t space = line.find(' ');
        if (space == string::npos) continue;
        string name = line.substr(0, space);
        auto [nx, ny] = get_vars(name);

        if (line.find(" at ") != string::npos) {
            size_t at = line.find(" at ");
            size_t comma = line.find(',', at + 4);
            if (comma == string::npos) continue;

            string a_str = line.substr(at + 4, comma - (at + 4));
            string b_str = line.substr(comma + 1);
            s.add(nx == ctx.real_val(a_str.c_str()));
            s.add(ny == ctx.real_val(b_str.c_str()));
        } else if (line.find(" from ") != string::npos) {
            size_t is_pos = line.find(" is ");
            size_t comma = line.find(',', is_pos + 4);
            size_t from_pos = line.find(" from ", comma + 1);
            if (is_pos == string::npos || comma == string::npos || from_pos == string::npos) continue;

            string dx_str = line.substr(is_pos + 4, comma - (is_pos + 4));
            string dy_str = line.substr(comma + 1, from_pos - (comma + 1));
            string c = line.substr(from_pos + 6);

            auto [cx, cy] = get_vars(c);
            s.add(nx == cx + ctx.real_val(dx_str.c_str()));
            s.add(ny == cy + ctx.real_val(dy_str.c_str()));
        } else if (line.find(" between ") != string::npos) {
            vector<string> words = split(line, " ");
            if (words.size() < 6) continue;

            auto [ax, ay] = get_vars(words[3]);
            auto [bx, by] = get_vars(words[5]);
            s.add(2 * nx == ax + bx);
            s.add(2 * ny == ay + by);
        }
    }

    // solve equations
    if (s.check() != z3::sat) {
        cerr << "UNSAT: No solution exists.\n";
        return 1;
    }

    // get solution
    z3::model m = s.get_model();

    int solvable = 0;
    int unsolvable = 0;

    for (const string& name : all_names) {
        z3::expr x_val_expr = m.eval(x_vars.at(name), true);
        z3::expr y_val_expr = m.eval(y_vars.at(name), true);

        bool x_unique = isUniquelyFixed(s, x_vars.at(name), x_val_expr);
        bool y_unique = isUniquelyFixed(s, y_vars.at(name), y_val_expr);

        double x = x_val_expr.as_double();
        double y = y_val_expr.as_double();

        if (x_unique && y_unique) {
            solvable++;
            cout << name << ": " << "(" << x << ", " << y << ")\n";
        } 
        else {
            unsolvable++;
            cerr << "unsolvable: " << name << '\n';
        }
    }

    cerr << "Solved points: " << solvable << " | Unsolvable points: " << unsolvable << "\n";

    return 0;
}