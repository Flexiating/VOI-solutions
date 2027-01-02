#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int q = rnd(1, 10), m = rng() % 3 ? rnd(1, 30) : rnd(301, 360), A = rnd(1, 4);
    string s;
    for (int i = 0; i < m; i++) s += char('a' + rnd(0, A - 1));
    printf("%d\n%s\n", q, s.c_str());
    while (q--) printf("%d\n", rnd(0, 10));
}
