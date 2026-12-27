#include <bits/stdc++.h>
#include "Heap.h"
#define until(predicate) while (!(predicate))

using namespace std;
using ll = long long;
using ld = long double;
using uint = unsigned int;
using ul = unsigned ll;

// g++ -std=gnu++20 -Wall -Wextra -Wconversion -Wshadow -g -fsanitize=address,undefined day9.cpp
// ./a.out < sample.in

vector<vector<char>> board;
size_t n_rows, n_cols;

struct point {
    int x = 0, y = 0;
};

void solve();

char get_cell(int x, int y) {
    return get_cell({x, y});
}

char get_cell(point p) {
    if (p.x < 0 || p.x >= n_cols || p.y < 0 || p.y > n_rows) {
        return '\0';
    }
    return board[p.y][p.x];
}

vector<char> possibilities(point p) {
    vector<char> possibilities;
    if (char c = get_cell(p.x - 1, p.y); c == 'F' || c == 'L' || c == '-' || c == '.') {

    }
    if (char c = get_cell(p.x + 1, p.y); c == '7' || c == 'J' || c == '-' || c == '.') {
        
    }
    if (char c = get_cell(p.x, p.y - 1); c == 'L' || c == 'J' || c == '|' || c == '.') {
        
    }
    if (char c = get_cell(p.x, p.y + 1); c == 'F' || c == '7' || c == '|' || c == '.') {
        
    }

    return possibilities;
}

int main() {
    ios_base::sync_with_stdio(false);

    string line;
    while (cin >> line) {
        vector<char> charvect(line.begin(), line.end());
        board.push_back(charvect);
    }

    n_rows = board.size();
    n_cols = board.size() > 0 ? board[0].size() : 0;

    Heap<point> pq;

    for (size_t y = 0; y < n_rows; y++) {
        for (size_t x = 0; x < n_cols; y++) {

        }
    }

    while (!pq.isEmpty()) {
        point p = pq.popMin();

        if (possibilities(p).size() > 1) {
            // done here

            break;
        }
        auto poss = possibilities(p);
        if (poss.size() == 0) return -1; // error
        char c = poss[0];

        board[p.y][p.x] = c;

        // update neighbors

    }

    return 0;
}

void solve() {
    
}

