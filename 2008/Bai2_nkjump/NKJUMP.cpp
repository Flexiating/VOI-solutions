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
const str NAME = "NKJUMP";

// Mui ten i -> k khi a_k = a_i + a_j voi j khac i (chi so khac nhau). Do thi khong chu trinh (a_k >
// a_i): sap theo gia tri, dp[k] = 1 + max dp[i] tren cac i hop le. Kiem tra ton tai j bang dem so
// lan xuat hien cua gia tri a_k - a_i (tru chinh i neu bang). O(n^2 log n).
int n;

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<ll> a(n);
        for (auto &x : a) cin >> x;
        sort(all(a));
        auto cnt = [&](ll v) {
            return (int)(upper_bound(all(a), v) - lower_bound(all(a), v));
        };

        vector<int> dp(n, 1);
        int ans = 1;

        FOD(k, 0, n) {
            FOD(i, 0, n) {
                if (a[i] >= a[k]) break;
                ll need = a[k] - a[i];
                int c = cnt(need) - (need == a[i] ? 1 : 0);

                if (c > 0) dp[k] = max(dp[k], dp[i] + 1);
            }

            ans = max(ans, dp[k]);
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

    cin >> n;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
