#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int m = rnd(1, 4), n = rnd(1, 7);
    if (m * n > 16) n = 16 / m;
    printf("%d %d\n", m, n);
    int t = rnd(0, 2);

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            int v = t == 0   ? rnd(-2, 2)
                    : t == 1 ? (1 << rnd(0, 2)) * (rnd(0, 3) ? 1 : 3)
                             : rnd(0, 2);

            printf("%d ", v);
        }

        puts("");
    }
}
