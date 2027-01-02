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
const str NAME = "ENCODE";

// L cho mang hau to: sa[i] = N - L_i + 1. Day S thoa man <=> S[sa[1]] <= S[sa[2]] <= ... va
// phai "<" tai cap (i, i+1) khi rank[sa[i] + 1] > rank[sa[i+1] + 1] (hau to rong co rank 0).
// Goi d = so cap bat buoc "<": so day = C(N + K - 1 - d, N).
const ll MOD = 1e9 + 7;

int n, k, q;
int sa[MAXN * 5], rk[MAXN * 5 + 2];
int QI[MAXN * 5], QJ[MAXN * 5];
ll fact[MAXN * 10 + 5], inv[MAXN * 10 + 5];

ll power(ll a, ll b) {
    ll r = 1;
    a %= MOD;

    for (; b; b >>= 1, a = a * a % MOD)
        if (b & 1) r = r * a % MOD;

    return r;
}

ll C(ll a, ll b) {
    if (b < 0 || a < b || a < 0) return 0;
    return fact[a] * inv[b] % MOD * inv[a - b] % MOD;
}

int strictAt(int i) {
    return rk[sa[i] + 1] > rk[sa[i + 1] + 1];
}  // cap (i, i+1), 1 <= i < n

ll answer(int d) {
    return C((ll)n + k - 1 - d, n);
}

namespace sub4 {  // N, Q <= 1000: tinh lai d sau moi phep doi
    bool check() {
        return n <= 1000 && q <= 1000;
    }

    void solve() {
        auto calc = [&]() {
            int d = 0;
            FOD(i, 1, n) d += strictAt(i);
            return d;
        };

        cout << answer(calc()) << endl;
        FOR(t, 1, q) {
            int i = QI[t], j = QJ[t];
            swap(sa[i], sa[j]);
            rk[sa[i]] = i;
            rk[sa[j]] = j;
            cout << answer(calc()) << endl;
        }
    }
}

namespace sub5 {  // chi cac cap ke vi tri i, j va ke vi tri cua hau to sa[i]-1, sa[j]-1 bi anh
                  // huong

    void solve() {
        int d = 0;
        FOD(i, 1, n) d += strictAt(i);
        cout << answer(d) << endl;

        FOR(t, 1, q) {
            int i = QI[t], j = QJ[t];
            vector<int> pairs;
            auto addAround = [&](int p) {
                if (p >= 1 && p <= n) {
                    if (p > 1) pairs.pb(p - 1);
                    if (p < n) pairs.pb(p);
                }
            };

            addAround(i);
            addAround(j);
            if (sa[i] > 1) addAround(rk[sa[i] - 1]);
            if (sa[j] > 1) addAround(rk[sa[j] - 1]);
            sort(all(pairs));
            pairs.erase(unique(all(pairs)), pairs.end());
            for (int p : pairs) d -= strictAt(p);
            swap(sa[i], sa[j]);
            rk[sa[i]] = i;
            rk[sa[j]] = j;
            for (int p : pairs) d += strictAt(p);
            cout << answer(d) << endl;
        }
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

    cin >> n >> k >> q;
    FOR(i, 1, n) {
        int L;
        cin >> L;
        sa[i] = n - L + 1;
        rk[sa[i]] = i;
    }

    rk[n + 1] = 0;
    FOR(t, 1, q) cin >> QI[t] >> QJ[t];
    int F = n + k + 2;

    fact[0] = 1;
    FOR(i, 1, F) fact[i] = fact[i - 1] * i % MOD;
    inv[F] = power(fact[F], MOD - 2);
    REP(i, F, 1) inv[i - 1] = inv[i] * i % MOD;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub4::check())
        sub4::solve();
    else
        sub5::solve();

    return 0;
}
