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
        int n = rnd(3, 9), s = rnd(2, min(n, 4)), w = rnd(0, 4), m = rnd(1, 3);
        set<int> hs;
        while ((int)hs.size() < n) hs.insert(rnd(1, 15));
        vector<int> h(hs.begin(), hs.end());

        shuffle(h.begin(), h.end(), rng);
        int lo = rnd(1, 20 * m), hi = lo + rnd(0, 60 * m);
        printf("%d %d %d %d %d %d\n", n, s, w, m, lo, hi);
        for (int x : h) printf("%d ", x);
        puts("");
    }
}
