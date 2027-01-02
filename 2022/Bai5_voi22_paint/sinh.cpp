// Sinh da giac loi co dung m dinh (theo chieu kim dong ho), khong cham nhau, co the long nhau.
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef pair<ll, ll> P;
mt19937 rng;

ll rnd(ll l, ll r) {
    return rng() % (r - l + 1) + l;
}

ll cr(P o, P a, P b) {
    return (a.first - o.first) * (b.second - o.second) -
           (a.second - o.second) * (b.first - o.first);
}

bool onSeg(P a, P b, P p) {
    return cr(a, b, p) == 0 && min(a.first, b.first) <= p.first &&
           p.first <= max(a.first, b.first) && min(a.second, b.second) <= p.second &&
           p.second <= max(a.second, b.second);
}

bool touch(P a, P b, P c, P d) {
    ll d1 = cr(a, b, c), d2 = cr(a, b, d), d3 = cr(c, d, a), d4 = cr(c, d, b);
    if (((d1 > 0 && d2 < 0) || (d1 < 0 && d2 > 0)) && ((d3 > 0 && d4 < 0) || (d3 < 0 && d4 > 0)))
        return true;

    return onSeg(a, b, c) || onSeg(a, b, d) || onSeg(c, d, a) || onSeg(c, d, b);
}

int main(int argc, char **argv) {
    rng.seed(atoi(argv[1]));
    ll W = rnd(10, 40), H = rnd(10, 40);
    int m = rnd(3, 5), want = rnd(1, 7), q = rnd(1, 8);
    vector<vector<P>> polys;

    for (int tries = 0; tries < 3000 && (int)polys.size() < want; tries++) {
        double cx = rnd(1, W - 1), cy = rnd(1, H - 1), r = rnd(1, 15);
        vector<double> ang(m);
        for (auto &a : ang) a = (rng() % 100000) / 100000.0 * 2 * M_PI;
        sort(ang.rbegin(), ang.rend());  // giam dan = chieu kim dong ho
        vector<P> p;

        for (double a : ang) p.push_back({llround(cx + r * cos(a)), llround(cy + r * sin(a))});
        bool ok = true;

        for (auto [x, y] : p)
            if (x <= 0 || x >= W || y <= 0 || y >= H) ok = false;

        for (int i = 0; i < m && ok; i++)
            if (cr(p[i], p[(i + 1) % m], p[(i + 2) % m]) >= 0) ok = false;  // loi ngat, kim dong ho

        for (int i = 0; i < m && ok; i++)
            for (int j = 0; j < m; j++)
                if (i != j && p[i] == p[j]) ok = false;

        for (auto &o : polys)
            for (int i = 0; i < m && ok; i++)
                for (int j = 0; j < m && ok; j++)
                    if (touch(p[i], p[(i + 1) % m], o[j], o[(j + 1) % m])) ok = false;

        if (ok) polys.push_back(p);
    }

    int n = polys.size();
    if (n == 0) {
        polys.push_back({{1, 1}, {1, 2}, {2, 1}});
        m = 3;
        n = 1;
    }

    printf("%lld %lld %d %d %d\n", W, H, n, m, q);
    for (auto &p : polys) {
        for (auto [x, y] : p) printf("%lld %lld ", x, y);
        puts("");
    }

    for (int t = 0; t < q;) {
        ll x = rnd(1, W - 1), y = rnd(1, H - 1);
        bool bad = false;

        for (auto &p : polys)
            for (int i = 0; i < m; i++)
                if (onSeg(p[i], p[(i + 1) % m], {x, y})) bad = true;

        if (!bad) {
            printf("%lld %lld\n", x, y);
            t++;
        }
    }
}
