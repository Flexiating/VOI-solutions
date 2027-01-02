#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 9 + 1;
    string al = rng() % 2 ? "AT?" : "ATGX??";
    string s;

    for (int i = 0; i < n; i++) s += al[rng() % al.size()];

    if (count(s.begin(), s.end(), '?') > 6)
        for (auto &c : s)
            if (c == '?' && rng() % 2) c = 'A';

    cout << s << '\n';
}
