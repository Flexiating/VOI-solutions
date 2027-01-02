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
const str NAME = "QBMARKET";

// Ba lo dem so cach, moi mon toi da m_i: dp_moi[v] = tong dp[v - t*c] (t = 0..m) - tong truot theo
// tung lop du mod c. O(n * s). So cach luu bang long long (khong lay du).
int S, n;

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<ll> dp(S + 1, 0), nd(S + 1);
        dp[0] = 1;

        FOR(i, 1, n) {
            int c, m;
            cin >> c >> m;

            FOD(r, 0, c) {
                ll win = 0;
                for (int v = r; v <= S; v += c) {
                    win += dp[v];
                    ll out = v - (ll)(m + 1) * c;
                    if (out >= 0) win -= dp[out];
                    nd[v] = win;
                }
            }

            swap(dp, nd);
        }

        cout << dp[S] << endl;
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

    cin >> S >> n;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
