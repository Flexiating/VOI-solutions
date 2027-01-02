#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 10), M = rnd(1, 15);
    printf("%d\n", n);

    for (int i = 0; i < n; i++) {
        int l = rnd(1, M), r = rnd(l, M);
        printf("%d %d %d\n", l, r, rnd(-10, 10));
    }
}
