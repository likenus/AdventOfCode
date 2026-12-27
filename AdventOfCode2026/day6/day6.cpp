#include <bits/stdc++.h>
#define until(predicate) while (!(predicate))

using namespace std;
using ll = long long;
using ld = long double;
using uint = unsigned int;
using ul = unsigned ll;
using node = uint;

// g++ -std=gnu++20 -Wall -Wextra -Wconversion -Wshadow -g -fsanitize=address,undefined day6.cpp
// ./a.out < sample.in

map<node, vector<node>> graph;
set<node> V;
vector<pair<node,node>> edges;

using point = pair<int, int>;

regex line_reg(R"((\d+)-(.*))");
size_t n = 0;
size_t m = 0;

std::vector<std::string> split(const std::string &s, char delim) {
    std::vector<std::string> result;
    std::stringstream ss (s);
    std::string item;

    while (getline (ss, item, delim)) {
        result.push_back (item);
    }

    return result;
}

uint deg(node v) {
    return static_cast<uint>(graph[v].size());
}

vector<node> &N(node v) {
    return graph[v];
}

map<node, int> sssp(node s) {
    map<node, int> distances;

    queue<node> q;
    q.push(s);
    distances[s] = 0;

    while (!q.empty()) {
        node v = q.front(); q.pop();
        for (node u : N(v)) {
            if (distances.contains(u)) continue;
            distances[u] = distances[v] + 1;
            q.push(u);
        }
    }

    return distances;
}

void parse() {
    string line;
    while (cin >> line) {
        smatch match;
        if (regex_match(line, match, line_reg)) {
            node v = stoi(match[1]);
            string s = match[2];
            auto split_s = split(s, ',');
            for (size_t i = 0; i < split_s.size(); i++) {
                node u = stoi(split_s[i]);
                edges.push_back({u, v});
            }
        }
    }

    m = edges.size();

    for (auto &[u, v] : edges) {
        graph[u].push_back(v);
        graph[v].push_back(u);
        V.insert(u);
        V.insert(v);
    }

    n = graph.size();
}

int D(node v) {
    map<node, int> distances = sssp(v);
    int max = 0;
    for (node u : V) {
        max = std::max(max, distances[u]);
    }
    return max;
}

void embed() {

}

vector<uint> find_corners() {
    vector<uint> out;
    for (node v : V) {
        if (deg(v) == 2) out.push_back(v);
    }
    return out;
}

int manhatten_dist(point a, point b) {
    return abs(a.first - b.first) + abs(a.second - b.second);
}

void solve();

int main() {
    ios_base::sync_with_stdio(false);

    parse();
    cout << "n:" << n << endl;
    cout << "m:" << m << endl;
    int sqrt_n = static_cast<int>(sqrt(n));
    if (V.size() != n) {
        cout << "n's dont match" << endl;
        return 1;
    }
    if (m != 2 * n - 2 * sqrt_n) {
        cout << "grid not complete" << endl;
        return 1;
    }

    // for (node v : V) {
    //     if (D(v) == sqrt_n - 1) {
    //         cout << v << endl;
    //     }
    // }

    map<node, int> dist_1 = sssp(1);
    map<node, int> dist_2 = sssp(2);
    map<node, int> dist_3 = sssp(3);
    map<node, int> dist_mid = sssp(1313); // 29,35 center

    
    /*
    * 137 and 900 are opposite corners
    */ 

    // node ur = 137; // lower left
    // node lr = 611; // lower right
    // node ul = 691; // upper left
    // node ll = 900; // upper right

    // auto dist_ur = sssp(ur);
    // auto dist_lr = sssp(lr);
    // auto dist_ul = sssp(ul);
    // auto dist_ll = sssp(ll);

    // cout << dist_ur[2026] << endl;
    // cout << dist_lr[2026] << endl;
    // cout << dist_ul[2026] << endl;
    // cout << dist_ll[2026] << endl;

    point p1{47, 30};
    point p2{29, 59};
    point p3{56, 35};
    point mid{40, 46};

    node t = 2026;

    set<point> candidates_1;
    for (int x = p1.first - dist_1[t]; x <= p1.first + dist_1[t]; x++) {
        for (int y = p1.second - dist_1[t]; y <= p1.second + dist_1[t]; y++) {
            if (manhatten_dist(p1, {x, y}) == dist_1[t]) {
                candidates_1.insert({x, y});
            }
        }
    }
    set<point> candidates_2;
    for (int x = p2.first - dist_2[t]; x <= p2.first + dist_2[t]; x++) {
        for (int y = p2.second - dist_2[t]; y <= p2.second + dist_2[t]; y++) {
            if (manhatten_dist(p2, {x, y}) == dist_2[t]) {
                candidates_2.insert({x, y});
            }
        }
    }
    set<point> candidates_3;
    for (int x = p3.first - dist_3[t]; x <= p3.first + dist_3[t]; x++) {
        for (int y = p3.second - dist_3[t]; y <= p3.second + dist_3[t]; y++) {
            if (manhatten_dist(p3, {x, y}) == dist_3[t]) {
                candidates_3.insert({x, y});
            }
        }
    }
    set<point> candidates_mid;
    for (int x = mid.first - dist_mid[t]; x <= mid.first + dist_mid[t]; x++) {
        for (int y = mid.second - dist_mid[t]; y <= mid.second + dist_mid[t]; y++) {
            if (manhatten_dist(mid, {x, y}) == dist_mid[t]) {
                candidates_mid.insert({x, y});
            }
        }
    }
    vector<point> intersect_1, intersect_2, intersect_3;
    ranges::set_intersection(candidates_1, candidates_2, back_inserter(intersect_1));
    ranges::set_intersection(intersect_1, candidates_3, back_inserter(intersect_2));
    ranges::set_intersection(intersect_2, candidates_mid, back_inserter(intersect_3));

    for (point p : intersect_3) {
        cout << p.first << "," << p.second << endl;
    }

    return 0;
}

void solve() {
    
}

