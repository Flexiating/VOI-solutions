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
const str NAME = "GRAPH";

// Bac lon nhat co the cua dinh j = a_j + #{i > j : a_i >= 1} (moi dinh sau co a_i >= 1 deu co the
// noi vao j). Nen dieu kien "moi do thi deu co bac <= b" <=> a_j + #{i > j : a_i >= 1} <= b voi moi
// j. DP tu phai sang trai: c = so vi tri phia sau co a_i >= 1.
const ll MOD = 1e9 + 7;

int n, b;
int a[2005];

namespace sub1 {  // n <= 6: dien thu moi cach, kiem tra truc tiep dieu kien tren
    bool check() {
        return n <= 6;
    }

    void solve() {
        vector<int> f(a + 1, a + n + 1);
        ll res = 0;
        function<void(int)> go = [&](int i) {
            if (i == n) {
                FOD(j, 0, n) {
                    int c = 0;
                    FOD(k, j + 1, n)
                        if (f[k] >= 1) c++;

                    if (f[j] + c > b) return;
                }

                res++;
                return;
            }

            if (a[i + 1] != -1) {
                go(i + 1);
                return;
            }

            FOR(v, 0, i) {
                f[i] = v;
                go(i + 1);
            }

            f[i] = -1;
        };

        go(0);
        cout << res % MOD << endl;
    }
}

namespace sub4 {
    void solve() {
        vector<ll> dp(n + 2, 0), nd(n + 2);
        dp[0] = 1;

        REP(j, n, 1) {
            fill(all(nd), 0);
            FOR(c, 0, n)
                if (dp[c]) {
                    if (a[j] == -1) {
                        if (c <= b) nd[c] = (nd[c] + dp[c]) % MOD;  // a_j = 0
                        ll ways = max(0, min(j - 1, b - c));        // a_j = 1..min(j-1, b-c)
                        if (ways > 0) nd[c + 1] = (nd[c + 1] + dp[c] * ways) % MOD;
                    } else if (a[j] + c <= b) {
                        int c2 = c + (a[j] >= 1);
                        nd[c2] = (nd[c2] + dp[c]) % MOD;
                    }
                }

            swap(dp, nd);
        }

        ll res = 0;
        FOR(c, 0, n) res = (res + dp[c]) % MOD;
        cout << res << endl;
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

    cin >> n >> b;
    FOR(i, 1, n) cin >> a[i];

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
