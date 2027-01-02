#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(2, 6), m = rnd(1, 11), W = rnd(1, 30);
    printf("%d %d\n", n, m);

    for (int i = 0; i < m; i++) {
        int u = rnd(1, n), v = rnd(1, n - 1);
        if (v >= u) v++;
        printf("%d %d %d\n", u, v, rnd(0, W));
    }
}
