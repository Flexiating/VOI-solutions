#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 12);
    printf("%d\n", n);
    for (int i = 0; i < n; i++) printf("%d ", rnd(-10, 10));
    int m = rnd(1, 20);

    printf("\n%d\n", m);
    for (int i = 0; i < m; i++) printf("%d %d\n", rnd(1, n), rnd(1, n));
}
