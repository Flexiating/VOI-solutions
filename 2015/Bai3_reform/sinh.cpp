#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 8);
    set<pair<int, int>> E;
    int want = rnd(0, n * (n - 1) / 2);

    if (rng() % 2)
        for (int i = 2; i <= n; i++)
            if (rng() % 5) E.insert({rnd(1, i - 1), i});

    while ((int)E.size() < want && rng() % 4) {
        int u = rnd(1, n), v = rnd(1, n);
        if (u != v) E.insert({min(u, v), max(u, v)});
    }

    printf("%d %d\n", n, (int)E.size());
    for (auto [u, v] : E)
        if (rng() % 2)
            printf("%d %d\n", u, v);
        else
            printf("%d %d\n", v, u);
}
