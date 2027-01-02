#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 5), mx = rnd(2, 25);
    vector<array<int, 4>> R;
    set<pair<int, int>> S;

    for (int i = 0; i < n; i++) {
        int l = rnd(1, mx - 1), r = rnd(l + 1, mx), b = rnd(1, mx - 1), t = rnd(b + 1, mx);
        R.push_back({l, b, r, t});

        for (int x = l; x <= r; x++)
            for (int y = b; y <= t; y++) S.insert({x, y});
    }

    printf("%d %d\n", n, rnd(1, S.size()));
    for (auto &a : R) printf("%d %d %d %d\n", a[0], a[1], a[2], a[3]);
}
