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
const str NAME = "LCS2X";

// Giong LCIS: dp[j] = do dai day dai nhat ket thuc tai b_j. Voi moi a_i, quet j tang dan, giu
// best = max dp[j'] (j' < j, 2 * b_j' <= a_i); neu a_i == b_j thi dp[j] = max(dp[j], best + 1).
// O(mn).
int m, n;

namespace sub3 {  // mot loi giai chung
    void solve() {
        vector<ll> A(m), B(n);
        for (auto &x : A) cin >> x;
        for (auto &x : B) cin >> x;
        vector<int> dp(n, 0);
        int ans = 0;

        FOD(i, 0, m) {
            int best = 0;
            FOD(j, 0, n) {
                int old = dp[j];  // dung gia tri cu: a_i = 0 khong duoc dung hai lan
                if (A[i] == B[j]) dp[j] = max(dp[j], best + 1);
                if (2 * B[j] <= A[i]) best = max(best, old);
            }
        }

        FOD(j, 0, n) ans = max(ans, dp[j]);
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

    int T;
    cin >> T;

    while (T--) {
        cin >> m >> n;

#ifdef FORCE
        FORCE::solve();
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        sub3::solve();
    }

    return 0;
}
