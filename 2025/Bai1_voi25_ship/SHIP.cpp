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
const str NAME = "SHIP";

// dp[v] = thuong lon nhat khi dang dung o dao v. Nhiem vu (U, V): dp[V] = max(dp[V], dp[U] +
// maxPath(U, V)).
int n, k;
int W[MAXN * 2];
vector<int> adj[MAXN * 2];
int U[MAXN * 2], V[MAXN * 2];
int par[MAXN * 2], dep[MAXN * 2];
ll dp[MAXN * 2];

void bfsRoot() {  // BFS thay DFS de khong tran ngan xep tren cay duong thang
    vector<int> qu = {1};
    par[1] = 0;
    dep[1] = 0;
    vector<bool> vis(n + 1, false);

    vis[1] = true;
    for (int h = 0; h < (int)qu.size(); h++) {
        int u = qu[h];
        for (int v : adj[u])
            if (!vis[v]) {
                vis[v] = true;
                par[v] = u;
                dep[v] = dep[u] + 1;
                qu.pb(v);
            }
    }
}

ll runDP(function<int(int, int)> maxPath) {
    FOR(i, 1, n) dp[i] = -1;
    dp[1] = 0;

    FOR(i, 1, k) {
        if (dp[U[i]] < 0) continue;
        dp[V[i]] = max(dp[V[i]], dp[U[i]] + maxPath(U[i], V[i]));
    }

    ll res = 0;
    FOR(i, 1, n) res = max(res, dp[i]);
    return res;
}

namespace sub124 {  // N <= 10000, K <= 100: di tung dinh tren duong
    bool check() {
        return k <= 100 && n <= 10000;
    }

    void solve() {
        cout << runDP([&](int x, int y) {
            int res = 0;
            while (x != y) {
                if (dep[x] < dep[y]) swap(x, y);
                res = max(res, W[x]);
                x = par[x];
            }

            return max(res, W[x]);
        }) << endl;
    }
}

namespace sub5 {  // nhay nhi phan: up[j][v], mx[j][v] = max tren 2^j dinh tu v di len (khong tinh
                  // dinh dich)

    const int LG = 18;
    int up[LG][MAXN * 2], mx[LG][MAXN * 2];

    int maxPath(int x, int y) {
        int res = 0;
        if (dep[x] < dep[y]) swap(x, y);
        int diff = dep[x] - dep[y];

        REP(j, LG - 1, 0)
            if (diff >> j & 1) {
                res = max(res, mx[j][x]);
                x = up[j][x];
            }

        if (x == y) return max(res, W[x]);

        REP(j, LG - 1, 0)
            if (up[j][x] != up[j][y]) {
                res = max({res, mx[j][x], mx[j][y]});
                x = up[j][x];
                y = up[j][y];
            }

        return max({res, W[x], W[y], W[par[x]]});
    }

    void solve() {
        FOR(v, 1, n) {
            up[0][v] = par[v];
            mx[0][v] = W[v];
        }

        FOD(j, 1, LG)
            FOR(v, 1, n) {
                up[j][v] = up[j - 1][up[j - 1][v]];
                mx[j][v] = max(mx[j - 1][v], mx[j - 1][up[j - 1][v]]);
            }

        cout << runDP(maxPath) << endl;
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
    FOR(i, 1, n) cin >> W[i];

    FOR(i, 1, n - 1) {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    cin >> k;
    FOR(i, 1, k) cin >> U[i] >> V[i];
    bfsRoot();

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub124::check())
        sub124::solve();
    else
        sub5::solve();

    return 0;
}
