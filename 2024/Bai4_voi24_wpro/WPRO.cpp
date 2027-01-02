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
const str NAME = "WPRO";

// Thu tu duoc giu nguyen nen thanh pham la mot cach chia tong do dai S thanh cac doan L1/L2.
// Goi F = tap cho noi cua thanh pham, B = tap cho noi goc (N - 1 cho). Chi phi = C * |F \ B| + D *
// |B \ F|. DP tren cac cho noi goc duoc giu (thuoc ca F va B): giua hai cho giu lien tiep dung it
// thanh nhat.
int n;
ll L1, L2, Cc, Dd;
ll a[MAXN], pre[MAXN];

const ll INFLL = 4e18;

ll g, m1, invL2;  // da doi de L1 >= L2

ll extgcd(ll a, ll b, ll &x, ll &y) {
    if (!b) {
        x = 1;
        y = 0;
        return a;
    }

    ll x1, y1;
    ll d = extgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;

    return d;
}

ll minPieces(
    ll len) {  // it thanh nhat: x * L1 + y * L2 = len, uu tien nhieu thanh dai L1 (y nho nhat)
    if (len % g) return INFLL;

    // y = (len / g) * inv(L2 / g) mod (L1 / g)
    ll y = (__int128)((len / g) % m1) * invL2 % m1;
    ll rest = len - y * L2;

    if (rest < 0) return INFLL;
    return rest / L1 + y;
}

namespace sub2 {  // tong A <= 20: thu moi tap cho noi thanh pham
    bool check() {
        return pre[n] <= 20;
    }

    void solve() {
        ll S = pre[n], best = INFLL;
        set<ll> B(pre + 1, pre + n);

        FOD(mask, 0, 1 << (S - 1)) {
            ll last = 0, cut = 0;
            bool ok = true;

            FOR(p, 1, S) {
                if (p < S && !(mask >> (p - 1) & 1)) continue;

                if (p - last != L1 && p - last != L2) {
                    ok = false;
                    break;
                }

                last = p;
                if (p < S && !B.count(p)) cut++;
            }

            if (!ok) continue;
            ll glue = 0;

            for (ll b : B)
                if (!(mask >> (b - 1) & 1)) glue++;

            best = min(best, cut * Cc + glue * Dd);
        }

        cout << best << endl;
    }
}

namespace sub7 {  // DP O(N^2)
    void solve() {
        vector<ll> dp(n + 1, INFLL);
        dp[0] = 0;

        FOR(j, 1, n)
            FOR(i, 0, j - 1)
                if (dp[i] < INFLL) {
                    ll p = minPieces(pre[j] - pre[i]);
                    if (p >= INFLL) continue;
                    ll v = dp[i] + Cc * p - (j < n ? Cc + Dd : 0);

                    dp[j] = min(dp[j], v);
                }

        // cat = (so thanh - 1) - so cho giu; dan = (N - 1) - so cho giu
        cout << dp[n] - Cc + Dd * (n - 1) << endl;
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

    cin >> n >> L1 >> L2 >> Cc >> Dd;
    FOR(i, 1, n) {
        cin >> a[i];
        pre[i] = pre[i - 1] + a[i];
    }

    if (L1 < L2) swap(L1, L2);
    ll x, y;
    g = extgcd(L1, L2, x, y);
    m1 = L1 / g;  // y * L2 = len (mod L1)  <=>  y * (L2/g) = len/g (mod L1/g)
    ll ix, iy;

    extgcd((L2 / g) % m1, m1, ix, iy);
    invL2 = ((ix % m1) + m1) % m1;
    if (m1 == 1) invL2 = 0;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub2::check())
        sub2::solve();
    else
        sub7::solve();

    return 0;
}
