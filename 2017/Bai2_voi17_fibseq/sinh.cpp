#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int T = rnd(1, 10);
    printf("%d\n", T);

    while (T--) {
        int n = rnd(1, 14);
        printf("%d %d %d\n", n, rnd(1, 60), rnd(1, n));
    }
}
