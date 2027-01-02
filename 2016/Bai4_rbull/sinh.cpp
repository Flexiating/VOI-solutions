#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int m = rnd(1, 9), n = rnd(1, 9), p = rnd(5, 50);
    printf("%d %d\n", m, n);

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) putchar(rnd(1, 100) <= p ? '*' : '.');
        puts("");
    }
}
