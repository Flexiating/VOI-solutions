#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 12), q = rnd(1, 10), k = rnd(1, n);
    printf("%d %d\n", n, q);
    for (int i = 1; i <= n; i++) printf("%d ", rnd(1, k) * 1000000);
    puts("");

    while (q--) {
        int u = rnd(1, n), v = rnd(u, n);
        printf("%d %d\n", u, v);
    }
}
