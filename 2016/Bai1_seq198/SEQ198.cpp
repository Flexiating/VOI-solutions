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
const str NAME = "SEQ198";

// Giu lai nhieu phan tu nhat. Chia gia tri thanh khoi 9 so: x = 9 * blk + r. Xung dot (hieu 1, 8,
// 9): trong khoi: r va r + 1, va cap (0, 8); giua khoi blk va blk + 1: cung r (hieu 9), r -> r - 1
// (hieu 8), 8 -> 0 (hieu 1). DP tren cac khoi voi mat na 9 bit cac so du duoc giu; trong so = so
// lan xuat hien.
int m;
vector<ll> b;

bool okIn(int s) {
    FOD(r, 0, 8)
        if ((s >> r & 1) && (s >> (r + 1) & 1)) return false;

    if ((s & 1) && (s >> 8 & 1)) return false;
    return true;
}

bool okBetween(int p, int s) {  // p: khoi truoc, s: khoi ngay sau
    if (p & s) return false;    // hieu 9

    FOR(r, 1, 8)
        if ((s >> (r - 1) & 1) && (p >> r & 1))
            return false;  // x = 9blk + r, x + 8 = 9(blk+1) + r - 1

    if ((p >> 8 & 1) && (s & 1)) return false;  // 9blk + 8 va 9(blk+1) + 0
    return true;
}

namespace sub1 {  // m <= 20: thu moi tap con
    bool check() {
        return m <= 20;
    }

    void solve() {
        int best = 0;
        FOD(mask, 0, (int)MASK(m)) {
            bool ok = true;
            int c = __builtin_popcount(mask);
            if (c <= best) continue;

            FOD(i, 0, m)
                if (ok && (mask >> i & 1))
                    FOD(j, 0, m)
                        if (mask >> j & 1) {
                            ll d = b[i] - b[j];
                            if (d == 1 || d == 8 || d == 9) {
                                ok = false;
                                break;
                            }
                        }

            if (ok) best = c;
        }

        cout << m - best << endl;
    }
}

namespace sub2 {
    void solve() {
        map<ll, array<int, 9>> blocks;
        for (ll x : b) {
            auto &a = blocks[x / 9];
            a[x % 9]++;
        }

        vector<int> valid;
        FOD(s, 0, 512)
            if (okIn(s)) valid.pb(s);

        vector<ll> dp(512, -1), nd(512);
        ll prevBlk = LLONG_MIN;
        dp[0] = 0;

        for (auto &[blk, cnt] : blocks) {
            int present = 0;
            FOD(r, 0, 9)
                if (cnt[r]) present |= MASK(r);

            bool adj = (prevBlk != LLONG_MIN && blk == prevBlk + 1);
            ll bestAny = *max_element(all(dp));
            fill(all(nd), -1);

            for (int s : valid) {
                if (s & ~present) continue;
                ll w = 0;

                FOD(r, 0, 9)
                    if (s >> r & 1) w += cnt[r];

                ll bp = -1;
                if (!adj)
                    bp = bestAny;
                else
                    FOD(p, 0, 512)
                        if (dp[p] >= 0 && okBetween(p, s)) bp = max(bp, dp[p]);

                if (bp >= 0) nd[s] = bp + w;
            }

            dp = nd;
            prevBlk = blk;
        }

        cout << m - *max_element(all(dp)) << endl;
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

    cin >> m;
    b.resize(m);
    FOD(i, 0, m) cin >> b[i];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub2::solve();

    return 0;
}
