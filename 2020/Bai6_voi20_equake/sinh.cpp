#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(2, 9), c = rnd(1, 5);
    printf("%d %d\n", n, c);
    for (int i = 0; i < n; i++) printf("%d ", rnd(0, 12));
    puts("");

    for (int i = 2; i <= n; i++) {
        int u = rnd(1, i - 1);
        printf("%d %d %d\n", u, i, rnd(1, 9));
    }
}
