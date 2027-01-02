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
const str NAME = "NKONEARC";

// Mang hau nhu thong suot <=> do thi cac thanh phan lien thong manh (DAG) la mot duong C1 -> C2 ->
// ... -> Ck. Them canh tu mot dinh cua Ck (thanh phan cuoi, khong co canh ra) toi mot dinh cua C1
// (khong co canh vao) -> thong suot. Nen luon YES. Tarjan khu de quy.
int n, m;

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<vector<int>> g(n + 1);
        FOR(i, 1, m) {
            int u, v;
            cin >> u >> v;
            g[u].pb(v);
        }

        vector<int> idx(n + 1, 0), low(n + 1, 0), comp(n + 1, -1), it(n + 1, 0);
        vector<bool> on(n + 1, false);
        vector<int> stk;
        int timer = 0, nc = 0;

        FOR(s, 1, n) {
            if (idx[s]) continue;
            vector<int> cs = {s};
            idx[s] = low[s] = ++timer;
            stk.pb(s);
            on[s] = true;

            while (!cs.empty()) {
                int u = cs.back();
                if (it[u] < (int)g[u].size()) {
                    int v = g[u][it[u]++];
                    if (!idx[v]) {
                        idx[v] = low[v] = ++timer;
                        stk.pb(v);
                        on[v] = true;
                        cs.pb(v);
                    } else if (on[v])
                        low[u] = min(low[u], idx[v]);
                } else {
                    cs.pop_back();
                    if (!cs.empty()) low[cs.back()] = min(low[cs.back()], low[u]);

                    if (low[u] == idx[u]) {
                        while (true) {
                            int x = stk.back();
                            stk.pop_back();
                            on[x] = false;
                            comp[x] = nc;
                            if (x == u) break;
                        }

                        nc++;
                    }
                }
            }
        }

        vector<int> indeg(nc, 0), outdeg(nc, 0);
        FOR(u, 1, n)
            for (int v : g[u])
                if (comp[u] != comp[v]) {
                    outdeg[comp[u]]++;
                    indeg[comp[v]]++;
                }

        int src = -1, snk = -1;
        FOR(u, 1, n) {
            if (indeg[comp[u]] == 0 && src < 0) src = u;
            if (outdeg[comp[u]] == 0 && snk < 0) snk = u;
        }

        cout << "YES" << endl << snk << " " << src << endl;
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
