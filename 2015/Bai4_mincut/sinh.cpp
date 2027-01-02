#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int m = rnd(1, 8), n = rnd(1, 8);
    if (m * n == 1) n = 2;
    int k = rnd(1, m * n), V = rng() % 2 ? 3 : 1000000;

    printf("%d %d %d\n", m, n, k);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) printf("%d ", rnd(0, V));
        puts("");
    }

    while (k--) {
        int x, y, u, v;
        do {
            x = rnd(1, m);
            u = rnd(1, m);
            y = rnd(1, n);
            v = rnd(1, n);
            if (x > u) swap(x, u);
            if (y > v) swap(y, v);
        } while (x == u && y == v);

        printf("%d %d %d %d\n", x, y, u, v);
    }
}
