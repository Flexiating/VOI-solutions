#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 8), q = rnd(1, 6), m = rnd(1, 6);
    printf("%d %d\n", n, q);

    for (int i = 1; i <= n; i++) {
        int a = rnd(1, m);
        printf("%d %c\n", a, rnd(0, 1) ? 'L' : 'R');
    }

    while (q--) printf("%d\n", rnd(1, n));
}
