#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 9), r = rnd(1, n), p = rnd(1, 5), k = rng() % 3 ? rnd(1, 6) : rnd(51, 60);
    printf("%d %d %d %d\n", n, k, r, p);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) printf("%d ", rnd(1, 1000000));
        puts("");
    }

    while (k--) {
        for (int h = 0; h < p; h++) printf("%d %d ", rnd(1, n - r + 1), rnd(1, n - r + 1));
        puts("");
    }
}
