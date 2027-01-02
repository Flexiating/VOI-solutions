#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(2, 8);
    set<pair<int, int>> es;
    for (int i = 2; i <= n; i++) es.insert({rnd(1, i - 1), i});
    int extra = rnd(0, 6);

    while (extra--) {
        int a = rnd(1, n), b = rnd(1, n);
        if (a != b) es.insert({min(a, b), max(a, b)});
    }

    vector<pair<int, int>> e(es.begin(), es.end());
    shuffle(e.begin(), e.end(), rng);
    int m = e.size(), p = rnd(1, 6);
    vector<int> w(m + 1);

    printf("%d %d %d\n", n, m, p);
    for (int i = 1; i <= m; i++) {
        w[i] = rnd(2, 12);
        printf("%d %d %d\n", e[i - 1].first, e[i - 1].second, w[i]);
    }

    while (p--) {
        int t = rnd(1, m);
        printf("%d %d\n", t, rnd(1, w[t] - 1));
    }
}
