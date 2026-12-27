#include <bits/stdc++.h>
#include <chrono>
#define until(predicate) while (!(predicate))

using namespace std;
using ll = long long;
using ld = long double;
using uint = unsigned int;
using ul = unsigned ll;
using timer = chrono::high_resolution_clock;
using unit = chrono::duration<double, std::milli>;

// g++ -std=gnu++20 -Wall -Wextra -Wconversion -Wshadow -g -fsanitize=address,undefined main.cpp
// ./a.out < sample.in


void solve();

bool check(vector<vector<char>> &forest, int x, int y, int extent, int rotation) {
    /*
    .#...
    ....#
    .....
    #....
    ...#.
    */
    char a = forest[x + rotation][y];
    char b = forest[x][y + extent - rotation];
    char c = forest[x + extent][y + rotation];
    char d = forest[x + extent - rotation][y + extent];

    // return all_tree({a, b, c, d});
    return a == '#' && b == '#' && c == '#' && d == '#';
}

int main() {
    ios_base::sync_with_stdio(false);
    vector<vector<char>> forest;
    string line;
    while (cin >> line) {
        vector<char> tmp(line.begin(), line.end());
        forest.push_back(tmp);
    }

    int n = static_cast<int>(forest.size());
    int count = 0;

    auto start = timer::now();
    for (int i = 1; i < n; i++) {
        for (int r = 0; r < i; r++) {
            for (int y = 0; y < n - i; y++) {
                for (int x = 0; x < n - i; x++) {
                    if (forest[x + r][y] == '.') continue;
                    count += check(forest, x, y, i, r);
                }
            }
        }
    }
    auto end = timer::now();

    cout << count << endl;
    cout << "Took " << chrono::duration_cast<unit>(end - start).count() << "ms" << endl;
    return 0;
}

void solve() {
    
}

