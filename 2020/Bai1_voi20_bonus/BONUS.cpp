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
const str NAME = "BONUS";

// Hang con lai luon la mot doan [l, r]. dp[l][r][j] = tien lon nhat khi con phai chon j cap tu doan
// [l, r]. Chuyen: bo dau / bo cuoi / chon 2 dau / chon 2 cuoi / chon dau + cuoi. O(n^2 k).
int n, k;
ll a[305];

namespace sub3 {
    void solve() {
        // dp theo do dai doan, giu hai lop: len va len - 1, len - 2
        vector<vector<vector<ll>>> dp(3, vector<vector<ll>>(n + 2, vector<ll>(k + 1, LLONG_MIN)));

        // dp[len % 3][l][j]
        FOR(len, 0, n) {
            auto &cur = dp[len % 3];
            auto &p1 = dp[(len + 2) % 3];
            auto &p2 = dp[(len + 1) % 3];

            FOR(l, 1, n - len + 1) {
                int r = l + len - 1;
                cur[l][0] = 0;

                FOR(j, 1, k) {
                    ll best = LLONG_MIN;
                    if (2 * j <= len) {
                        best = max(best, p1[l + 1][j]);  // bo dau
                        best = max(best, p1[l][j]);      // bo cuoi

                        if (p2[l + 2][j - 1] != LLONG_MIN)
                            best = max(best, p2[l + 2][j - 1] + llabs(a[l] - a[l + 1]));

                        if (p2[l][j - 1] != LLONG_MIN)
                            best = max(best, p2[l][j - 1] + llabs(a[r] - a[r - 1]));

                        if (p2[l + 1][j - 1] != LLONG_MIN)
                            best = max(best, p2[l + 1][j - 1] + llabs(a[l] - a[r]));
                    }

                    cur[l][j] = best;
                }
            }
        }

        cout << dp[n % 3][1][k] << endl;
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

    cin >> n >> k;
    FOR(i, 1, n) cin >> a[i];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub3::solve();  // mot loi giai chung cho moi sub
    return 0;
}
