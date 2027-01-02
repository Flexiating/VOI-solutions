#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 12), mv = rnd(1, 5), w = rnd(0, 4);
    printf("%d\n", n);
    for (int i = 1; i <= n; i++) printf("%d ", rnd(1, mv));
    puts("");

    for (int i = 1; i <= n; i++) {
        int l = rnd(1, n), r = min(n, l + rnd(0, w));
        printf("%d %d\n", l, r);
    }
}
