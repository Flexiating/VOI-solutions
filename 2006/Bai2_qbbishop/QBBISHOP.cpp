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
const str NAME = "QBBISHOP";

// BFS: moi nuoc truot theo 4 huong cheo cho den khi gap quan co hoac mep ban. O(n^2 * 4n).
int n, m;

namespace sub2 {  // mot loi giai chung
    void solve() {
        int p, q, s, t;
        cin >> p >> q >> s >> t;
        vector<vector<char>> blk(n + 1, vector<char>(n + 1, 0));

        FOR(i, 1, m) {
            int r, c;
            cin >> r >> c;
            blk[r][c] = 1;
        }

        vector<vector<int>> d(n + 1, vector<int>(n + 1, -1));
        queue<pii> qu;
        d[p][q] = 0;
        qu.push({p, q});
        int dr[4] = {1, 1, -1, -1}, dc[4] = {1, -1, 1, -1};

        while (!qu.empty()) {
            auto [r, c] = qu.front();
            qu.pop();
            if (r == s && c == t) break;

            FOD(k, 0, 4) {
                int x = r + dr[k], y = c + dc[k];
                while (x >= 1 && y >= 1 && x <= n && y <= n && !blk[x][y]) {
                    if (d[x][y] < 0) {
                        d[x][y] = d[r][c] + 1;
                        qu.push({x, y});
                    }

                    x += dr[k];
                    y += dc[k];
                }
            }
        }

        cout << d[s][t] << endl;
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
