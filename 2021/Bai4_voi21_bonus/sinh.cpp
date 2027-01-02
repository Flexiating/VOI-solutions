#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 9), m = rnd(0, 6), pv = rnd(1, 5);
    printf("%d %d\n", n, m);

    for (int i = 0; i < n; i++) {
        int len = rnd(1, 4);
        string s;
        for (int t = 0; t < len; t++) s += char('A' + rnd(0, 1));
        printf("%s\n%d\n", s.c_str(), rnd(1, pv));
    }

    for (int i = 0; i < m; i++) printf("%d %d\n", rnd(1, pv), rnd(1, pv));
}
