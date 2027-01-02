#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int m = rnd(1, 5), n = rnd(1, 5), q = rnd(1, 10);
    printf("%d %d\n", m, n);

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) printf("%d ", rnd(1, 9));
        puts("");
    }

    printf("%d\n", q);
    while (q--) {
        if (rnd(0, 1))
            printf("0 %d %d\n", rnd(0, 7), rnd(0, 7));
        else {
            int u = rnd(1, m), v = rnd(1, n);
            printf("1 %d %d %d %d\n", u, v, rnd(u, m), rnd(v, n));
        }
    }
}
