#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int T = rnd(1, 5);
    printf("%d\n", T);

    while (T--) {
        int m = rnd(1, 12), n = rnd(1, 14);
        bool one = rng() % 4 == 0;
        printf("%d %d\n", m, n);

        for (int i = 0; i < n; i++) {
            int x = one ? 1 : rnd(1, m), y = rnd(x, m);
            printf("%d %d\n", x, y);
        }
    }
}
