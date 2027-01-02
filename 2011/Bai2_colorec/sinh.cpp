#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int V = rnd(1, 3), n = rnd(4, min(25, (2 * V + 1) * (2 * V + 1)));
    set<pair<int, int>> s;
    while ((int)s.size() < n) s.insert({rnd(-V, V), rnd(-V, V)});
    printf("%d\n", n);
    for (auto [x, y] : s) printf("%d %d %d\n", x, y, rnd(1, 4));
}
