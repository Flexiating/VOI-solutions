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
const str NAME = "TRAVEL12";

// Tim chu trinh do dai 4: xep hang dinh theo bac. Voi moi u, duyet v ke u co hang nho hon, roi w ke
// v co hang nho hon u. Neu w da duoc u danh dau qua mot v' khac -> chu trinh u - v' - w - v. Moi
// chu trinh duoc thay tu dinh co hang cao nhat. O(m sqrt m).
int n, m;

namespace sub3 {  // mot loi giai chung
    void solve() {
        vector<vector<int>> adj(n + 1);
        FOR(i, 1, m) {
            int u, v;
            cin >> u >> v;
            if (u == v) continue;
            adj[u].pb(v);
            adj[v].pb(u);
        }

        FOR(i, 1, n) {
            sort(all(adj[i]));
            adj[i].erase(unique(all(adj[i])), adj[i].end());
        }

        vector<int> ord(n);
        iota(all(ord), 1);
        sort(all(ord), [&](int a, int b) {
            return adj[a].size() != adj[b].size() ? adj[a].size() < adj[b].size() : a < b;
        });

        vector<int> rk(n + 1);
        FOD(i, 0, n) rk[ord[i]] = i;
        vector<int> last(n + 1, 0), mid(n + 1, 0);

        FOR(u, 1, n) {
            for (int v : adj[u])
                if (rk[v] < rk[u])
                    for (int w : adj[v])
                        if (rk[w] < rk[u]) {
                            if (last[w] == u) {
                                cout << u << " " << mid[w] << " " << w << " " << v << endl;
                                return;
                            }

                            last[w] = u;
                            mid[w] = v;
                        }
        }

        cout << -1 << endl;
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

    sub3::solve();
    return 0;
}
