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
const str NAME = "STABLE";

// BFS tu s, dem so duong ngan nhat (chan o 2). Cap (u, v) trung lap chi la mot ket noi -> bo trung
// truoc.
int n, m, s;

namespace sub1 {  // mot loi giai chung
    void solve() {
        vector<vector<int>> g(n + 1);
        FOR(i, 1, m) {
            int u, v;
            cin >> u >> v;
            g[u].pb(v);
        }

        FOR(i, 1, n) {
            sort(all(g[i]));
            g[i].erase(unique(all(g[i])), g[i].end());
        }

        vector<int> d(n + 1, -1), cnt(n + 1, 0);
        d[s] = 0;
        cnt[s] = 1;
        queue<int> q;

        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : g[u]) {
                if (d[v] < 0) {
                    d[v] = d[u] + 1;
                    cnt[v] = cnt[u];
                    q.push(v);
                } else if (d[v] == d[u] + 1)
                    cnt[v] = min(2, cnt[v] + cnt[u]);
            }
        }

        int ans = 0;
        FOR(i, 1, n)
            if (cnt[i] >= 2) ans++;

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

    cin >> n >> m >> s;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub1::solve();
    return 0;
}
