#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int T = rnd(1, 2);
    printf("%d\n", T);

    while (T--) {
        int n = rnd(2, 6);
        set<pair<int, int>> E;
        for (int i = 2; i <= n; i++) E.insert({rnd(1, i - 1), i});
        int extra = rnd(0, 5);

        while (extra-- && (int)E.size() < min(12, n * (n - 1) / 2)) {
            int a = rnd(1, n), b = rnd(1, n);
            if (a != b) E.insert({min(a, b), max(a, b)});
        }

        int m = E.size(), q = rnd(1, 4);
        printf("%d %d %d\n", n, m, q);
        vector<pair<int, int>> v(E.begin(), E.end());

        shuffle(v.begin(), v.end(), rng);
        for (auto [a, b] : v) printf("%d %d %d\n", a, b, rnd(1, 4));

        while (q--) {
            int s = rnd(0, 3);
            printf("%d %d", rnd(1, m), s);
            while (s--) printf(" %d %d", rnd(1, m), rnd(1, 4));
            puts("");
        }
    }
}
