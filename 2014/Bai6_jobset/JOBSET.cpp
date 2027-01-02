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
const str NAME = "JOBSET";

// Bai toan bao dong co trong so lon nhat (maximum closure): nguon -> i (p_i > 0, suc chua p_i), i
// -> dich (p_i < 0, suc chua -p_i), rang buoc u -> v suc chua vo cung. Dap an = tong p duong -
// luong cuc dai (Dinic).
struct Dinic {
    struct E {
        int to;
        ll cap;
    };

    vector<E> e;
    vector<vector<int>> g;
    vector<int> lv, it;

    Dinic(int n) {
        g.resize(n);
    }

    void add(int u, int v, ll c) {
        g[u].pb(e.size());
        e.pb({v, c});
        g[v].pb(e.size());
        e.pb({u, 0});
    }

    bool bfs(int s, int t) {
        lv.assign(g.size(), -1);
        lv[s] = 0;
        queue<int> q;

        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int id : g[u])
                if (e[id].cap > 0 && lv[e[id].to] < 0) {
                    lv[e[id].to] = lv[u] + 1;
                    q.push(e[id].to);
                }
        }

        return lv[t] >= 0;
    }

    ll dfs(int u, int t, ll f) {
        if (u == t) return f;

        for (int &i = it[u]; i < (int)g[u].size(); i++) {
            int id = g[u][i], v = e[id].to;
            if (e[id].cap > 0 && lv[v] == lv[u] + 1) {
                ll got = dfs(v, t, min(f, e[id].cap));
                if (got > 0) {
                    e[id].cap -= got;
                    e[id ^ 1].cap += got;
                    return got;
                }
            }
        }

        return 0;
    }

    ll flow(int s, int t) {
        ll r = 0;
        while (bfs(s, t)) {
            it.assign(g.size(), 0);
            while (ll f = dfs(s, t, LLONG_MAX)) r += f;
        }

        return r;
    }
};

int n, m;
vector<ll> p;
vector<pii> cons;

namespace sub3 {  // mot loi giai chung
    void solve() {
        Dinic D(n + 2);
        int S = 0, T = n + 1;
        ll pos = 0;

        FOR(i, 1, n) {
            if (p[i] > 0) {
                D.add(S, i, p[i]);
                pos += p[i];
            } else if (p[i] < 0)
                D.add(i, T, -p[i]);
        }

        for (auto [u, v] : cons) D.add(u, v, (ll)4e18);
        cout << pos - D.flow(S, T) << endl;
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
    p.assign(n + 1, 0);
    FOR(i, 1, n) cin >> p[i];
    cin >> m;
    cons.resize(m);
    for (auto &[u, v] : cons) cin >> u >> v;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub3::solve();
    return 0;
}
