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
const str NAME = "LNACS";

// dp[i][j] = dai nhat dung a_1..a_i, b_1..b_j. Neu a_i = b_j: dp[i-2][j-2] + 1 (phan tu truoc khong
// duoc lien ke). Luon co the bo a_i hoac b_j. O(mn).
int m, n;

namespace sub1 {  // mot loi giai chung
    void solve() {
        vector<int> a(m + 1), b(n + 1);
        FOR(i, 1, m) cin >> a[i];
        FOR(j, 1, n) cin >> b[j];
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

        FOR(i, 1, m)
            FOR(j, 1, n) {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                if (a[i] == b[j])
                    dp[i][j] = max(dp[i][j], (i >= 2 && j >= 2 ? dp[i - 2][j - 2] : 0) + 1);
            }

        cout << dp[m][n] << endl;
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

    sub1::solve();
    return 0;
}
