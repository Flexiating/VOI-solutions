#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int Q = rnd(1, 3);
    printf("%d\n", Q);

    while (Q--) {
        int m = rnd(1, 7), n = rnd(1, 7);
        printf("%d %d\n", m, n);

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) printf("%d ", rnd(1, 30));
            puts("");
        }
    }
}
