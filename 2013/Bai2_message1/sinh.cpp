#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int T = rnd(1, 3);
    printf("%d\n", T);

    while (T--) {
        int M = rnd(1, 6), N = rnd(1, 6), a = rnd(1, 3);
        printf("%d %d\n", M, N);

        for (int t = 0; t < 2; t++)
            for (int i = 0; i < M; i++) {
                for (int j = 0; j < N; j++) putchar('a' + rnd(0, a - 1));
                puts("");
            }
    }
}
