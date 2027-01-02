#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 10), k = rnd(1, 4), q = rnd(1, 8);
    printf("%d %d %d\n", n, k, q);
    for (int i = 1; i <= n; i++) printf("%d ", rnd(1, k));
    puts("");
    for (int i = 1; i <= k; i++) printf("%d ", rnd(1, 1000000000));
    puts("");
    for (int i = 2; i <= n; i++) printf("%d %d\n", rnd(1, i - 1), i);
    while (q--) printf("%d %d\n", rnd(1, n), rnd(1, k));
}
