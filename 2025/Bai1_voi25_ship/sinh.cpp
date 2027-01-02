#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(2, 8), k = rnd(1, 12);
    printf("%d\n", n);
    for (int i = 1; i <= n; i++) printf("%d ", rnd(0, 20));
    puts("");
    for (int i = 2; i <= n; i++) printf("%d %d\n", rnd(1, i - 1), i);
    printf("%d\n", k);

    while (k--) {
        int u = rnd(1, n), v = rnd(1, n);
        while (v == u) v = rnd(1, n);
        if (rnd(0, 2) == 0) u = 1;
        printf("%d %d\n", u, v);
    }
}
