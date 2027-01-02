#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 6), b = rnd(1, n);
    printf("%d %d\n", n, b);
    for (int i = 0; i < n; i++) printf("%d ", rnd(0, 2) ? -1 : rnd(0, i));
    puts("");
}
