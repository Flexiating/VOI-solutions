#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 6), q = rnd(1, 8), mode = rnd(0, 2);
    printf("%d %d\n", n, q);
    for (int i = 1; i <= n; i++) printf("%d ", rnd(1, 10));
    puts("");
    for (int i = 1; i <= n; i++) printf("%d ", mode == 0 ? 1 : rnd(1, 5));
    puts("");

    while (q--) {
        int t = rnd(1, 2), M = rnd(1, 120), K = rnd(1, 7);
        if (t == 1)
            printf("1 %d %d %d\n", M, K, rnd(1, 6));
        else
            printf("2 %d %d\n", M, K);
    }
}
