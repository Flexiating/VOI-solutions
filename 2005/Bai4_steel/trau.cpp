// Trau: thu moi thu tu cat (M nho), cat da giac hien tai bang nua mat phang va cong do dai doan cat
// that su.
#include <bits/stdc++.h>

using namespace std;
typedef long double ld;
typedef pair<ld, ld> P;

vector<P> clip(const vector<P> &poly, P a, P b,
               ld &cut) {  // giu phia ben phai cua a->b (khuon theo chieu kim dong ho)
    auto side = [&](P p) {
        return (b.first - a.first) * (p.second - a.second) -
               (b.second - a.second) * (p.first - a.first);
    };

    vector<P> res, on;
    int n = poly.size();

    for (int i = 0; i < n; i++) {
        P p = poly[i], q = poly[(i + 1) % n];
        ld sp = side(p), sq = side(q);
        if (sp <= 1e-12) res.push_back(p);
        if (fabsl(sp) <= 1e-12) on.push_back(p);

        if ((sp < -1e-12 && sq > 1e-12) || (sp > 1e-12 && sq < -1e-12)) {
            ld t = sp / (sp - sq);
            P x = {p.first + t * (q.first - p.first), p.second + t * (q.second - p.second)};
            res.push_back(x);
            on.push_back(x);
        }
    }

    cut = 0;
    for (auto &x : on)
        for (auto &y : on) cut = max(cut, hypotl(x.first - y.first, x.second - y.second));

    return res;
}

int main() {
    int n;
    cin >> n;
    vector<P> S(n);

    for (auto &p : S) cin >> p.first >> p.second;
    int m;
    cin >> m;
    vector<P> Mo(m);

    for (auto &p : Mo) cin >> p.first >> p.second;
    vector<int> ord(m);
    iota(ord.begin(), ord.end(), 0);
    ld best = 1e18;

    do {
        vector<P> cur = S;
        ld tot = 0;

        for (int e : ord) {
            ld c;
            cur = clip(cur, Mo[e], Mo[(e + 1) % m], c);
            tot += c;
        }

        best = min(best, tot);
    } while (next_permutation(ord.begin(), ord.end()));

    printf("%.4f\n", (double)best);
}
