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
const str NAME = "QOS";

// d[v] = do tre nho nhat tu v toi t (Dijkstra tren do thi nguoc). Canh v->w co "phi du" r = c +
// d[w] - d[v] >= 0. Duong hop le <=> tong phi du <= Cmin. Moi chu trinh co >= 2 canh nen ton >=
// 2*Cmin -> moi duong deu don. cnt[v][s] = so duong tu v toi t voi phi du con lai s (chan tren k +
// 1). Canh r = 0 tao DAG -> xu ly theo thu tu topo. Roi di tham lam theo dinh ke tang dan de lay
// duong thu k.
int n, m, t;
ll k;

namespace sub3 {  // mot loi giai chung
    void solve() {
        vector<vector<pii>> g(n + 1), rg(n + 1);
        int Cmin = INT_MAX;

        FOD(i, 0, m) {
            int u, v, c;
            cin >> u >> v >> c;
            g[u].pb({v, c});
            rg[v].pb({u, c});
            Cmin = min(Cmin, c);
        }

        FOR(v, 1, n) sort(all(g[v]));
        const ll INFD = LLONG_MAX / 4;
        vector<ll> d(n + 1, INFD);

        d[t] = 0;
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
        pq.push({0, t});

        while (!pq.empty()) {
            auto [dv, v] = pq.top();
            pq.pop();
            if (dv != d[v]) continue;

            for (auto [u, c] : rg[v])
                if (d[u] > dv + c) {
                    d[u] = dv + c;
                    pq.push({d[u], u});
                }
        }

        if (d[1] >= INFD) {
            cout << -1 << endl;
            return;
        }

        if (m == 0) Cmin = 0;
        // thu tu topo tren DAG canh phi du 0: sap theo d tang dan (canh r = 0 di tu d lon sang d
        // nho hon hoac bang... dung DFS)
        vector<int> order;
        vector<int> st(n + 1, 0);

        FOR(s, 1, n) {
            if (st[s] || d[s] >= INFD) continue;
            vector<pii> stk = {{s, 0}};
            st[s] = 1;

            while (!stk.empty()) {
                auto &[v, it] = stk.back();
                if (it < (int)g[v].size()) {
                    auto [w, c] = g[v][it++];
                    if (d[w] < INFD && c + d[w] - d[v] == 0 && !st[w]) {
                        st[w] = 1;
                        stk.pb({w, 0});
                    }
                } else {
                    order.pb(v);
                    stk.pop_back();
                }
            }
        }

        // order: hau thu tu -> dinh sau (gan t) dung truoc
        const ll CAP = k + 1;
        vector<vector<ll>> cnt(n + 1, vector<ll>(Cmin + 1, 0));

        FOR(s, 0, Cmin)
            for (int v : order) {
                if (v == t) {
                    cnt[v][s] = 1;
                    continue;
                }

                ll c0 = 0;
                for (auto [w, c] : g[v]) {
                    if (d[w] >= INFD) continue;
                    ll r = c + d[w] - d[v];

                    if (r <= s) {
                        c0 += cnt[w][s - r];
                        if (c0 > CAP) c0 = CAP;
                    }
                }

                cnt[v][s] = c0;
            }

        int s = Cmin;
        if (cnt[1][s] < k) {
            cout << -1 << endl;
            return;
        }

        vector<int> path = {1};
        int v = 1;

        while (v != t) {
            for (auto [w, c] : g[v]) {
                if (d[w] >= INFD) continue;
                ll r = c + d[w] - d[v];
                if (r > s) continue;

                if (k <= cnt[w][s - r]) {
                    path.pb(w);
                    s -= r;
                    v = w;
                    break;
                }

                k -= cnt[w][s - r];
            }
        }

        cout << path.size() << endl;
        FOD(i, 0, (int)path.size()) cout << path[i] << (i + 1 < (int)path.size() ? " " : "");
        cout << endl;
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

    cin >> n >> m >> t >> k;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub3::solve();
    return 0;
}
