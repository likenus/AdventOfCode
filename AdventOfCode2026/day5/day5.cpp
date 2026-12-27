#include <bits/stdc++.h>
#define until(predicate) while (!(predicate))

using namespace std;
using ll = long long;
using ld = long double;
using uint = unsigned int;
using ul = unsigned ll;

// g++ -std=gnu++20 -Wall -Wextra -Wconversion -Wshadow -g -fsanitize=address,undefined day5.cpp
// ./a.out < sample.in

set<int> nums{0};

int append(int num, int n) {
    return 10 * num + n;
}

int mult(int num, int n) {
    return num * n;
}

int divide(int num, int n) {
    return num / n;
}

int oct(int num) {
    int out = 0;
    int base = 1;
    while (num > 0) {
        int rem = num % 8;
        out += rem * base;
        num /= 8;
        base *= 10;
    }

    return out;
}

int replace(int num, int a, int b) {
    int out = 0;
    int base = 1;
    do {
        int digit = num % 10;
        out += (digit == a ? b : digit) * base;
        base *= 10;
        num /= 10;
    } while (num > 0);
    return out;
}

int bksp(int num) {
    return num / 10;
}

void solve(vector<function<int(int)>> &functions) {
    for (int num : nums) {
        for (auto func : functions) {
            int n = func(num);
            if (n < 10000)
                nums.insert(n);
        }
    }
}

regex append_reg(R"(\[(\d+)\])");
regex mult_reg(R"(\[\*(\d+)\])");
regex divide_reg(R"(\[/(\d+)\])");
regex replace_reg(R"(\[(\d)->(\d)\])");
regex bksp_reg(R"(\[bksp\])");
regex oct_reg(R"(\[oct\])");

int main() {
    ios_base::sync_with_stdio(false);

    vector<function<int(int)>> functions;

    string cmd;
    
    while (cin >> cmd) {
        smatch m;
        if (regex_match(cmd, m, append_reg)) {
            int n = stoi(m[1]);
            functions.push_back([n](int num) { return append(num, n); });
        } else if (regex_match(cmd, m, mult_reg)) {
            int n = stoi(m[1]);
            functions.push_back([n](int num) { return mult(num, n); });
        } else if (regex_match(cmd, m, divide_reg)) {
            int n = stoi(m[1]);
            functions.push_back([n](int num) { return divide(num, n); });
        } else if (regex_match(cmd, m, replace_reg)) {
            int a = stoi(m[1]);
            int b = stoi(m[2]);
            functions.push_back([a,b](int num) { return replace(num, a, b); });
        } else if (regex_match(cmd, m, bksp_reg)) {
            functions.push_back([](int num) { return bksp(num); });
        } else if (regex_match(cmd, m, oct_reg)) {
            functions.push_back([](int num) { return oct(num); });
        }
    }

    cout << functions.size() << " buttons registered" << endl;

    size_t old_size = 0;
    while (true) {
        solve(functions);
        if (old_size == nums.size()) break;
        old_size = nums.size();
    }

    ll sum = 0;
    for (int n : nums) {
        sum += n;
    }

    cout << sum << endl;

    return 0;
}
