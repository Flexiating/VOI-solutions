#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 7);
    set<pair<int, int>> E;
    for (int i = 2; i <= n; i++) E.insert({rnd(1, i - 1), i});
    int extra = rnd(0, n * (n - 1) / 2);

    while (extra--) {
        int u = rnd(1, n), v = rnd(1, n);
        if (u != v) E.insert({min(u, v), max(u, v)});
    }

    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    printf("%d %d\n", n, (int)E.size());
    for (auto [u, v] : E) printf("%d %d\n", p[u - 1], p[v - 1]);
}
