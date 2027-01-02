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
const str NAME = "QBCIRARC";

// Kenh xung yeu phai nam tren mot mach vong C bat ky (tim bang DFS). Voi moi canh e cua C (<= n
// canh), kiem tra do thi bo e con chu trinh khong (DFS ba mau). O(n * (n + m)). Khong co kenh nao
// (ke ca khi khong co mach vong) -> -1.
int n, m;
vector<pii> E;
vector<vector<pii>> g;

bool hasCycle(int skip, vector<int> *cyc) {
    vector<int> col(n + 1, 0), pe(n + 1, -1), it(n + 1, 0);
    FOR(s, 1, n) {
        if (col[s]) continue;
        vector<int> st = {s};
        col[s] = 1;

        while (!st.empty()) {
            int u = st.back();
            if (it[u] < (int)g[u].size()) {
                auto [v, id] = g[u][it[u]++];
                if (id == skip) continue;

                if (col[v] == 0) {
                    col[v] = 1;
                    pe[v] = id;
                    st.pb(v);
                } else if (col[v] == 1) {
                    if (cyc) {
                        cyc->clear();
                        cyc->pb(id);
                        int x = u;

                        while (x != v) {
                            cyc->pb(pe[x]);
                            x = E[pe[x]].fi;
                        }
                    }

                    return true;
                }
            } else {
                col[u] = 2;
                st.pop_back();
            }
        }
    }

    return false;
}

namespace sub2 {  // mot loi giai chung
    void solve() {
        E.resize(m);
        g.assign(n + 1, {});

        FOD(i, 0, m) {
            cin >> E[i].fi >> E[i].se;
            g[E[i].fi].pb({E[i].se, i});
        }

        vector<int> cyc;
        if (!hasCycle(-1, &cyc)) {
            cout << -1 << endl;
            return;
        }

        vector<pii> res;
        for (int id : cyc)
            if (!hasCycle(id, nullptr)) res.pb(E[id]);

        if (res.empty()) {
            cout << -1 << endl;
            return;
        }

        sort(all(res));
        cout << res.size() << endl;
        for (auto [u, v] : res) cout << u << " " << v << endl;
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
