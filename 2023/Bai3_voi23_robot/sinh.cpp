#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int W = rnd(1, 5), L = rnd(2, 30), n = rnd(1, min(6, W * L)), q = rnd(1, 15);
    set<pair<int, int>> S;
    while ((int)S.size() < n) S.insert({rnd(1, W), rnd(1, L)});
    vector<pair<int, int>> Q;
    auto cur = S;

    for (int i = 0; i < q; i++) {
        pair<int, int> p;
        do p = {rnd(1, W), rnd(1, L)};
        while (cur.size() == 1 && cur.count(p));

        if (cur.count(p))
            cur.erase(p);
        else
            cur.insert(p);

        Q.push_back(p);
    }

    printf("%d %d %d %d\n", W, L, n, q);
    for (auto [r, c] : S) printf("%d %d\n", r, c);
    for (auto [r, c] : Q) printf("%d %d\n", r, c);
}
