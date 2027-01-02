#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int k = rng() % 4 + 1, S = 1 << k;
    int p, q, u, v;

    do {
        p = rng() % S;
        q = rng() % S;
        u = rng() % S;
        v = rng() % S;
    } while (p == u && q == v);

    printf("%d %d %d %d %d\n", k, p, q, u, v);
}
