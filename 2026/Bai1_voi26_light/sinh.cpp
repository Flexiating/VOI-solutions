#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int s = rnd(1, 5), X = rnd(0, s), Y = s - X;
    if (rnd(0, 2) == 0) {
        X = 1;
        Y = 1;
        s = 2;
    }

    int n = rnd(max(s, 1), 7), q = rnd(1, 8);
    printf("%d %d %d %d\n", n, q, X, Y);
    for (int i = 1; i <= n; i++) printf("%d ", rnd(0, 2));
    puts("");

    while (q--) {
        int l = rnd(1, n - s + 1), r = rnd(l + s - 1, n);
        printf("%d %d\n", l, r);
    }
}
