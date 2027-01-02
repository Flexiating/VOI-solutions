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
const str NAME = "QBSELECT";

// DP theo cot, trang thai = mat na 4 bit cac o duoc chon trong cot (khong co hai bit ke nhau, mat
// na cot lien tiep khong giao). Tap chon phai khac rong: neu moi so <= 0 thi dap an la so lon nhat.
int n;

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<int> ok;
        FOD(s, 0, 16)
            if (!(s & (s >> 1))) ok.pb(s);

        vector<ll> dp(16, LLONG_MIN), nd(16);
        dp[0] = 0;
        ll mx = LLONG_MIN;

        FOR(j, 1, n) {
            ll a[4];
            FOD(i, 0, 4) {
                cin >> a[i];
                mx = max(mx, a[i]);
            }

            fill(all(nd), LLONG_MIN);
            for (int s : ok) {
                ll w = 0;
                FOD(i, 0, 4)
                    if (s >> i & 1) w += a[i];

                ll b = LLONG_MIN;
                for (int t : ok)
                    if (!(s & t) && dp[t] != LLONG_MIN) b = max(b, dp[t]);

                nd[s] = b + w;
            }

            swap(dp, nd);
        }

        ll best = LLONG_MIN;
        for (int s : ok) best = max(best, dp[s]);
        cout << (mx <= 0 ? mx : best) << endl;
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

    cin >> n;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
