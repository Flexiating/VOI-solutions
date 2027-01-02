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
const str NAME = "WHOME";

// Sap xep cot. Co phuong an toi uu ma moi nha dung mot doan lien tiep trong day da sap.
// dp[i][mask] = loi nhuan lon nhat dung cac cot 1..i, mask = tap mau da xay it nhat mot nha. O(N *
// 2^M * M).
int n, m;
ll P, Cc;
ll a[MAXN];
int S[10];

const ll NEG = LLONG_MIN;

ll profit(int l, int r) {
    ll d = a[r] - a[l];
    return P - d * d * Cc;
}

namespace sub1 {  // N <= 10, M = 1: thu moi cach chia cot vao cac nha
    bool check() {
        return n <= 10 && m == 1;
    }

    void solve() {
        ll best = NEG;
        int s = S[0];

        // gan moi cot nhan 0 (khong dung) hoac 1..n/s (so hieu nha)
        int k = n / s;
        vector<int> lab(n, 0);

        function<void(int)> go = [&](int i) {
            if (i == n) {
                vector<int> cnt(k + 1, 0);
                vector<ll> mx(k + 1, LLONG_MIN), mn(k + 1, LLONG_MAX);

                FOD(j, 0, n)
                    if (lab[j]) {
                        cnt[lab[j]]++;
                        mx[lab[j]] = max(mx[lab[j]], a[j + 1]);
                        mn[lab[j]] = min(mn[lab[j]], a[j + 1]);
                    }

                ll tot = 0;
                int used = 0;

                FOR(h, 1, k) {
                    if (cnt[h] == 0) continue;
                    if (cnt[h] != s) return;
                    used++;
                    tot += P - (mx[h] - mn[h]) * (mx[h] - mn[h]) * Cc;
                }

                if (used) best = max(best, tot);
                return;
            }

            FOR(h, 0, k) {
                lab[i] = h;
                go(i + 1);
            }
        };

        go(0);
        cout << best << endl;
    }
}

namespace sub4 {
    void solve() {
        int full = (1 << m) - 1;
        vector<array<ll, 64>> dp(n + 1);

        FOR(i, 0, n)
            FOD(mk, 0, 64) dp[i][mk] = NEG;

        dp[0][0] = 0;
        FOR(i, 1, n) {
            FOD(mk, 0, full + 1) dp[i][mk] = dp[i - 1][mk];

            FOD(j, 0, m)
                if (i >= S[j]) {
                    ll p = profit(i - S[j] + 1, i);
                    FOD(mk, 0, full + 1)
                        if (dp[i - S[j]][mk] != NEG) {
                            int nm = mk | (1 << j);
                            dp[i][nm] = max(dp[i][nm], dp[i - S[j]][mk] + p);
                        }
                }
        }

        cout << dp[n][full] << endl;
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

    cin >> n >> m >> P >> Cc;
    FOR(i, 1, n) cin >> a[i];
    FOD(j, 0, m) cin >> S[j];
    sort(a + 1, a + n + 1);

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub4::solve();

    return 0;
}
