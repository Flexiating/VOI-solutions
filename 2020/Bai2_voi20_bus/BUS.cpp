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
const str NAME = "BUS";

// Sap canh A, B theo gia tang dan. Dung i canh A re nhat, g(i) = so canh B re nhat it nhat de s, t
// lien thong. Dap so = min_i (gia canh A thu i) + (gia canh B thu g(i)). g khong tang theo i ->
// chia de tri solve(il, ir, jl, jr) voi DSU hoan tac: DSU luon chua A[1..il] va B[1..jl].
int n, m, s, t;
vector<pair<ll, pii>> EA, EB;

const ll INFLL = 4e18;

struct DSU {
    vector<int> p, sz;
    vector<pii> hist;

    void init(int n) {
        p.resize(n + 1);
        sz.assign(n + 1, 1);
        iota(all(p), 0);
        hist.clear();
    }

    int Find(int u) {
        while (p[u] != u) u = p[u];
        return u;
    }

    void unite(int u, int v) {
        u = Find(u);
        v = Find(v);

        if (u == v) {
            hist.pb({-1, -1});
            return;
        }

        if (sz[u] < sz[v]) swap(u, v);
        p[v] = u;
        sz[u] += sz[v];
        hist.pb({u, v});
    }

    void rollback(int to) {
        while ((int)hist.size() > to) {
            auto [u, v] = hist.back();
            hist.pop_back();

            if (u >= 0) {
                p[v] = v;
                sz[u] -= sz[v];
            }
        }
    }

    bool ok() {
        return Find(s) == Find(t);
    }
} dsu;

ll costA(int i) {
    return i == 0 ? 0 : EA[i - 1].fi;
}

ll costB(int j) {
    return j == 0 ? 0 : EB[j - 1].fi;
}

namespace sub2 {  // n, m <= 5000: thu moi i
    bool check() {
        return n <= 5000 && m <= 5000;
    }

    void solve() {
        ll best = INFLL;
        FOR(i, 0, (int)EA.size()) {
            dsu.init(n);
            FOD(x, 0, i) dsu.unite(EA[x].se.fi, EA[x].se.se);
            int j = 0;

            while (!dsu.ok() && j < (int)EB.size()) {
                dsu.unite(EB[j].se.fi, EB[j].se.se);
                j++;
            }

            if (dsu.ok()) best = min(best, costA(i) + costB(j));
        }

        cout << best << endl;
    }
}

namespace sub4 {
    ll best = INFLL;
    int q;

    void addA(int from, int to) {
        FOR(x, from + 1, to) dsu.unite(EA[x - 1].se.fi, EA[x - 1].se.se);
    }

    void addB(int from, int to) {
        FOR(x, from + 1, to) dsu.unite(EB[x - 1].se.fi, EB[x - 1].se.se);
    }

    void rec(int il, int ir, int jl, int jr) {  // DSU chua A[1..il], B[1..jl]; g(i) thuoc [jl, jr]
                                                // (jr = q + 1: khong lien thong)

        if (il > ir) return;
        int mid = (il + ir) >> 1, save = dsu.hist.size();
        addA(il, mid);
        int g = jl, lim = min(jr, q), save2 = dsu.hist.size();

        while (!dsu.ok() && g < lim) {
            g++;
            dsu.unite(EB[g - 1].se.fi, EB[g - 1].se.se);
        }

        if (!dsu.ok()) g = jr;  // chi xay ra khi jr = q + 1
        if (g <= q) best = min(best, costA(mid) + costB(g));
        dsu.rollback(save2);
        dsu.rollback(save);

        // trai: i < mid -> g(i) >= g(mid)
        {
            int sv = dsu.hist.size();
            int gg = min(g, q);
            addB(jl, max(jl, gg));
            rec(il, mid - 1, max(jl, gg), jr);
            dsu.rollback(sv);
        }

        // phai: i > mid -> g(i) <= g(mid)
        {
            int sv = dsu.hist.size();
            addA(il, min(mid + 1, ir));
            rec(mid + 1, ir, jl, g);
            dsu.rollback(sv);
        }
    }

    void solve() {
        q = EB.size();
        dsu.init(n);
        rec(0, EA.size(), 0, q + 1);
        cout << best << endl;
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

    cin >> n >> m >> s >> t;
    FOR(i, 1, m) {
        int c, u, v;
        ll w;
        cin >> c >> u >> v >> w;
        (c == 1 ? EA : EB).pb({w, {u, v}});
    }

    sort(all(EA));
    sort(all(EB));

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub2::check())
        sub2::solve();
    else
        sub4::solve();

    return 0;
}
