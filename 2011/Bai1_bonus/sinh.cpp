#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 9), k = rnd((n + 2) / 3, n);
    printf("%d %d\n", n, k);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) printf("%d ", rnd(1, 1000));
        puts("");
    }
}
