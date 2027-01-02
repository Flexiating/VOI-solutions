#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 12), q = rnd(1, 12);
    printf("%d %d\n", n, q);
    for (int i = 1; i <= n; i++) printf("%d ", rnd(0, 200000));
    puts("");
    for (int i = 2; i <= n; i++) printf("%d %d\n", rnd(1, i - 1), i);

    while (q--)
        printf("%d %d %d\n", rnd(1, n), rnd(1, n), rnd(1, 3) == 1 ? rnd(1, 200000) : rnd(1, 50));
}
