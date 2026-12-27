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

    vector<int> numbers;

    for (int num; cin >> num;) {
        numbers.push_back(num);
    }

    map<int, int> frequency;
    for (int n : numbers) {
        frequency[n]++;
    }

    vector<pair<int, int>> freq_to_num;
    for (auto [n, f] : frequency) {
        freq_to_num.emplace_back(f, n);
    }

    sort(freq_to_num.begin(), freq_to_num.end(), [](auto l, auto r) {return l.first < r.first;});

    cout << freq_to_num[0].second * freq_to_num[1].second * freq_to_num[2].second << endl;

    return 0;
}

void solve() {
    
}

