#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 12), m = rnd(1, n), k = rnd(1, 4);
    string L = "AXTG";
    printf("%d %d %d\n", n, m, k);
    for (int i = 0; i < n; i++) putchar(L[rnd(0, 3)]);
    puts("");

    while (k--) {
        for (int i = 0; i < m; i++) putchar(L[rnd(0, 3)]);
        puts("");
    }
}
