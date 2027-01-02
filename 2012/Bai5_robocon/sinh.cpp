#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(2, 7);
    set<pair<int, int>> s;
    int k = rnd(0, n * n / 3);

    while ((int)s.size() < k) {
        int u = rnd(1, n), v = rnd(1, n);
        if ((u == 1 && v == 1) || (u == 1 && v == n)) continue;
        s.insert({u, v});
    }

    printf("%d %d\n", n, k);
    for (auto [u, v] : s) printf("%d %d\n", u, v);
}
