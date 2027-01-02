#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 30), k = rnd(1, n), mv = rnd(1, 300), L = rnd(0, mv), R = rnd(L, 400);
    printf("%d %d %d %d\n", n, k, L, R);
    for (int i = 0; i < n; i++) printf("%d ", rnd(0, mv));
    puts("");
}
