#include <bits/stdc++.h>
#define until(predicate) while (!(predicate))

using namespace std;
using ll = long long;
using ld = long double;
using uint = unsigned int;
using ul = unsigned ll;
using point = pair<int,int>;

// g++ -std=gnu++20 -Wall -Wextra -Wconversion -Wshadow -g -fsanitize=address,undefined day7.cpp
// ./a.out < sample.in

regex at_reg(R"(([A-Z]+) is at (-?\d+),(-?\d+))");
regex from_reg(R"(([A-Z]+) is ([+|-]\d+),([+|-]\d+) from ([A-Z]+))");
regex between_reg(R"(([A-Z]+) is between ([A-Z]+) and ([A-Z]+))");

map<string, point> points;

map<string, std::function<point()>> rules;

vector<string> ats;
vector<string> froms;
vector<string> betweens;

struct Rule {
private:
    explicit Rule();
public:
    virtual bool depends_on(const string &s) = 0;
    virtual point find() = 0;
};

struct BetweenRule : Rule {
    string a;
    string b;
    bool depends_on(const string &s) override {
        return (s == a) || (s == b);
    }
};

struct FromRule : Rule {
    string from;
    bool depends_on(const string &s) override {
        return from == s;
    }
};

point find_or_cascade(string name) {
    if (points.contains(name)) return points[name];

    auto f = rules[name];
    rules.erase(name);
    point p = f();
    points[name] = p;
    return p;
}

void solve();

int main() {
    ios_base::sync_with_stdio(false);

    {
        string line;
        while (getline(cin, line)) {
            if (line.empty()) break;
            smatch m;
            if (regex_match(line, m, at_reg)) {
                ats.push_back(line);
            } else if (regex_match(line, m, from_reg)) {
                froms.push_back(line);
            } else if (regex_match(line, m, between_reg)) {
                betweens.push_back(line);
            }
        }
    }

    for (string line : betweens) {
        smatch m;
        regex_match(line, m, between_reg);
        string name = m[1];
        string a = m[2];
        string b = m[3];
        auto between = [a, b]() {
            point p = find_or_cascade(a);
            point q = find_or_cascade(b);
            return point{(p.first + q.first) / 2, (p.second + q.second) / 2};
        };
        rules[name] = between;

        auto outside_a = [name, b]() {
            point p = find_or_cascade(name);
            point q = find_or_cascade(b);
            int dx = p.first - q.first;
            int dy = p.second - q.second;
            return point{p.first + dx, p.second + dy};
        };
        if (!rules.contains(a)) rules[a] = outside_a;

        auto outside_b = [name, a]() {
            point p = find_or_cascade(name);
            point q = find_or_cascade(a);
            int dx = p.first - q.first;
            int dy = p.second - q.second;
            return point{p.first + dx, p.second + dy};
        };
        if (!rules.contains(b)) rules[b] = outside_b;
    }

    for (string line : froms) {
        smatch m;
        regex_match(line, m, from_reg);
        string name = m[1];
        int dx = stoi(m[2]);
        int dy = stoi(m[3]);
        string from = m[4];
        auto lambda = [from,dx,dy]() {
            point p = find_or_cascade(from);
            return point{p.first + dx, p.second + dy};
        };
        rules[name] = lambda;
    }

    for (string line : ats) {
        smatch m;
        regex_match(line, m, at_reg);
        string name = m[1];
        int x = stoi(m[2]);
        int y = stoi(m[3]);
        points[name] = {x, y};
    }

    point p = find_or_cascade("X");
    cout << p.first << "," << p.second << endl;

    return 0;
}

void solve() {
    
}

