#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 7 + 2, m = rng() % 16 + 1;
    printf("%d %d %d\n", n, m, (int)(rng() % n) + 1);

    for (int i = 0; i < m; i++) {
        int u = rng() % n + 1, v;
        do v = rng() % n + 1;
        while (v == u);
        printf("%d %d\n", u, v);
    }
}
