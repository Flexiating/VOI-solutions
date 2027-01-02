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
const str NAME = "SOLPIN";

// Sau tong cong X lenh R va Y lenh D: o (i, j) mang gia tri goc cua o ((i + Y) mod m, (j + X) mod
// n). Hinh chu nhat can tinh la mot vung "quan vong" tren bang goc -> tach toi da 4 hinh, dung tong
// tien to.
int m, n, q;
vector<vector<ll>> pre;

ll rect(int r1, int c1, int r2, int c2) {
    return pre[r2][c2] - pre[r1 - 1][c2] - pre[r2][c1 - 1] + pre[r1 - 1][c1 - 1];
}  // 1-index

ll rangeSum(int r1, int r2, int c1, int c2) {  // chi so 0..m-1 / 0..n-1, co the quan vong (r1 > r2)
    vector<pii> rs, cs;
    if (r1 <= r2)
        rs.pb({r1, r2});
    else {
        rs.pb({r1, m - 1});
        rs.pb({0, r2});
    }

    if (c1 <= c2)
        cs.pb({c1, c2});
    else {
        cs.pb({c1, n - 1});
        cs.pb({0, c2});
    }

    ll s = 0;
    for (auto [a, b] : rs)
        for (auto [c, d] : cs) s += rect(a + 1, c + 1, b + 1, d + 1);

    return s;
}

vector<vector<ll>> a;

namespace sub1 {  // m, n <= 100, q <= 1000: xoay bang that va cong truc tiep
    bool check() {
        return m <= 100 && n <= 100 && q <= 1000;
    }

    void solve() {
        auto g = a;
        FOR(t, 1, q) {
            int p;
            cin >> p;

            if (p == 0) {
                int x, y;
                cin >> x >> y;
                x %= n;
                y %= m;
                auto h = g;

                FOD(i, 0, m)
                    FOD(j, 0, n) h[i][j] = g[(i + y) % m][(j + x) % n];

                g = h;
            } else {
                int u, v, s, tt;
                cin >> u >> v >> s >> tt;
                ll sum = 0;

                FOR(i, u, s)
                    FOR(j, v, tt) sum += g[i - 1][j - 1];

                cout << sum << endl;
            }
        }
    }
}

namespace sub3 {
    void solve() {
        ll X = 0, Y = 0;
        FOR(t, 1, q) {
            int p;
            cin >> p;

            if (p == 0) {
                int x, y;
                cin >> x >> y;
                X = (X + x) % n;
                Y = (Y + y) % m;
            } else {
                int u, v, s, tt;
                cin >> u >> v >> s >> tt;
                cout << rangeSum((u - 1 + Y) % m, (s - 1 + Y) % m, (v - 1 + X) % n,
                                 (tt - 1 + X) % n)

                     << endl;
            }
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

    cin >> m >> n;
    a.assign(m, vector<ll>(n));
    pre.assign(m + 1, vector<ll>(n + 1, 0));

    FOD(i, 0, m)
        FOD(j, 0, n) {
            cin >> a[i][j];
        }

    FOR(i, 1, m)
        FOR(j, 1, n)
            pre[i][j] = a[i - 1][j - 1] + pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1];

    cin >> q;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub3::solve();

    return 0;
}
