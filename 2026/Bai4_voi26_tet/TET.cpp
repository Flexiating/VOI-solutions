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
const str NAME = "TET";

// Nhan xet (giong AtCoder AGC019 B): so day khac nhau sau <= 1 lan dao
// = 1 + so cap (i < j) co B_i != B_j = 1 + C(M, 2) - tong C(cnt_v, 2).
int n, q;
int a[MAXN * 2], p[MAXN * 2];

ll C2(ll x) {
    return x * (x - 1) / 2;
}

namespace sub123 {  // Q = 1: tinh truc tiep tren 2 doan
    bool check() {
        return q == 1;
    }

    ll calc(int l, int r) {
        if (l > r) return 0;
        map<int, int> cnt;
        ll same = 0;

        FOR(i, l, r) same += cnt[a[i]]++;
        return 1 + C2(r - l + 1) - same;
    }

    void solve() {
        cout << max(calc(1, p[1] - 1), calc(p[1] + 1, n)) << endl;
    }
}

namespace sub4 {  // Lam nguoc: them dia lai, DSU gop nho vao lon, do da dang chi tang khi gop
    int par[MAXN * 2];
    ll same[MAXN * 2];
    int sz[MAXN * 2];
    map<int, int> *cnt[MAXN * 2];
    bool on[MAXN * 2], removed[MAXN * 2];

    int Find(int u) {
        return par[u] == u ? u : par[u] = Find(par[u]);
    }

    ll val(int u) {
        return 1 + C2(sz[u]) - same[u];
    }

    int Union(int u, int v) {
        u = Find(u);
        v = Find(v);
        if (cnt[u]->size() < cnt[v]->size()) swap(u, v);

        for (auto [x, c] : *cnt[v]) {
            int &cu = (*cnt[u])[x];
            same[u] += 1LL * cu * c;
            cu += c;
        }

        same[u] += same[v];
        sz[u] += sz[v];
        delete cnt[v];
        cnt[v] = nullptr;
        par[v] = u;

        return u;
    }

    void solve() {
        FOR(i, 1, q) removed[p[i]] = true;
        ll best = 0;
        auto activate = [&](int i) {
            on[i] = true;
            par[i] = i;
            sz[i] = 1;
            same[i] = 0;
            cnt[i] = new map<int, int>();
            (*cnt[i])[a[i]] = 1;
            int r = i;

            if (i > 1 && on[i - 1]) r = Union(r, i - 1);
            if (i < n && on[i + 1]) r = Union(r, i + 1);
            best = max(best, val(Find(i)));
        };

        FOR(i, 1, n)
            if (!removed[i]) activate(i);

        vector<ll> res(q + 1);
        REP(j, q, 1) {
            res[j] = best;
            activate(p[j]);
        }

        FOR(j, 1, q) cout << res[j] << endl;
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
    FOR(i, 1, n) cin >> a[i];
    FOR(i, 1, q) cin >> p[i];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub123::check())
        sub123::solve();
    else
        sub4::solve();

    return 0;
}
