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
const str NAME = "LIGHT";

// Moi cong tac bam p in {0, 1, 2} lan (mod 3). Duyet o theo hang roi cot: moi cong tac co goc tren
// trai dung truoc (u, v) da quyet dinh, nen gia tri o (u, v) da biet; neu (u, v) co cong tac thi p
// bi ep = (T - gia tri) mod 3, khong thi phai bang T. Thu ca hai mau dich T = 1, 2. Cong hinh chu
// nhat bang mang hieu 2 chieu, tong tien to tinh dan. O(mn + k).
int m, n, k;
vector<int> a;
vector<int> sx, sy;  // sx, sy: goc duoi phai cua cong tac tai o (u, v), -1 neu khong co

ll tryTarget(int T) {
    int W = n + 2;
    vector<int> Dm((m + 2) * W, 0), S((m + 2) * W, 0);
    auto id = [&](int u, int v) {
        return u * W + v;
    };

    ll cost = 0;
    FOR(u, 1, m)
        FOR(v, 1, n) {
            int cur = (S[id(u - 1, v)] + S[id(u, v - 1)] - S[id(u - 1, v - 1)] + Dm[id(u, v)]) % 3;
            cur = (cur + 3) % 3;
            int val = (a[id(u, v)] + cur) % 3;
            int sw = (u - 1) * n + (v - 1);

            if (sx[sw] >= 0) {
                int p = ((T - val) % 3 + 3) % 3;
                if (p) {
                    cost += p;
                    int x = sx[sw], y = sy[sw];
                    Dm[id(u, v)] += p;
                    Dm[id(u, y + 1)] -= p;
                    Dm[id(x + 1, v)] -= p;
                    Dm[id(x + 1, y + 1)] += p;
                    cur = (cur + p) % 3;
                    val = T;
                }
            }

            if (val != T) return -1;
            S[id(u, v)] = cur;
        }

    return cost;
}

namespace sub1 {  // m = 1, n <= 10: thu moi so lan bam
    bool check() {
        return m == 1 && n <= 10;
    }

    void solve() {
        vector<int> sws;
        FOD(i, 0, m * n)
            if (sx[i] >= 0) sws.pb(i);

        int K = sws.size();
        ll best = -1;
        int tot = 1;

        FOD(i, 0, K) tot *= 3;

        FOD(code, 0, tot) {
            vector<int> val(n + 1);
            FOR(v, 1, n) val[v] = a[1 * (n + 2) + v];
            int c = code;
            ll cost = 0;

            FOD(i, 0, K) {
                int p = c % 3;
                c /= 3;
                cost += p;
                int col = sws[i] % n + 1;

                FOR(v, col, sy[sws[i]]) val[v] = (val[v] + p) % 3;
            }

            bool ok = true;
            FOR(v, 1, n)
                if (val[v] != val[1] || val[v] == 0) ok = false;

            if (ok && (best < 0 || cost < best)) best = cost;
        }

        cout << best << endl;
    }
}

namespace sub3 {
    void solve() {
        ll r1 = tryTarget(1), r2 = tryTarget(2);
        if (r1 < 0)
            cout << r2 << endl;
        else if (r2 < 0)
            cout << r1 << endl;
        else
            cout << min(r1, r2) << endl;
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

    cin >> m >> n >> k;
    a.assign((m + 2) * (n + 2), 0);

    FOR(u, 1, m)
        FOR(v, 1, n) cin >> a[u * (n + 2) + v];

    sx.assign(m * n, -1);
    sy.assign(m * n, -1);

    FOR(t, 1, k) {
        int r, c, x, y;
        cin >> r >> c >> x >> y;
        sx[(r - 1) * n + (c - 1)] = x;
        sy[(r - 1) * n + (c - 1)] = y;
    }

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub3::solve();

    return 0;
}
