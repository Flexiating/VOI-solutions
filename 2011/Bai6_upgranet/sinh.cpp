#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(2, 8);
    set<pair<int, int>> E;
    for (int i = 2; i <= n; i++) E.insert({rnd(1, i - 1), i});
    int extra = rnd(0, 8);

    while (extra-- > 0) {
        int u = rnd(1, n), v = rnd(1, n);
        if (u != v) E.insert({min(u, v), max(u, v)});
    }

    printf("%d %d\n", n, (int)E.size());
    for (auto [u, v] : E) printf("%d %d %d\n", u, v, rnd(1, 10));
}
