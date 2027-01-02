#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(2, 7), m = rnd(n - 1, 12), s = rnd(1, n), t;
    do t = rnd(1, n);
    while (t == s);
    vector<array<int, 4>> e;

    for (int i = 2; i <= n; i++)
        e.push_back({rnd(1, 2), rnd(1, i - 1), i, rnd(1, 20)});  // bao dam lien thong

    while ((int)e.size() < m) {
        int u = rnd(1, n), v;
        do v = rnd(1, n);
        while (v == u);
        e.push_back({rnd(1, 2), u, v, rnd(1, 20)});
    }

    shuffle(e.begin(), e.end(), rng);
    printf("%d %d %d %d\n", n, (int)e.size(), s, t);
    for (auto &x : e) printf("%d %d %d %d\n", x[0], x[1], x[2], x[3]);
}
