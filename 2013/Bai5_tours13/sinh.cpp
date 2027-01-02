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
        int n = rnd(2, 8), m = rnd(1, 20);
        printf("%d %d\n", n, m);

        for (int i = 0; i < m; i++) {
            int u = rnd(1, n), v;
            do v = rnd(1, n);
            while (v == u);
            printf("%d %d %d\n", u, v, rnd(1, 20));
        }
    }
}
