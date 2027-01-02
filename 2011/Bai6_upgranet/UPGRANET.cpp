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
const str NAME = "UPGRANET";

// Thong luong lon nhat giua u, v = min tren duong di trong cay khung LON nhat. Canh cua cay giu
// nguyen; canh ngoai cay (u, v, w) phai nang len min tren duong cay u-v. Tong (min - w). LCA nhay
// nhi phan luu min.
int n, m;

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<array<int, 3>> e(m);
        for (auto &x : e) cin >> x[0] >> x[1] >> x[2];
        vector<int> ord(m);

        iota(all(ord), 0);
        sort(all(ord), [&](int a, int b) { return e[a][2] > e[b][2]; });
        vector<int> p(n + 1);

        iota(all(p), 0);
        function<int(int)> f = [&](int x) {
            while (p[x] != x) x = p[x] = p[p[x]];
            return x;
        };

        vector<vector<pii>> g(n + 1);
        vector<bool> inT(m, false);

        for (int id : ord) {
            int a = f(e[id][0]), b = f(e[id][1]);
            if (a != b) {
                p[a] = b;
                inT[id] = true;
                g[e[id][0]].pb({e[id][1], e[id][2]});
                g[e[id][1]].pb({e[id][0], e[id][2]});
            }
        }

        int LG = 1;
        while ((1 << LG) <= n) LG++;
        vector<vector<int>> up(LG, vector<int>(n + 1, 0)), mn(LG, vector<int>(n + 1, INT_MAX));
        vector<int> dep(n + 1, -1);

        FOR(s, 1, n) {
            if (dep[s] >= 0) continue;
            dep[s] = 0;
            up[0][s] = s;
            vector<int> st = {s};

            while (!st.empty()) {
                int u = st.back();
                st.pop_back();

                for (auto [v, w] : g[u])
                    if (dep[v] < 0) {
                        dep[v] = dep[u] + 1;
                        up[0][v] = u;
                        mn[0][v] = w;
                        st.pb(v);
                    }
            }
        }

        FOD(k, 1, LG)
            FOR(v, 1, n) {
                up[k][v] = up[k - 1][up[k - 1][v]];
                mn[k][v] = min(mn[k - 1][v], mn[k - 1][up[k - 1][v]]);
            }

        auto pathMin = [&](int a, int b) {
            int r = INT_MAX;
            if (dep[a] < dep[b]) swap(a, b);
            int d = dep[a] - dep[b];

            FOD(k, 0, LG)
                if (d >> k & 1) {
                    r = min(r, mn[k][a]);
                    a = up[k][a];
                }

            if (a == b) return r;

            REP(k, LG - 1, 0)
                if (up[k][a] != up[k][b]) {
                    r = min({r, mn[k][a], mn[k][b]});
                    a = up[k][a];
                    b = up[k][b];
                }

            return min({r, mn[0][a], mn[0][b]});
        };

        ll ans = 0;
        FOD(i, 0, m)
            if (!inT[i]) ans += pathMin(e[i][0], e[i][1]) - e[i][2];

        cout << ans << endl;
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

    cin >> n >> m;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
