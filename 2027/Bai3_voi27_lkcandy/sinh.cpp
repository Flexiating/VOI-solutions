#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    puts("3");
    for (int t = 1; t <= 3; t++) {
        int n = rnd(1, 4), d = rnd(0, 2);
        printf("%d %d %d\n", n, rnd(1, 11), rnd(1, n));

        for (int i = 1; i <= n; i++) {
            int x = rnd(1, 5), y = rnd(1, 5), a = x + rnd(0, d), b = y + rnd(0, d);
            printf("%d %d %d %d\n", x, a, y, b);
        }
    }
}
