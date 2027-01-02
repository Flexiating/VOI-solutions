#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 6), S = rnd(1, 40);
    printf("%d %d\n", n, S);
    for (int i = 1; i <= n; i++) printf("%d %d %d\n", rnd(1, 4), rnd(1, 9), rnd(1, 20));
    for (int i = 2; i <= n; i++) printf("%d %d\n", rnd(1, i - 1), i);
}
