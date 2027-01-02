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
const str NAME = "DECOR";

int n, q;
int a[MAXN * 2];
char h[MAXN * 2];

namespace sub12 {  // N <= 3: chay dung tung buoc
    bool check() {
        return n <= 3 && q == 1;
    }

    void solve() {
        while (q--) {
            int i;
            cin >> i;
            h[i] ^= 'L' ^ 'R';
            vector<int> c(a, a + n + 1);
            str d(h, h + n + 1);
            ll step = 0;
            int p = 1;

            while (true) {
                while (p <= n && !c[p]) p++;
                if (p > n) break;
                int z = d[p] == 'R' ? p + 1 : p - 1;

                c[p]--;
                d[p] ^= 'L' ^ 'R';
                step++;

                if (1 <= z && z <= n) {
                    c[z]++;
                    p = min(p, z);
                }
            }

            cout << step % MOD1 << endl;
        }
    }
}

namespace sub5 {
    // A = tong vi tri bong + so tay R: khong doi. B = tong vi tri^2 + 2 * tong chi so tay R: moi
    // buoc tang dung 1. Luc dung, tay R la mot doan dau 1..k va E bong nam o vi tri N + 1, nen A =
    // E(N + 1) + k cho biet E va k.
    void solve() {
        ll A = 0;
        __int128 B = 0;

        FOR(i, 1, n) {
            A += 1LL * a[i] * i;
            B += (__int128)a[i] * i * i;
            if (h[i] == 'R') A++, B += 2 * i;
        }

        while (q--) {
            int i;
            cin >> i;
            int d = h[i] == 'R' ? -1 : 1;

            h[i] ^= 'L' ^ 'R';
            A += d;
            B += 2LL * d * i;
            ll E = A / (n + 1), k = A % (n + 1);

            __int128 last = (__int128)E * (n + 1) * (n + 1) + (__int128)k * (k + 1);
            cout << (ll)((last - B) % MOD1) << endl;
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

    cin >> n >> q;
    FOR(i, 1, n) cin >> a[i] >> h[i];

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
