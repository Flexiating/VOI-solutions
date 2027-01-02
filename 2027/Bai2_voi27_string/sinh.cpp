#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 9), q = rnd(1, 20), k = rnd(1, 3), t = 0;
    printf("%d %d\n", n, q);
    for (int i = 1; i <= n; i++) putchar('a' + rnd(0, k));
    puts("");

    for (int i = 1; i <= q; i++) {
        if (i < q && rnd(0, 1)) {
            int l = rnd(1, n), r = rnd(l, n);
            printf("1 %d %d %d %c\n", rnd(0, t), l, r, 'a' + rnd(0, k));
            t++;
        } else
            printf("2 %d\n", rnd(1, t + 1));
    }
}
