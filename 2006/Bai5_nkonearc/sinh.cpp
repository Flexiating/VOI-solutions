// Sinh do thi hau nhu thong suot nhung khong thong suot: chuoi thanh phan, moi thanh phan la mot
// chu trinh, them canh xuoi.
#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 7 + 2;
    vector<int> p(n);

    iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    int k = rng() % (n - 1) + 2;

    if (k > n) k = n;
    vector<int> cut = {0};
    set<int> cs;

    while ((int)cs.size() < k - 1) cs.insert(rng() % (n - 1) + 1);
    for (int x : cs) cut.push_back(x);
    cut.push_back(n);
    set<pair<int, int>> E;

    for (size_t c = 0; c + 1 < cut.size(); c++) {
        int L = cut[c], R = cut[c + 1];
        if (R - L > 1)
            for (int i = L; i < R; i++) E.insert({p[i], p[i + 1 < R ? i + 1 : L]});

        if (c + 2 < cut.size())
            E.insert({p[rng() % (R - L) + L], p[cut[c + 1] + rng() % (cut[c + 2] - cut[c + 1])]});
    }

    int extra = rng() % 4;
    while (extra--) {
        int a = rng() % n, b = rng() % n;
        int ca = upper_bound(cut.begin(), cut.end(), a) - cut.begin(),
            cb = upper_bound(cut.begin(), cut.end(), b) - cut.begin();

        if (a != b && ca <= cb) E.insert({p[a], p[b]});
    }

    printf("%d %d\n", n, (int)E.size());
    for (auto [u, v] : E) printf("%d %d\n", u, v);
}
