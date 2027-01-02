#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 8 + 3;
    set<pair<int, int>> E;
    int s = rng() % n + 1, t;

    do t = rng() % n + 1;
    while (t == s);
    vector<int> perm(n);

    iota(perm.begin(), perm.end(), 1);
    shuffle(perm.begin(), perm.end(), rng);  // dam bao s di duoc moi dinh: cay tu s
    vector<int> order = {s};

    for (int x : perm)
        if (x != s) order.push_back(x);

    for (int i = 1; i < n; i++) E.insert({order[rng() % i], order[i]});
    int extra = rng() % 12;

    while (extra--) {
        int u = rng() % n + 1, v = rng() % n + 1;
        if (u != v) E.insert({u, v});
    }

    printf("%d %d %d %d\n", n, (int)E.size(), s, t);
    for (auto [u, v] : E) printf("%d %d\n", u, v);
}
