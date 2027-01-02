#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 6), V = rnd(2, 6);
    if ((V + 1) * (V + 1) < 2 * n) V = 4;
    set<pair<int, int>> used;

    printf("%d\n", n);
    while ((int)used.size() < 2 * n) {
        int x = rnd(-V, V), y = rnd(-V, V);
        if (used.insert({x, y}).second) printf("%d %d\n", x, y);
    }
}
