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
const str NAME = "CAMP";

// Cay Steiner Euclid cho K <= 10 diem tren duong tron (vi tri loi).
// 1) Voi moi tap con T: thu moi cay Steiner "day du" phang (la theo thu tu vong tron,
// Catalan(|T|-2) cau truc),
//    toi uu vi tri diem Steiner bang lap Weiszfeld (moi diem Steiner -> diem Fermat cua 3 lang
//    gieng).
// 2) DP tren tap con: cay Steiner = cac thanh phan day du noi voi nhau thanh cay:
//    f(S) = min f((S \ T) + {v}) + full(T), v thuoc T.
// Moi cay tinh duoc deu hop le, nen ket qua luon dung, chi khac nhau o do dai.
typedef pair<double, double> pt;

const double PI = 3.14159265359, RAD = 100;

int K;
pt P[12];
double A;

double dist(pt a, pt b) {
    return hypot(a.fi - b.fi, a.se - b.se);
}

struct tree {  // nut 0..m-1 la terminal (chi so goc), nut m.. la diem Steiner
    double len = 1e18;
    vector<int> term;
    vector<pt> stp;
    vector<pii> e;  // canh theo chi so cuc bo
};

tree best[1 << 10];

// sinh moi cay nhi phan co thu tu la l..r (la la vi tri trong T), tra ve danh sach canh (dinh am =
// Steiner)
int steinerId;

vector<vector<pii>> genTrees(int l, int r, vector<int> &rootOut, int base) {
    // tra ve cac cach; rootOut[i] = dinh goc cua cach thu i
    vector<vector<pii>> res;

    if (l == r) {
        res.pb({});
        rootOut.pb(l);
        return res;
    }

    FOR(m, l, r - 1) {
        vector<int> rl, rr;
        auto L = genTrees(l, m, rl, base), Rt = genTrees(m + 1, r, rr, base);

        FOD(i, 0, (int)L.size())
            FOD(j, 0, (int)Rt.size()) {
                vector<pii> e = L[i];
                // danh lai chi so Steiner cua cay phai cho khoi trung
                int off = 0;

                for (auto &x : L[i]) {
                    if (x.fi >= base) off = max(off, x.fi - base + 1);
                    if (x.se >= base) off = max(off, x.se - base + 1);
                }

                if (rl[i] >= base) off = max(off, rl[i] - base + 1);
                auto sh = [&](int x) {
                    return x >= base ? x + off : x;
                };

                int mxR = 0;
                for (auto &x : Rt[j]) {
                    e.pb({sh(x.fi), sh(x.se)});
                    if (x.fi >= base) mxR = max(mxR, x.fi - base + 1);
                    if (x.se >= base) mxR = max(mxR, x.se - base + 1);
                }

                if (rr[j] >= base) mxR = max(mxR, rr[j] - base + 1);
                int s = base + off + mxR;  // diem Steiner moi
                e.pb({s, rl[i]});
                e.pb({s, sh(rr[j])});
                res.pb(e);
                rootOut.pb(s);
            }
    }

    return res;
}

void optimize(int m, vector<pii> &e, vector<pt> &pos) {
    int tot = pos.size();
    vector<vector<int>> g(tot);

    for (auto [u, v] : e) {
        g[u].pb(v);
        g[v].pb(u);
    }

    FOR(it, 1, 800) {
        FOD(s, m, tot) {
            double sx = 0, sy = 0, sw = 0;
            for (int v : g[s]) {
                double d = max(dist(pos[s], pos[v]), 1e-9);
                sx += pos[v].fi / d;
                sy += pos[v].se / d;
                sw += 1 / d;
            }

            pos[s] = {sx / sw, sy / sw};
        }
    }
}

void fullTrees(int mask) {
    vector<int> t;
    FOD(i, 0, K)
        if (mask >> i & 1) t.pb(i);

    int m = t.size();
    tree &b = best[mask];

    if (m == 2) {
        b.len = dist(P[t[0]], P[t[1]]);
        b.term = t;
        b.e = {{0, 1}};

        return;
    }

    // goc la t[0], noi vao mot diem Steiner la goc cua cay nhi phan tren t[1..m-1]
    vector<int> roots;
    auto all_ = genTrees(1, m - 1, roots, m);

    FOD(i, 0, (int)all_.size()) {
        vector<pii> e = all_[i];
        e.pb({0, roots[i]});
        int tot = 0;

        for (auto [u, v] : e) tot = max({tot, u + 1, v + 1});
        vector<pt> pos(tot);
        FOD(j, 0, m) pos[j] = P[t[j]];
        pt c = {0, 0};
        FOD(j, 0, m) c.fi += pos[j].fi / m, c.se += pos[j].se / m;
        FOD(j, m, tot) pos[j] = c;
        optimize(m, e, pos);
        double len = 0;

        for (auto [u, v] : e) len += dist(pos[u], pos[v]);

        if (len < b.len) {
            b.len = len;
            b.term = t;
            b.e = e;
            b.stp = vector<pt>(pos.begin() + m, pos.end());
        }
    }
}

double f[1 << 10];
int choT[1 << 10], choV[1 << 10];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    if (fopen((NAME + ".inp").c_str(), "r")) {
        freopen((NAME + ".inp").c_str(), "r", stdin);
        freopen((NAME + ".out").c_str(), "w", stdout);
    }

    cin >> K;
    FOD(i, 0, K) {
        int al;
        cin >> al;
        P[i] = {RAD * cos(al * PI / 180), RAD * sin(al * PI / 180)};
    }

    cin >> A;
    int FULL = (1 << K) - 1;

    FOR(mask, 1, FULL)
        if (__builtin_popcount(mask) >= 2) fullTrees(mask);

    FOR(mask, 1, FULL) {
        if (__builtin_popcount(mask) == 1) {
            f[mask] = 0;
            continue;
        }

        f[mask] = 1e18;
        for (int T = mask; T; T = (T - 1) & mask) {
            if (__builtin_popcount(T) < 2) continue;

            FOD(v, 0, K)
                if (T >> v & 1) {
                    int rest = (mask ^ T) | (1 << v);
                    if (rest == mask) continue;
                    double val = f[rest] + best[T].len;

                    if (val < f[mask]) {
                        f[mask] = val;
                        choT[mask] = T;
                        choV[mask] = v;
                    }
                }
        }
    }

    // dung lai cay
    vector<pt> extra;
    vector<pii> edges;
    vector<int> st = {FULL};

    while (!st.empty()) {
        int mask = st.back();
        st.pop_back();
        if (__builtin_popcount(mask) == 1) continue;
        int T = choT[mask], v = choV[mask];

        tree &b = best[T];
        int m = b.term.size(), base = K + extra.size();
        for (auto s : b.stp) extra.pb(s);
        auto gid = [&](int x) {
            return x < m ? b.term[x] + 1 : base + (x - m) + 1;
        };

        for (auto [x, y] : b.e) edges.pb({gid(x), gid(y)});
        st.pb((mask ^ T) | (1 << v));
    }

    cout << extra.size() << endl;
    cout << fixed << setprecision(4);
    for (auto [x, y] : extra) cout << x << " " << y << endl;
    for (auto [u, v] : edges) cout << u << " " << v << endl;

    return 0;
}
