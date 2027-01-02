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
const str NAME = "ROAI";

// Robot o (u, 2) thay (v, 0) <=> giao diem voi y = 1 la (u + v) / 2 nam trong khe ho G (phan bu cua
// cac tam chan trong [0, N]). Nhan doi toa do: G2 = 2G. Robot u thay G2 - u. Hai robot cach nhau d:
// phan chung = |G2 ∩ (G2 + d)| = F(d). Dap an = 2 |G2| - min_{d = 1..N} F(d). F tuyen tinh tung
// khuc, diem gay la hieu cac dau mut (so nguyen).
ll n;
int k;
vector<pair<ll, ll>> G;  // cac khe da nhan doi

ll F(ll d) {  // hai con tro
    ll res = 0;
    int j = 0, m = G.size();

    FOD(i, 0, m) {
        while (j < m && G[j].se + d <= G[i].fi) j++;

        for (int t = j; t < m && G[t].fi + d < G[i].se; t++)
            res += max(0LL, min(G[i].se, G[t].se + d) - max(G[i].fi, G[t].fi + d));
    }

    return res;
}

namespace sub123 {  // N <= 20000: thu moi d
    bool check() {
        return n <= 20000;
    }

    void solve() {
        ll tot = 0;
        for (auto [l, r] : G) tot += r - l;
        ll mn = LLONG_MAX;

        FOR(d, 1, n) mn = min(mn, F(d));
        cout << 2 * tot - mn << endl;
    }
}

namespace sub45 {  // quet su kien: moi cap khe dong gop mot hinh thang theo d, doi do doc tai 4
                   // diem

    void solve() {
        ll tot = 0;
        for (auto [l, r] : G) tot += r - l;
        vector<pair<ll, int>> ev;
        int m = G.size();

        ev.reserve(4LL * m * m + 2);
        for (auto [a, b] : G)
            for (auto [c, e] : G) {
                // overlap([a, b], [c + d, e + d]) theo d
                ll p1 = a - e, p2 = min(a - c, b - e), p3 = max(a - c, b - e), p4 = b - c;
                ev.pb({p1, 1});
                ev.pb({p2, -1});
                ev.pb({p3, -1});
                ev.pb({p4, 1});
            }

        ev.pb({1, 0});
        ev.pb({n, 0});  // diem can xet
        sort(all(ev));
        ll val = 0, slope = 0, prv = ev[0].fi, mn = LLONG_MAX;

        for (int i = 0; i < (int)ev.size();) {
            ll t = ev[i].fi;
            val += slope * (t - prv);
            prv = t;
            if (t >= 1 && t <= n) mn = min(mn, val);

            while (i < (int)ev.size() && ev[i].fi == t) {
                slope += ev[i].se;
                i++;
            }
        }

        cout << 2 * tot - mn << endl;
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
    ll last = 0;

    FOR(i, 1, k) {
        ll l, r;
        cin >> l >> r;
        if (l > last) G.pb({2 * last, 2 * l});
        last = r;
    }

    if (n > last) G.pb({2 * last, 2 * n});

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub123::check())
        sub123::solve();
    else
        sub45::solve();

    return 0;
}
