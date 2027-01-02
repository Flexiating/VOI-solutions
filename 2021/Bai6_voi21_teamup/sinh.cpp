#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(2, 9);
    vector<int> p(n + 1);
    printf("%d\n", n);

    for (int i = 1; i <= n; i++) {
        do p[i] = rnd(1, n);
        while (p[i] == i);
        printf("%d %d\n", p[i], rnd(1, 9));
    }

    int m = rnd(0, 6);
    vector<array<int, 3>> Q;

    for (int t = 0; t < 200 && (int)Q.size() < m; t++) {
        int u = rnd(1, n), v = rnd(1, n);
        if (u == v || u == p[v] || v == p[u]) continue;
        Q.push_back({u, v, rnd(1, 9)});
    }

    printf("%d\n", (int)Q.size());
    for (auto &q : Q) printf("%d %d %d\n", q[0], q[1], q[2]);
}
