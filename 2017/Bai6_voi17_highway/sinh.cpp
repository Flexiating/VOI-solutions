// Sinh hai do thi phang lien thong roi nhau: diem ngau nhien, them canh ngau nhien neu khong
// cat/cham sai, lap den khi lien thong.
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
vector<ll> X, Y;
vector<pair<int, int>> E;

ll orient(int a, int b, int c) {
    return (X[b] - X[a]) * (Y[c] - Y[a]) - (Y[b] - Y[a]) * (X[c] - X[a]);
}

bool onSeg(int a, int b, int i) {
    return orient(a, b, i) == 0 && min(X[a], X[b]) <= X[i] && X[i] <= max(X[a], X[b]) &&
           min(Y[a], Y[b]) <= Y[i] && Y[i] <= max(Y[a], Y[b]);
}

bool canAdd(int a, int b) {
    for (int i = 0; i < (int)X.size(); i++)
        if (i != a && i != b && onSeg(a, b, i)) return false;

    for (auto [p, q] : E) {
        if ((p == a && q == b) || (p == b && q == a)) return false;
        ll d1 = orient(a, b, p), d2 = orient(a, b, q), d3 = orient(p, q, a), d4 = orient(p, q, b);

        if (!d1 && !d2 && !d3 && !d4) {
            if (p == a || p == b || q == a || q == b) {
                int sh = (p == a || p == b) ? p : q, o1 = sh == p ? q : p, o2 = sh == a ? b : a;
                if ((X[o1] - X[sh]) * (X[o2] - X[sh]) + (Y[o1] - Y[sh]) * (Y[o2] - Y[sh]) > 0)
                    return false;

                continue;
            }
        }

        if (p == a || p == b || q == a || q == b) continue;

        if (((d1 >= 0 && d2 <= 0) || (d1 <= 0 && d2 >= 0)) &&
            ((d3 >= 0 && d4 <= 0) || (d3 <= 0 && d4 >= 0)))
            return false;
    }

    return true;
}

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int T = rnd(1, 3);
    printf("%d\n", T);

    while (T--) {
        while (true) {
            X.clear();
            Y.clear();
            E.clear();
            int na = rnd(2, 9), nb = rnd(2, 9), G = rnd(5, 10);
            set<pair<ll, ll>> used;

            while ((int)X.size() < na + nb) {
                ll x = rnd(0, G), y = rnd(0, G);
                if (used.insert({x, y}).second) {
                    X.push_back(x);
                    Y.push_back(y);
                }
            }

            vector<pair<int, int>> cand;
            for (int i = 0; i < na; i++)
                for (int j = i + 1; j < na; j++) cand.push_back({i, j});

            for (int i = na; i < na + nb; i++)
                for (int j = i + 1; j < na + nb; j++) cand.push_back({i, j});

            shuffle(cand.begin(), cand.end(), rng);
            int keep = rnd(1, cand.size());

            for (int t = 0; t < (int)cand.size(); t++) {
                auto [a, b] = cand[t];
                if (t < keep && canAdd(a, b)) E.push_back({a, b});
            }

            vector<int> p(na + nb);
            iota(p.begin(), p.end(), 0);
            function<int(int)> F = [&](int x) {
                return p[x] == x ? x : p[x] = F(p[x]);
            };

            for (auto [a, b] : E) p[F(a)] = F(b);
            bool ok = true;

            for (int i = 0; i < na; i++)
                if (F(i) != F(0)) ok = false;

            for (int i = na; i < na + nb; i++)
                if (F(i) != F(na)) ok = false;

            if (!ok) continue;
            vector<pair<int, int>> ea, eb;

            for (auto [a, b] : E)
                (a < na ? ea : eb).push_back(rng() % 2 ? make_pair(a, b) : make_pair(b, a));

            printf("%d %d\n", na, (int)ea.size());
            for (int i = 0; i < na; i++) printf("%lld %lld\n", X[i], Y[i]);
            for (auto [a, b] : ea) printf("%d %d\n", a + 1, b + 1);
            printf("%d %d\n", nb, (int)eb.size());
            for (int i = na; i < na + nb; i++) printf("%lld %lld\n", X[i], Y[i]);
            for (auto [a, b] : eb) printf("%d %d\n", a - na + 1, b - na + 1);
            break;
        }
    }
}
