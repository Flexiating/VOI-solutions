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
const str NAME = "ADN";

// Doan phuc tap = tong so doan - so doan chi gom mot loai ki tu. Can lam lon nhat sum len*(len+1)/2
// cua cac run. Khoi '?' nam giua hai ki tu giong nhau: dien het bang ki tu do (gop hai run). Khoi
// '?' giua hai ki tu khac nhau: ham loi nen dien het cho mot phia -> DP hai trang thai.
string s;
int n;

ll f(ll x) {
    return x * (x + 1) / 2;
}

namespace sub12 {  // N <= 10: thu moi cach dien
    bool check() {
        return n <= 10;
    }

    void solve() {
        vector<int> pos;
        FOR(i, 0, n - 1)
            if (s[i] == '?') pos.pb(i);

        string al = "ATGX";
        ll best = LLONG_MAX;
        int k = pos.size();

        FOD(mask, 0, 1 << (2 * k)) {
            string t = s;
            FOD(j, 0, k) t[pos[j]] = al[mask >> (2 * j) & 3];
            ll uni = 0, run = 0;

            FOD(i, 0, n) {
                run = (i > 0 && t[i] == t[i - 1]) ? run + 1 : 1;
                uni += run;
            }

            best = min(best, f(n) - uni);
        }

        cout << best << endl;
    }
}

namespace sub5 {
    void solve() {
        // tach thanh cac run ki tu da biet R_1..R_k va khoi '?' Q_0..Q_k (Q_0 dau, Q_k cuoi)
        vector<char> ch;
        vector<ll> rl, ql(1, 0);

        FOD(i, 0, n) {
            if (s[i] == '?') {
                ql.back()++;
                continue;
            }

            if (!ch.empty() && ch.back() == s[i]) {
                rl.back() += ql.back() + 1;
                ql.back() = 0;
                continue;
            }  // cung ki tu: gop ca khoi '?' o giua

            ch.pb(s[i]);
            rl.pb(1);
            ql.pb(0);
        }

        int k = ch.size();
        if (k == 0) {
            cout << 0 << endl;
            return;
        }

        // ql[0] luon vao run 1, ql[k] luon vao run k
        rl[0] += ql[0];
        rl[k - 1] += ql[k];

        // dp[s]: s = 1 neu khoi ql[i] (giua run i-1 va i, chi so 1..k-1) da cho run i
        ll dp0 = 0, dp1 = LLONG_MIN;  // truoc run 0: khong co khoi

        FOD(i, 0, k) {
            ll q = (i + 1 < k) ? ql[i + 1] : 0;
            ll n0 = LLONG_MIN, n1 = LLONG_MIN;

            FOD(sIn, 0, 2) {
                ll cur = sIn ? dp1 : dp0;
                if (cur == LLONG_MIN) continue;
                ll base = rl[i] + (sIn ? ql[i] : 0);

                n0 = max(n0, cur + f(base + q));             // khoi tiep theo cho run i
                if (i + 1 < k) n1 = max(n1, cur + f(base));  // khoi tiep theo cho run i+1
            }

            dp0 = n0;
            dp1 = n1;
        }

        cout << f(n) - max(dp0, dp1) << endl;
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

    cin >> s;
    n = s.size();

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub12::check())
        sub12::solve();
    else
        sub5::solve();

    return 0;
}
