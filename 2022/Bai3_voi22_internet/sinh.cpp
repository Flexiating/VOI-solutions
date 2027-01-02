#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    while (true) {
        int n = rnd(2, 12), s = rnd(1, 6), mx = rnd(3, 30);
        set<pair<int, int>> P;
        while ((int)P.size() < n) P.insert({rnd(0, mx), rnd(0, mx)});
        vector<pair<int, int>> v(P.begin(), P.end());

        shuffle(v.begin(), v.end(), rng);
        // dem so thanh phan
        vector<int> p(n);

        iota(p.begin(), p.end(), 0);
        function<int(int)> f = [&](int u) {
            return p[u] == u ? u : p[u] = f(p[u]);
        };

        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (abs(v[i].first - v[j].first) + abs(v[i].second - v[j].second) <= s)
                    p[f(i)] = f(j);

        int comp = 0;
        for (int i = 0; i < n; i++)
            if (f(i) == i) comp++;

        if (comp < 2) continue;
        printf("%d %d %d\n", n, s, rnd(1, comp - 1));
        for (auto [a, b] : v) printf("%d %d\n", a, b);
        break;
    }
}
