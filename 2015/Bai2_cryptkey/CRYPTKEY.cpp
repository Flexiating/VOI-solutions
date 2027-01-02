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
const str NAME = "CRYPTKEY";

// Tap S = dan (lattice) sinh boi a_i voi gcd/lcm; dan phan phoi nen moi phan tu = lcm cua cac
// gcd(tap con). k thuoc S <=> voi moi p^e || k: g_p = gcd{ a_i : p^e | a_i } ton tai, g_p | k va
// v_p(g_p) = e (khi do k = lcm g_p). Rieng k = 1: can gcd(tat ca) = 1.
int n;

namespace sub2 {  // mot loi giai chung
    void solve() {
        cin >> n;
        vector<ll> a(n);
        for (auto &x : a) cin >> x;
        ll k;
        cin >> k;
        vector<pair<ll, int>> pf;
        ll t = k;

        for (ll p = 2; p * p <= t; p++)
            if (t % p == 0) {
                int e = 0;
                while (t % p == 0) {
                    t /= p;
                    e++;
                }

                pf.pb({p, e});
            }

        if (t > 1) pf.pb({t, 1});

        if (pf.empty()) {
            ll g = 0;
            for (ll x : a) g = __gcd(g, x);
            cout << (g == 1 ? "YES" : "NO") << endl;

            return;
        }

        bool ok = true;
        for (auto [p, e] : pf) {
            ll pe = 1;
            FOR(i, 1, e) pe *= p;
            ll g = 0;

            for (ll x : a)
                if (x % pe == 0) g = __gcd(g, x);

            if (g == 0 || k % g != 0 || (g / pe) % p == 0) {
                ok = false;
                break;
            }
        }

        cout << (ok ? "YES" : "NO") << endl;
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

#ifdef FORCE
        FORCE::solve();
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        sub2::solve();
    }

    return 0;
}
