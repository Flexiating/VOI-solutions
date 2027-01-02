// Sinh: tam thep = da giac loi ngau nhien (bao loi diem ngau nhien), khuon = da giac loi nho ben
// trong, theo chieu kim dong ho. Loai bo neu duong thang hai canh khong ke nhau cua khuon cat nhau
// ben trong tam thep hoac khuon cham bien tam thep.
#include <bits/stdc++.h>

using namespace std;
typedef long double ld;
typedef pair<ld, ld> P;

ld cr(P o, P a, P b) {
    return (a.first - o.first) * (b.second - o.second) -
           (a.second - o.second) * (b.first - o.first);
}

vector<P> hull(vector<P> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    if (p.size() < 3) return {};
    vector<P> h(2 * p.size());
    int k = 0;

    for (size_t i = 0; i < p.size(); i++) {
        while (k >= 2 && cr(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }

    for (int i = p.size() - 2, t = k + 1; i >= 0; i--) {
        while (k >= t && cr(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }

    h.resize(k - 1);
    reverse(h.begin(), h.end());
    return h;
}  // chieu kim dong ho

bool inside(const vector<P> &S, P x, ld eps) {
    int n = S.size();
    for (int i = 0; i < n; i++)
        if (cr(S[i], S[(i + 1) % n], x) > -eps) return false;

    return true;
}

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    while (true) {
        vector<P> a;
        int k = rng() % 5 + 3;
        for (int i = 0; i < k; i++) a.push_back({(ld)(rng() % 21), (ld)(rng() % 21)});
        auto S = hull(a);

        if (S.size() < 3) continue;
        vector<P> b;
        int q = rng() % 4 + 3;

        for (int i = 0; i < q; i++)
            b.push_back({(ld)(rng() % 15 + 3) + (rng() % 2) * 0.5L,
                         (ld)(rng() % 15 + 3) + (rng() % 2) * 0.5L});

        auto Mo = hull(b);
        if (Mo.size() < 3 || Mo.size() > 6) continue;
        bool ok = true;

        for (auto &p : Mo)
            if (!inside(S, p, 1e-6)) ok = false;

        if (!ok) continue;
        int m = Mo.size();

        for (int i = 0; i < m && ok; i++)
            for (int j = 0; j < m && ok; j++) {
                if (i == j || (i + 1) % m == j || (j + 1) % m == i) continue;
                P a1 = Mo[i], a2 = Mo[(i + 1) % m], b1 = Mo[j], b2 = Mo[(j + 1) % m];
                ld den = (a2.first - a1.first) * (b2.second - b1.second) -
                         (a2.second - a1.second) * (b2.first - b1.first);

                if (fabsl(den) < 1e-12) continue;
                ld t = ((b1.first - a1.first) * (b2.second - b1.second) -
                        (b1.second - a1.second) * (b2.first - b1.first)) /

                       den;

                P x = {a1.first + t * (a2.first - a1.first),
                       a1.second + t * (a2.second - a1.second)};

                if (inside(S, x, -1e-6)) ok = false;
            }

        if (!ok) continue;
        printf("%d\n", (int)S.size());
        for (auto &p : S) printf("%.1Lf %.1Lf\n", p.first, p.second);
        printf("%d\n", m);
        for (auto &p : Mo) printf("%.1Lf %.1Lf\n", p.first, p.second);

        return 0;
    }
}
