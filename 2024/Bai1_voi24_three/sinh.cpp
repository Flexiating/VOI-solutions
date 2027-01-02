#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](long long l, long long r) {
        return (long long)(rng() % (r - l + 1)) + l;
    };

    int T = rnd(1, 2);
    printf("%d\n", T);

    while (T--) {
        int n = rnd(3, 12);
        vector<pair<int, int>> cells;

        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++) cells.push_back({i, j});

        shuffle(cells.begin(), cells.end(), rng);
        int m = rnd(3, min(25, n * n)), q = rnd(1, 6);
        printf("%d %d %d\n", n, m, q);

        for (int i = 0; i < m; i++)
            printf("%d %d %lld\n", cells[i].first, cells[i].second, rnd(1, 20));

        while (q--)
            printf("%lld %lld\n", rnd(1, m),
                   rnd(0, 1) ? rnd(1, 30) : rnd(1, 1000000000000000000LL));
    }
}
