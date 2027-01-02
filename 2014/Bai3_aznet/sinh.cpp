#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int T = rnd(1, 3);
    printf("%d\n", T);

    while (T--) {
        int n = rnd(2, 6);
        set<pair<int, int>> E;
        for (int i = 2; i <= n; i++) E.insert({rnd(1, i - 1), i});
        int extra = rnd(0, 6);

        while (extra-- && (int)E.size() < n * (n - 1) / 2 && (int)E.size() < 12) {
            int u = rnd(1, n), v = rnd(1, n);
            if (u != v) E.insert({min(u, v), max(u, v)});
        }

        printf("%d %d\n", n, (int)E.size());
        for (int i = 1; i < n; i++) printf("%d ", rnd(1, 20));
        puts("");
        for (int i = 1; i < n; i++) printf("%d ", rnd(1, 20));
        puts("");
        vector<pair<int, int>> v(E.begin(), E.end());

        shuffle(v.begin(), v.end(), rng);
        for (auto [x, y] : v) printf("%d %d %d\n", x, y, rnd(1, 2));
    }
}
