// Da giac loi: bao loi cua cac diem ngau nhien (bo diem thang hang), a b la hai dinh ke nhau.
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    vector<pair<ll, ll>> h;
    while (true) {
        int k = rnd(3, 9);
        set<pair<ll, ll>> S;
        while ((int)S.size() < k) S.insert({rnd(-6, 6), rnd(-6, 6)});
        vector<pair<ll, ll>> p(S.begin(), S.end());
        auto cr = [](pair<ll, ll> o, pair<ll, ll> a, pair<ll, ll> b) {
            return (a.first - o.first) * (b.second - o.second) -
                   (a.second - o.second) * (b.first - o.first);
        };

        h.clear();
        for (int pass = 0; pass < 2; pass++) {
            size_t st = h.size();
            for (auto &q : p) {
                while (h.size() >= st + 2 && cr(h[h.size() - 2], h.back(), q) <= 0) h.pop_back();
                h.push_back(q);
            }

            h.pop_back();
            reverse(p.begin(), p.end());
        }

        if (h.size() < 3) continue;
        bool col = false;
        int m = h.size();

        for (int i = 0; i < m; i++)
            for (int j = i + 1; j < m; j++)
                for (int l = j + 1; l < m; l++)
                    if (cr(h[i], h[j], h[l]) == 0) col = true;

        if (!col) break;
    }

    int m = h.size(), s = rnd(0, m - 1);
    vector<pair<ll, ll>> out = {h[s], h[(s + 1) % m]};
    vector<pair<ll, ll>> rest;

    for (int i = 2; i < m; i++) rest.push_back(h[(s + i) % m]);
    shuffle(rest.begin(), rest.end(), rng);
    for (auto &q : rest) out.push_back(q);
    if (rng() % 2) swap(out[0], out[1]);
    printf("%d\n", m);
    for (auto &q : out) printf("%lld %lld\n", q.first, q.second);
    printf("%d %d %d %d\n", rnd(-8, 8), rnd(-8, 8), rnd(-8, 8), rnd(-8, 8));
}
