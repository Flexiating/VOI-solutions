#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 6 + 2;
    set<pair<int, int>> E;
    int k = rng() % n + 2;
    vector<int> p(n);

    iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    k = min(k, n);
    for (int i = 0; i < k; i++) E.insert({p[i], p[(i + 1) % k]});
    int extra = rng() % 5;

    while (extra--) {
        int u = rng() % n + 1, v = rng() % n + 1;
        if (u != v) E.insert({u, v});
    }

    printf("%d %d\n", n, (int)E.size());
    vector<pair<int, int>> v(E.begin(), E.end());
    shuffle(v.begin(), v.end(), rng);
    for (auto [a, b] : v) printf("%d %d\n", a, b);
}
