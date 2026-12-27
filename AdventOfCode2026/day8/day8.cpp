#include <bits/stdc++.h>
#define until(predicate) while (!(predicate))

using namespace std;
using ll = long long;
using ld = long double;
using uint = unsigned int;
using ul = unsigned ll;

// g++ -std=gnu++20 -Wall -Wextra -Wconversion -Wshadow -g -fsanitize=address,undefined day8.cpp
// ./a.out < sample.in

string word;
void solve();

char char_at(ul i, ul N) {
    if (N == 0) {
        return word[i];
    }

    ul sN = word.size() + (N * N + N) / 2;
    ul sn = sN - N;
    if (i < sn) {
        return char_at(i, N-1);
    } else {
        return char_at(N - 1 + sN - i - 1, N-1);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    string seed;
    string tmp;
    ul start;
    ul length;
    cin >> tmp;
    cin >> seed;
    cin >> tmp; cin >> tmp;
    cin >> start;
    cin >> tmp; cin >> tmp;
    cin >> length;

    word = seed;

    start += 100000000000000;

    cout << "seed:" << seed << endl;
    cout << "start:" << start << endl;
    cout << "length:" << length << endl;

    string password = "";

    for (ul i = start; i < start + length; i++) {
        ul N = 1;
        ul n = seed.size();
        while (n < i) {
            n += N;
            N++;
        }
        password.push_back(char_at(i-1, N));
    }

    cout << password << endl;

    return 0;
}

void solve() {
    
}

