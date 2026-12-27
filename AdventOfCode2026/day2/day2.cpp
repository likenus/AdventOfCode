#include <bits/stdc++.h>
#define until(predicate) while (!(predicate))

using namespace std;
using ll = long long;
using ld = long double;
using uint = unsigned int;
using ul = unsigned ll;

// g++ -std=gnu++20 -Wall -Wextra -Wconversion -Wshadow -g -fsanitize=address,undefined main.cpp
// ./a.out < sample.in


void solve();

int main() {
    ios_base::sync_with_stdio(false);

    int dist = 0;
    char cur = 'r';
    string waypoints = "roygbv";
    string program;
    cin >> program;
    map<char, int> m = {{'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}};

    for (char c : program) {
        if (m[c] > m[cur]) {
            dist += m[c] - m[cur];
        } else {
            dist += m[c] + (6 - m[cur]);
        }
        cur = c;
    }

    cout << dist << endl;

    m = {{'r', 1}, {'o', 6}, {'y', 5}, {'g', 4}, {'b', 3}, {'v', 2}};
    sort(program.begin(), program.end(), [&m](auto l, auto r) { return m[l] < m[r];});

    dist = 0;
    cur = 'r';
    m = {{'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}};
    for (char c : program) {
        if (m[c] > m[cur]) {
            dist += m[c] - m[cur];
        } else {
            dist += m[c] + (6 - m[cur]);
        }
        cur = c;
    }


    cout << dist << endl;
    return 0;
}

void solve() {
    
}

