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
const str NAME = "QBSEGPAR";

// Chat nhi phan M. Voi M co dinh: lo[i] / hi[i] = so doan it nhat / nhieu nhat de chia a[1..i] sao
// cho moi doan co tong <= M. Doan (j, i] hop le <=> S[j] >= S[i] - M. Tap so doan kha thi la mot
// doan [lo, hi], nen M dat khi lo[n] <= k <= hi[n]. Lay min / max tren cac j co S[j] >= S[i] - M
// bang cay Fenwick theo thu tu nen S. O(n log n log C).
int n, k;

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<ll> S(n + 1, 0);
        FOR(i, 1, n) {
            ll a;
            cin >> a;
            S[i] = S[i - 1] + a;
        }

        vector<ll> xs(all(S));
        sort(all(xs));
        xs.erase(unique(all(xs)), xs.end());
        int K = xs.size();
        const int BIG = 1e9;
        auto ok = [&](ll M) {
            // Fenwick tren chi so dao (lon -> nho) de hoi "S[j] >= x" thanh hoi tien to.
            vector<int> mn(K + 1, BIG), mx(K + 1, -BIG);
            auto pos = [&](ll v) {
                return K - (int)(lower_bound(all(xs), v) - xs.begin());
            };  // 1..K, S lon -> chi so nho

            auto upd = [&](int p, int a, int b) {
                for (; p <= K; p += p & -p) {
                    mn[p] = min(mn[p], a);
                    mx[p] = max(mx[p], b);
                }
            };

            auto qry = [&](int p, int &a, int &b) {
                a = BIG;
                b = -BIG;

                for (; p > 0; p -= p & -p) {
                    a = min(a, mn[p]);
                    b = max(b, mx[p]);
                }
            };

            upd(pos(S[0]), 0, 0);
            int lo = BIG, hi = -BIG;

            FOR(i, 1, n) {
                ll need = S[i] - M;
                int idx = lower_bound(all(xs), need) -
                          xs.begin();  // cac S[j] >= need: chi so sap xep >= idx

                int a, b;
                qry(K - idx, a, b);
                lo = a >= BIG ? BIG : a + 1;
                hi = b <= -BIG ? -BIG : b + 1;
                if (lo < BIG) upd(pos(S[i]), lo, hi);
            }

            return lo <= k && k <= hi;
        };

        ll L = -1000000000LL, H = 1000000000LL;
        while (L < H) {
            ll mid = L + (H - L) / 2;
            if (ok(mid))
                H = mid;
            else
                L = mid + 1;
        }

        cout << L << endl;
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

    cin >> n >> k;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
