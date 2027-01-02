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
const str NAME = "PAINT";

// Cac da giac khong cat nhau nhung co the long nhau -> cay long nhau. Vung chua diem nam trong da
// giac c (hoac bang ve, c = 0): dien tich = dt(c) - tong dt cac con truc tiep cua c. Tim c: quet
// doc theo x, giu cac canh dang cat duong quet sap theo y (tai x + epsilon). Canh ngay phia tren
// diem: thuoc chuoi tren cua P -> diem trong P; thuoc chuoi duoi cua P -> diem nam trong cha cua P.
// Cha cua da giac tinh luc gap dinh trai nhat cua no (bo qua canh cua chinh no).
typedef __int128 i128;
int n, m, q;
ll W, H;
vector<vector<pair<ll, ll>>> poly;
vector<ll> area2;  // 2 * dien tich
vector<ll> qx, qy;

ll twiceArea(const vector<pair<ll, ll>> &p) {
    ll s = 0;
    int k = p.size();

    FOD(i, 0, k) {
        auto [x1, y1] = p[i];
        auto [x2, y2] = p[(i + 1) % k];
        s += x1 * y2 - x2 * y1;
    }

    return llabs(s);
}

bool inside(const vector<pair<ll, ll>> &p, ll x,
            ll y) {  // diem khong nam tren canh; da giac theo chieu kim dong ho
    int k = p.size();
    FOD(i, 0, k) {
        auto [x1, y1] = p[i];
        auto [x2, y2] = p[(i + 1) % k];
        if ((x2 - x1) * (y - y1) - (y2 - y1) * (x - x1) > 0) return false;
    }

    return true;
}

void printHalf(ll t) {
    cout << t / 2 << (t % 2 ? ".5" : ".0") << endl;
}

namespace sub2 {  // n, Q <= 2000: kiem tra truc tiep
    bool check() {
        return (ll)n * max(n, q) <= 4000000;
    }

    void solve() {
        // cha = da giac nho nhat chua mot dinh cua no
        vector<int> par(n + 1, 0);
        vector<ll> childSum(n + 1, 0);

        FOR(i, 1, n) {
            int best = 0;
            FOR(j, 1, n)
                if (j != i && inside(poly[j], poly[i][0].fi, poly[i][0].se) &&
                    (best == 0 || area2[j] < area2[best]))
                    best = j;

            par[i] = best;
            childSum[best] += area2[i];
        }

        FOD(t, 0, q) {
            int best = 0;
            FOR(j, 1, n)
                if (inside(poly[j], qx[t], qy[t]) && (best == 0 || area2[j] < area2[best]))
                    best = j;

            printHalf(area2[best] - childSum[best]);
        }
    }
}

namespace sub4 {
    struct Edge {
        ll x1, y1, x2, y2;
        int owner;
        bool upper;
    };

    vector<Edge> E;
    ll curX;

    // so sanh y tai curX + epsilon: (y tai curX, roi do doc)
    bool lessEdge(int a, int b) {
        if (a == b) return false;
        const Edge &A = E[a], &B = E[b];
        ll da = A.x2 - A.x1, db = B.x2 - B.x1;

        i128 ya = (i128)A.y1 * da + (i128)(A.y2 - A.y1) * (curX - A.x1);  // y_A * da
        i128 yb = (i128)B.y1 * db + (i128)(B.y2 - B.y1) * (curX - B.x1);
        i128 l = ya * db, r = yb * da;
        if (l != r) return l < r;
        i128 sa = (i128)(A.y2 - A.y1) * db, sb = (i128)(B.y2 - B.y1) * da;
        if (sa != sb) return sa < sb;

        return a < b;
    }

    struct Cmp {
        bool operator()(int a, int b) const {
            return lessEdge(a, b);
        }
    };

    void solve() {
        // ca chi so canh, ca diem truy van (canh ngang gia) deu dung chung mang E
        vector<int> par(n + 1, 0);
        vector<ll> childSum(n + 1, 0);

        // su kien: (x, loai, id) loai 0 = xoa canh, 1 = them canh, 2 = tim cha da giac, 3 = truy
        // van diem
        vector<tuple<ll, int, int>> ev;

        FOR(i, 1, n) {
            auto &p = poly[i];
            ll lx = LLONG_MAX;
            int li = 0;

            FOD(j, 0, m) {
                auto [xa, ya] = p[j];
                auto [xb, yb] = p[(j + 1) % m];

                if (xa < lx) {
                    lx = xa;
                    li = j;
                }

                if (xa == xb) continue;  // canh dung khong anh huong
                bool up = xa < xb;       // chieu kim dong ho: di trai -> phai la chuoi tren

                if (xa > xb) {
                    swap(xa, xb);
                    swap(ya, yb);
                }

                E.pb({xa, ya, xb, yb, i, up});
                int id = E.size() - 1;
                ev.pb({xa, 1, id});
                ev.pb({xb, 0, id});
            }

            ev.pb({lx, 2, i});
            (void)li;
        }

        vector<ll> ans(q);
        FOD(t, 0, q) ev.pb({qx[t], 3, t});
        sort(all(ev));
        set<int, Cmp> st;
        vector<set<int, Cmp>::iterator> handle(
            E.size());  // xoa bang iterator: sau dinh phai thu tu hai canh co the dao

        auto locate =
            [&](ll x, ll y,
                int self) -> int {  // da giac trong cung chua (x + eps, y), bo qua da giac self
            E.pb({x, y, x + 1, y, -1, false});
            int id = E.size() - 1;
            auto it = st.upper_bound(id);

            E.pop_back();
            while (it != st.end() && E[*it].owner == self) ++it;
            if (it == st.end()) return 0;
            const Edge &e = E[*it];

            return e.upper ? e.owner : par[e.owner];
        };

        for (auto [x, type, id] : ev) {
            curX = x;
            if (type == 0)
                st.erase(handle[id]);
            else if (type == 1)
                handle[id] = st.insert(id).fi;
            else if (type == 2) {
                // dinh trai nhat co y nho nhat trong cac dinh trai nhat (neu co canh dung, chon bat
                // ky dinh nao cung duoc)
                ll ly = LLONG_MAX;

                for (auto [vx, vy] : poly[id])
                    if (vx == x) ly = min(ly, vy);

                int c = locate(x, ly, id);
                par[id] = c;
                childSum[c] += area2[id];
            } else {
                int c = locate(x, qy[id], -1);
                ans[id] = c;
            }
        }

        FOD(t, 0, q) {
            int c = ans[t];
            printHalf((c == 0 ? 2 * W * H : area2[c]) - childSum[c]);
        }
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

    cin >> W >> H >> n >> m >> q;
    poly.assign(n + 1, {});
    area2.assign(n + 1, 0);

    FOR(i, 1, n) {
        poly[i].resize(m);
        for (auto &[x, y] : poly[i]) cin >> x >> y;
        area2[i] = twiceArea(poly[i]);
    }

    area2[0] = 2 * W * H;
    qx.resize(q);
    qy.resize(q);
    FOD(t, 0, q) cin >> qx[t] >> qy[t];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub2::check())
        sub2::solve();
    else
        sub4::solve();

    return 0;
}
