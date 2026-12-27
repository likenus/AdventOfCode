#include <bits/stdc++.h>
#define until(predicate) while (!(predicate))

using namespace std;
using ll = long long;
using ld = long double;
using uint = unsigned int;
using ul = unsigned ll;

// g++ -std=gnu++20 -Wall -Wextra -Wconversion -Wshadow -g -fsanitize=address,undefined day4.cpp
// ./a.out < sample.in

string colors = "roygbv";

size_t solve(string&);

int main() {
    ios_base::sync_with_stdio(false);

    string barcode;
    string long_code = "";
    size_t sum = 0;
    while (cin >> barcode) {
        long_code += barcode;
        sum += solve(barcode);
    }
    cout << sum << endl;

    cout << solve(long_code) << endl;

    return 0;
}

bool prints(string &barcode, string &printcode) {
    if (printcode.length() == 0) return false;
    for (size_t i = 0; i < barcode.length(); i++) {
        char b = barcode[i];
        char p = printcode[i % printcode.length()];
        if (b != '?' && p == '?') {
            printcode[i % printcode.length()] = b;
            continue;
        }
        if (b != '?' && b != p) return false;
    }
    return true;
}

size_t solve(string &barcode) {
    for (size_t i = 1; i < barcode.length(); i++) {
        string prefix = barcode.substr(0, i);

        if (prints(barcode, prefix)) return i;
    }
    return barcode.length();
}


