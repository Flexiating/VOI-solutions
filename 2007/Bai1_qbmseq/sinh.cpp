#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 12 + 1;
    printf("%d\n", n);

    for (int i = 0; i < n; i++) {
        long long k = rng() % 8 + 1;
        long long v = k * (k + 1) / 2;
        if (rng() % 4 == 0) v += rng() % 3;

        if (rng() % 10 == 0) {
            long long K = 14141;
            v = K * (K + 1) / 2;
        }

        printf("%lld\n", v);
    }
}
