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
const str NAME = "NKPATH";

// dp[p][q] = so cach di (bat dau o cot 1) ket thuc tai (p, q); dp = [q == 1] + tong dp[i][j] voi i
// <= p, j <= q, (i, j) != (p, q), j < n va gcd(a_ij, a_pq) > 1. Dap an = tong dp tren cot n, mod
// 1e9. O((mn)^2 / 4) phep gcd - du cho gioi han 7.5s.
int m, n;

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<vector<int>> a(m + 1, vector<int>(n + 1));
        FOR(i, 1, m)
            FOR(j, 1, n) cin >> a[i][j];

        const ll MD = 1e9;
        vector<vector<ll>> dp(m + 1, vector<ll>(n + 1, 0));
        ll ans = 0;

        FOR(p, 1, m)
            FOR(q, 1, n) {
                ll s = q == 1 ? 1 : 0;
                FOR(i, 1, p)
                    FOR(j, 1, min(q, n - 1)) {
                        if (i == p && j == q) continue;
                        if (dp[i][j] && __gcd(a[i][j], a[p][q]) > 1) s += dp[i][j];
                    }

                dp[p][q] = s % MD;
                if (q == n) ans = (ans + dp[p][q]) % MD;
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

    cin >> m >> n;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
