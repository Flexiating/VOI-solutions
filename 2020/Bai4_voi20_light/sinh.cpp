#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int m = rnd(1, 3), n = rnd(1, 4), k = rnd(1, min(7, m * n));
    // tao loi giai co the dat duoc mot nua so lan
    printf("%d %d %d\n", m, n, k);

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) printf("%d ", rnd(0, 2));
        puts("");
    }

    set<pair<int, int>> used;
    vector<pair<int, int>> all;

    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) all.push_back({i, j});

    if (rnd(0, 1)) {
        all.erase(all.begin());
        all.insert(all.begin(), {1, 1});
    }

    shuffle(all.begin() + 1, all.end(), rng);
    for (int t = 0; t < k; t++) {
        auto [r, c] = all[t];
        printf("%d %d %d %d\n", r, c, rnd(r, m), rnd(c, n));
    }
}
