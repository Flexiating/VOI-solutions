// Sinh da giac "bieu do cot" don gian (x don dieu), dung 4k dinh, xao tron thu tu dinh.
#include <bits/stdc++.h>

using namespace std;
mt19937 rng;

int rnd(int l, int r) {
    return rng() % (r - l + 1) + l;
}

int main(int argc, char **argv) {
    rng.seed(atoi(argv[1]));
    int n = rnd(1, 3), d = rnd(0, 6);
    bool rect = rnd(0, 2) == 0;

    printf("%d %d\n", n, d);
    for (int s = 0; s < n; s++) {
        int k = rect ? 1 : rnd(1, 3);
        vector<int> a(k + 1);
        a[0] = rnd(-8, 0);
        for (int j = 1; j <= k; j++) a[j] = a[j - 1] + rnd(1, 3);
        vector<int> lo(k), hi(k);

        for (int j = 0; j < k; j++) {
            while (true) {
                if (j == 0) {
                    lo[j] = rnd(-8, 4);
                    hi[j] = lo[j] + rnd(1, 5);
                    break;
                }

                lo[j] = rnd(lo[j - 1] - 3, hi[j - 1] - 1);
                hi[j] = rnd(max(lo[j], lo[j - 1]) + 1,
                            max(lo[j], lo[j - 1]) + 5);  // luon chong len cot truoc

                if (lo[j] != lo[j - 1] && hi[j] != hi[j - 1] &&
                    max(lo[j], lo[j - 1]) < min(hi[j], hi[j - 1]))
                    break;
            }
        }

        vector<pair<int, int>> p = {{a[0], lo[0]}, {a[0], hi[0]}};
        for (int j = 1; j < k; j++) {
            p.push_back({a[j], hi[j - 1]});
            p.push_back({a[j], hi[j]});
            p.push_back({a[j], lo[j - 1]});
            p.push_back({a[j], lo[j]});
        }

        p.push_back({a[k], lo[k - 1]});
        p.push_back({a[k], hi[k - 1]});

        if (rnd(0, 1))
            for (auto &[x, y] : p) swap(x, y);

        shuffle(p.begin(), p.end(), rng);
        int r[3] = {90, 180, 270};
        printf("%d %d\n", (int)p.size(), r[rnd(0, 2)]);
        for (auto [x, y] : p) printf("%d %d\n", x, y);
    }
}
