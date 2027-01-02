#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 9);
    set<pair<int, int>> E;
    int want = rnd(0, n + 3);
    int tries = 0;

    while ((int)E.size() < want && tries++ < 200) {
        int u = rnd(1, n), v = rnd(1, n);
        if (u != v) E.insert({min(u, v), max(u, v)});
    }

    printf("%d %d\n", n, (int)E.size());
    for (auto [u, v] : E) printf("%d %d\n", u, v);
}
