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
const str NAME = "OR";

// cnt[mask] = so a_i la tap con cua mask (tong tren tap con, SOS). g[mask] = C(cnt[mask], k) = so
// bo co OR la tap con cua mask. Mobius nguoc (tru tren tap con) -> f[v] = so bo co OR dung bang v.
// Cong f[v] voi L <= v <= R, v chia het cho 3.
const ll MOD = 1e9 + 7;
const int B = 20, SZ = 1 << 20;

int n, k, L, R;
vector<int> a;

ll power(ll x, ll e) {
    ll r = 1;
    x %= MOD;

    while (e) {
        if (e & 1) r = r * x % MOD;
        x = x * x % MOD;
        e >>= 1;
    }

    return r;
}

namespace sub1 {  // n <= 20: thu moi tap con
    bool check() {
        return n <= 20;
    }

    void solve() {
        ll res = 0;
        FOD(mask, 0, 1 << n)
            if (__builtin_popcount(mask) == k) {
                int v = 0;
                FOD(i, 0, n)
                    if (mask >> i & 1) v |= a[i];

                if (v >= L && v <= R && v % 3 == 0) res++;
            }

        cout << res % MOD << endl;
    }
}

namespace sub5 {
    void solve() {
        vector<ll> fact(n + 1), inv(n + 1);
        fact[0] = 1;
        FOR(i, 1, n) fact[i] = fact[i - 1] * i % MOD;
        inv[n] = power(fact[n], MOD - 2);
        REP(i, n, 1) inv[i - 1] = inv[i] * i % MOD;
        auto C = [&](int x) {
            return x < k ? 0LL : fact[x] * inv[k] % MOD * inv[x - k] % MOD;
        };

        vector<int> cnt(SZ, 0);
        for (int x : a) cnt[x]++;

        FOD(b, 0, B)
            FOD(mask, 0, SZ)
                if (mask >> b & 1) cnt[mask] += cnt[mask ^ (1 << b)];

        vector<ll> f(SZ);
        FOD(mask, 0, SZ) f[mask] = C(cnt[mask]);

        FOD(b, 0, B)
            FOD(mask, 0, SZ)
                if (mask >> b & 1) f[mask] = (f[mask] - f[mask ^ (1 << b)] + MOD) % MOD;

        ll res = 0;
        FOR(v, L, R)
            if (v % 3 == 0) res = (res + f[v]) % MOD;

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

    cin >> n >> k >> L >> R;
    a.resize(n);
    for (auto &x : a) cin >> x;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub5::solve();

    return 0;
}
