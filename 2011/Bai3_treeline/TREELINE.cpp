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
const str NAME = "TREELINE";

// Hang cay hop le = hoan vi tranh mau 321. Dat cay cao nhat o vi tri p tao bo 321 <=> phan sau p co
// mot cap nghich the.
// => so cach = (do dai hau to tang dan dai nhat) + 1.
// So hang cay hop le cua n + 1 cay = Catalan(n + 1) = (2N)! / (N! (N + 1)!), tinh mod 1e9 (khong
// nguyen to) bang phan tich thua so nguyen to (cong thuc Legendre).
int n;
ll h;

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<ll> a(n);
        for (auto &x : a) cin >> x;
        int suf = 1;

        while (suf < n && a[n - 1 - suf] < a[n - suf]) suf++;
        cout << suf + 1 << endl;
        int N = n + 1, LIM = 2 * N;
        vector<bool> comp(LIM + 1, false);
        const ll MD = 1000000000LL;
        ll res = 1;

        FOR(p, 2, LIM) {
            if (comp[p]) continue;
            for (ll q = (ll)p * p; q <= LIM; q += p) comp[q] = true;
            auto leg = [&](ll x) {
                ll e = 0;
                for (ll pw = p; pw <= x; pw *= p) e += x / pw;
                return e;
            };

            ll e = leg(2 * N) - leg(N) - leg(N + 1);
            FOR(t, 1, e) res = res * p % MD;
        }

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

    cin >> n >> h;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
