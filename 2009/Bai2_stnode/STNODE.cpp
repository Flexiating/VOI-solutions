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
const str NAME = "STNODE";

// Nut xung yeu phai nam tren mot duong s -> t bat ky P = p0 .. pk (tim bang BFS). Di doc P: loang
// tu p0, p1, ... (khong di vao dinh cua P, chi ghi nhan chi so lon nhat "far" cua dinh P cham toi).
// Den buoc i, neu far == i thi khong the vuot qua p_i -> p_i xung yeu. Sau do loang tiep tu p_i.
// O(n + m).
int n, m, s, t;

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<vector<int>> g(n + 1);
        FOR(i, 1, m) {
            int u, v;
            cin >> u >> v;
            g[u].pb(v);
        }

        vector<int> par(n + 1, 0);
        vector<bool> seen(n + 1, false);
        queue<int> q;

        q.push(s);
        seen[s] = true;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : g[u])
                if (!seen[v]) {
                    seen[v] = true;
                    par[v] = u;
                    q.push(v);
                }
        }

        if (!seen[t]) {
            cout << 0 << endl;
            return;
        }

        vector<int> P;
        for (int v = t; v != s; v = par[v]) P.pb(v);
        P.pb(s);
        reverse(all(P));
        int k = P.size() - 1;
        vector<int> idx(n + 1, -1);

        FOD(i, 0, k + 1) idx[P[i]] = i;
        vector<bool> vis(n + 1, false);
        int far = 0, ans = 0;
        auto spread = [&](int src) {
            vector<int> st = {src};
            while (!st.empty()) {
                int u = st.back();
                st.pop_back();

                for (int v : g[u]) {
                    if (idx[v] >= 0) {
                        far = max(far, idx[v]);
                        continue;
                    }

                    if (!vis[v]) {
                        vis[v] = true;
                        st.pb(v);
                    }
                }
            }
        };

        spread(s);
        FOR(i, 1, k - 1) {
            if (far == i) ans++;
            spread(P[i]);
        }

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

    cin >> n >> m >> s >> t;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
