#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int K = rng() % 5 + 1;
    int z, s, m, z0, s0, m0;

    do {
        z = rng() % 5;
        s = rng() % 5;
        m = rng() % 5;
        z0 = rng() % 5;
        s0 = rng() % 5;
        m0 = rng() % 5;
    } while (z >= z0 && s >= s0 && m >= m0);

    printf("%d\n%d %d %d %d %d %d\n", K, z, s, m, z0, s0, m0);
    int R = rng() % 5 + 1;
    set<array<int, 6>> rs;

    while ((int)rs.size() < R) {
        array<int, 6> r;
        for (auto &x : r) x = rng() % 3;
        rs.insert(r);
    }

    for (auto &r : rs) printf("%d %d %d %d %d %d\n", r[0], r[1], r[2], r[3], r[4], r[5]);
}
