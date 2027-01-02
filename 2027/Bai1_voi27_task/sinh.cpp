#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    int seed = atoi(argv[1]);
    mt19937 rng(seed);
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n, L, R;  // can co so ngay d: d * L <= n <= d * R
    while (true) {
        n = rnd(1, 14);
        L = rnd(1, n);
        R = rnd(L, n);
        if (seed % 3 == 0) R = n;  // dang cua subtask 1
        bool ok = false;

        for (int d = 1; d <= n; d++) ok |= d * L <= n && n <= d * R;
        if (ok) break;
    }

    printf("%d %d %d\n", n, L, R);
    for (int i = 1; i <= n; i++) printf("%d ", seed % 3 == 0 ? rnd(1, 10) : rnd(-10, 10));
    puts("");
}
