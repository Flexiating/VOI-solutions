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
const str NAME = "FIBSEQ";

// Nguyen ly Dirichlet: k + 1 tong tien to P_0..P_k cua k so dau (k <= n) co hai tong bang nhau mod
// k -> mot doan lien tiep co tong chia het cho k. Luon co dap an. F_i mod k tinh bang nhan ma tran
// (i <= 1e15) hoac lap (i <= 1e6).
int T;
ll n, st, k;

pair<ll, ll> fibPair(ll x, ll mod) {  // (F_x, F_{x+1}) mod, fast doubling
    if (x == 0) return {0, 1 % mod};
    auto [a, b] = fibPair(x >> 1, mod);
    ll c = a * ((2 * b % mod - a + mod) % mod) % mod, d = (a * a + b * b) % mod;

    if (x & 1) return {d, (c + d) % mod};
    return {c, d};
}

void answerFrom(ll f0, ll f1) {  // f0 = F_st mod k, f1 = F_{st+1} mod k
    vector<int> seen(k, -1);
    seen[0] = 0;
    ll s = 0, a = f0, b = f1;

    FOR(j, 1, k) {
        s = (s + a) % k;
        if (seen[s] >= 0) {
            int l = seen[s];
            cout << j - l;
            FOD(x, l, j) cout << " " << st + x;
            cout << endl;

            return;
        }

        seen[s] = j;
        ll c = (a + b) % k;
        a = b;
        b = c;
    }

    cout << 0 << endl;
}

namespace sub3 {  // i <= 1e6: lap tu dau
    bool check() {
        return st <= 1000000;
    }

    void solve() {
        ll a = 0, b = 1 % k;
        FOD(x, 0, st) {
            ll c = (a + b) % k;
            a = b;
            b = c;
        }

        answerFrom(a, b);
    }
}

namespace sub6 {
    void solve() {
        auto [a, b] = fibPair(st, k);
        answerFrom(a, b);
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

    cin >> T;
    while (T--) {
        cin >> n >> st >> k;

#ifdef FORCE
        FORCE::solve();
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        if (sub3::check())
            sub3::solve();
        else
            sub6::solve();
    }

    return 0;
}
