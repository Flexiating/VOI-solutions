#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(2, 6), d = rnd(n > 4 ? 2 : 1, n), k = rnd(1, 4), v = rnd(1, 20);
    printf("%d %d %d\n", n, k, d);

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) printf("%d ", rnd(0, v));
        puts("");
    }
}
