#include <bits/stdc++.h>
#define ll long long
#define str string
#define FOR(i, a, b) for (int i = (a), _b = (b); i <= _b; i++)
#define FOD(i, a, b) for (int i = (a), _b = (b); i < _b; i++)
#define REP(i, a, b) for (int i = (a), _b = (b); i >= _b; i--)
#define RED(i, a, b) for (int i = (a), _b = (b); i > _b; i--)
#define pb push_back
#define pii pair<int, int>
#define fi first
#define se second
#define all(x) (x).begin(), (x).end()
#define MASK(x) (1LL << (x))
#define endl '\n'
#define CL(a, x) memset(a, x, sizeof(a))

using namespace std;

const int N = 1e6 + 5;
const int MOD1 = 1e9 + 7, MOD2 = 1e9 + 696969;
const int INF = 1e9 + 7;
const int LOG = 30;
const int ALPHABET_SIZE = 26;
const int base = 256;
const int MAXN = 1e5 + 5;
const int M = 1e3 + 7;
const str NAME = "EFILL";

// Day tren da giac = chu vi - |ab| - canh dai nhat con lai (dinh xep theo goc quanh trong tam).
// Day tu nguon: cay Steiner nho nhat noi a, b, c, d. Ung vien (deu la do dai cua mot cay that, nen
// khong bao gio nho hon dap an):
//  - cay khung nho nhat cua 4 diem;
//  - diem Fermat cua 3 diem + canh tu diem con lai toi diem gan nhat;
//  - cay Steiner day du voi cap ghep (p, q)(r, s): dung Melzak - E, F la dinh tam giac deu dung
//  tren pq, rs;
//    diem Steiner s1 = giao cua EF voi duong tron ngoai tiep pqE, tuong tu s2. Thu ca 4 cach chon
//    phia cua E, F.
typedef long double ld;

struct Pt {
    ld x, y;
};

Pt operator+(Pt a, Pt b) {
    return {a.x + b.x, a.y + b.y};
}

Pt operator-(Pt a, Pt b) {
    return {a.x - b.x, a.y - b.y};
}

Pt operator*(Pt a, ld k) {
    return {a.x * k, a.y * k};
}

ld dist(Pt a, Pt b) {
    return sqrtl((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

Pt rot60(Pt v, int s) {
    ld c = 0.5L, sn = s * sqrtl(3.0L) / 2;
    return {v.x * c - v.y * sn, v.x * sn + v.y * c};
}

Pt eqApex(Pt p, Pt q, int s) {
    return p + rot60(q - p, s);
}  // dinh thu ba cua tam giac deu tren pq

// giao diem thu hai (khac E) cua duong thang tu F qua E voi duong tron ngoai tiep tam giac deu p q
// E
Pt steinerPoint(Pt p, Pt q, Pt E, Pt F) {
    Pt O = (p + q + E) * (1.0L / 3);
    ld R2 = (E.x - O.x) * (E.x - O.x) + (E.y - O.y) * (E.y - O.y);
    Pt d = E - F;
    ld A = d.x * d.x + d.y * d.y;

    if (A < 1e-18L) return E;
    Pt w = F - O;
    ld B = 2 * (w.x * d.x + w.y * d.y), C = w.x * w.x + w.y * w.y - R2;

    // t = 1 la mot nghiem (diem E); nghiem kia = C / (A * 1)
    ld t = C / A;
    return F + d * t;
}

int n;
vector<Pt> poly;
Pt a, b, c, d;

ld polygonWire() {
    Pt g{0, 0};
    for (auto &p : poly) g = g + p;
    g = g * (1.0L / n);
    vector<pair<ld, int>> ang;

    FOD(i, 0, n) ang.pb({atan2l(poly[i].y - g.y, poly[i].x - g.x), i});
    sort(all(ang));
    ld per = 0, mx = 0;

    FOD(i, 0, n) {
        int u = ang[i].se, v = ang[(i + 1) % n].se;
        ld L = dist(poly[u], poly[v]);
        per
            += L;

        bool isAB = (min(u, v) == 0 && max(u, v) == 1);  // a, b la hai dinh dau tien
        if (!isAB) mx = max(mx, L);
    }

    return per - dist(a, b) - mx;
}

ld mst(vector<Pt> P) {
    int k = P.size();
    vector<bool> in(k, false);
    vector<ld> best(k, 1e30L);

    best[0] = 0;
    ld s = 0;

    FOD(it, 0, k) {
        int u = -1;
        FOD(i, 0, k)
            if (!in[i] && (u < 0 || best[i] < best[u])) u = i;

        in[u] = true;
        s += best[u];

        FOD(i, 0, k)
            if (!in[i]) best[i] = min(best[i], dist(P[u], P[i]));
    }

    return s;
}

namespace sub1 {  // a, b, c, d thang hang: cay Steiner la doan noi hai diem xa nhau nhat
    bool check() {
        auto cr = [](Pt o, Pt p, Pt q) {
            return (p.x - o.x) * (q.y - o.y) - (p.y - o.y) * (q.x - o.x);
        };

        return fabsl(cr(a, b, c)) < 0.5L && fabsl(cr(a, b, d)) < 0.5L;
    }

    void solve() {
        vector<Pt> P = {a, b, c, d};
        ld mx = 0;

        FOD(i, 0, 4)
            FOD(j, 0, 4) mx = max(mx, dist(P[i], P[j]));

        cout << fixed << setprecision(2) << (double)(polygonWire() + mx) << endl;
    }
}

namespace sub4 {
    ld steiner() {
        vector<Pt> P = {a, b, c, d};
        ld best = mst(P);

        // diem Fermat cua 3 diem + canh toi diem con lai
        FOD(skip, 0, 4) {
            vector<Pt> T;
            FOD(i, 0, 4)
                if (i != skip) T.pb(P[i]);

            FOD(rot, 0, 3) {
                Pt p = T[rot], q = T[(rot + 1) % 3], r = T[(rot + 2) % 3];
                for (int s : {1, -1}) {
                    Pt E = eqApex(p, q, s), f = steinerPoint(p, q, E, r);
                    ld L = dist(f, p) + dist(f, q) + dist(f, r);
                    ld add = 1e30L;

                    for (auto &x : T) add = min(add, dist(P[skip], x));
                    add = min(add, dist(P[skip], f));
                    best = min(best, L + add);
                }
            }
        }

        // cay Steiner day du voi hai diem Steiner
        int pr[3][4] = {{0, 1, 2, 3}, {0, 2, 1, 3}, {0, 3, 1, 2}};

        FOD(t, 0, 3) {
            Pt p = P[pr[t][0]], q = P[pr[t][1]], r = P[pr[t][2]], s = P[pr[t][3]];
            for (int s1 : {1, -1})
                for (int s2 : {1, -1}) {
                    Pt E = eqApex(p, q, s1), F = eqApex(r, s, s2);
                    Pt x = steinerPoint(p, q, E, F), y = steinerPoint(r, s, F, E);
                    best =
                        min(best, dist(p, x) + dist(q, x) + dist(x, y) + dist(r, y) + dist(s, y));
                }
        }

        return best;
    }

    void solve() {
        cout << fixed << setprecision(2) << (double)(polygonWire() + steiner()) << endl;
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    if (fopen((NAME + ".inp").c_str(), "r")) {
        freopen((NAME + ".inp").c_str(), "r", stdin);
        freopen((NAME + ".out").c_str(), "w", stdout);
    }

    cin >> n;
    poly.resize(n);

    FOD(i, 0, n) {
        ll x, y;
        cin >> x >> y;
        poly[i] = {(ld)x, (ld)y};
    }

    a = poly[0];
    b = poly[1];
    ll xc, yc, xd, yd;
    cin >> xc >> yc >> xd >> yd;
    c = {(ld)xc, (ld)yc};
    d = {(ld)xd, (ld)yd};

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub4::solve();

    return 0;
}
