#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(2, 7), C = rnd(1, 5);
    set<pair<int, int>> E;
    int want = rnd(1, n * (n - 1));

    while ((int)E.size() < want) {
        int u = rnd(1, n), v = rnd(1, n);
        if (u != v) E.insert({u, v});
    }

    printf("%d %d %d %d\n", n, (int)E.size(), rnd(1, n), rnd(1, 8));
    vector<pair<int, int>> v(E.begin(), E.end());
    shuffle(v.begin(), v.end(), rng);
    for (auto [a, b] : v) printf("%d %d %d\n", a, b, rnd(1, C));
}
