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
const str NAME = "INTERNET";

// Kruskal tren do thi day du khoang cach Manhattan: canh <= s da noi san (mien phi);
// sau do k lan noi tiep theo cua Kruskal cho chi phi nho nhat (tinh chat tham lam cua matroid).
// Do thi day du qua lon -> chi giu O(n) canh ung vien cua cay khung Manhattan (quet 4 goc phan
// tam).
int n, k;
ll s;
ll X[MAXN], Y[MAXN];
int dsu[MAXN];

int Find(int u) {
    return dsu[u] == u ? u : dsu[u] = Find(dsu[u]);
}

ll kruskal(vector<tuple<ll, int, int>> &e) {
    sort(all(e));
    FOR(i, 1, n) dsu[i] = i;
    ll cost = 0;
    int need = k;

    for (auto [w, u, v] : e) {
        int a = Find(u), b = Find(v);
        if (a == b) continue;
        dsu[a] = b;

        if (w > s) {
            cost += w;
            if (--need == 0) break;
        }
    }

    return cost;
}

namespace sub1 {  // n <= 1000: moi cap
    bool check() {
        return n <= 1000;
    }

    void solve() {
        vector<tuple<ll, int, int>> e;
        FOR(i, 1, n)
            FOR(j, i + 1, n) e.pb({llabs(X[i] - X[j]) + llabs(Y[i] - Y[j]), i, j});

        cout << kruskal(e) << endl;
    }
}

namespace sub4 {
    vector<tuple<ll, int, int>> e;

    template <class T>
    struct BITmin {  // tien to min (gia tri, chi so) tren chieu da nen
        int sz;
        vector<pair<ll, int>> bit;

        void init(int n) {
            sz = n;
            bit.assign(n + 1, {LLONG_MAX, -1});
        }

        void UPD(int x, pair<ll, int> v) {
            for (; x <= sz; x += x & -x) bit[x] = min(bit[x], v);
        }

        pair<ll, int> GET(int x) {
            pair<ll, int> r = {LLONG_MAX, -1};
            for (; x > 0; x -= x & -x) r = min(r, bit[x]);
            return r;
        }
    };

    void sweep(vector<ll> &x, vector<ll> &y) {
        // voi moi i tim j co x_j >= x_i, y_j - x_j >= y_i - x_i va x_j + y_j nho nhat
        vector<int> id(n);
        iota(all(id), 1);
        sort(all(id), [&](int a, int b) { return x[a] != x[b] ? x[a] > x[b] : y[a] > y[b]; });
        vector<ll> keys(n);

        FOD(i, 0, n) keys[i] = y[i + 1] - x[i + 1];
        sort(all(keys));
        keys.erase(unique(all(keys)), keys.end());
        int m = keys.size();

        BITmin<ll> bt;
        bt.init(m);

        for (int i : id) {
            // chi so dao nguoc de truy van "key >= key_i" thanh tien to
            int p = m - (lower_bound(all(keys), y[i] - x[i]) - keys.begin());
            auto best = bt.GET(p);

            if (best.se != -1) e.pb({best.fi - x[i] - y[i], i, best.se});
            bt.UPD(p, {x[i] + y[i], i});
        }
    }

    void solve() {
        vector<ll> x(n + 1), y(n + 1);
        FOR(i, 1, n) {
            x[i] = X[i];
            y[i] = Y[i];
        }

        FOD(dir, 0, 4) {
            if (dir == 1 || dir == 3)
                FOR(i, 1, n) swap(x[i], y[i]);
            else if (dir == 2)
                FOR(i, 1, n) x[i] = -x[i];

            sweep(x, y);
        }

        cout << kruskal(e) << endl;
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

    cin >> n >> s >> k;
    FOR(i, 1, n) cin >> X[i] >> Y[i];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub4::solve();

    return 0;
}
