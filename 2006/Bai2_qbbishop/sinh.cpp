#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 7 + 2;
    int m = rng() % (n + 1);
    set<pair<int, int>> b;

    while ((int)b.size() < m) b.insert({(int)(rng() % n) + 1, (int)(rng() % n) + 1});
    int p, q, s, t;

    do {
        p = rng() % n + 1;
        q = rng() % n + 1;
    } while (b.count({p, q}));

    do {
        s = rng() % n + 1;
        t = rng() % n + 1;
    } while (b.count({s, t}));

    printf("%d %d %d %d %d %d\n", n, m, p, q, s, t);
    for (auto [r, c] : b) printf("%d %d\n", r, c);
}
