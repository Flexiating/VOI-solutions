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
const str NAME = "PINE";

// Nhan xet: A % w < A / 2 khi w <= A, nen moi A_v chi doi gia tri O(log A) lan.
// Tong (A_v % t) = tong A_v - t * tong floor(A_v / t), voi tong floor(A_v / t) = sum_k #(A_v >=
// k*t).
const int VMAX = 200000;

int n, q;
int a[MAXN * 2];
vector<int> adj[MAXN * 2];
int X[MAXN * 2], Y[MAXN * 2], Wt[MAXN * 2];

template <class T>
struct BIT {
    int sz;
    vector<T> bit;

    void init(int n) {
        sz = n;
        bit.assign(n + 1, 0);
    }

    void UPD(int x, T val) {
        for (; x <= sz; x += x & -x) bit[x] += val;
    }

    T GET(int x) {
        T res = 0;
        for (; x > 0; x -= x & -x) res += bit[x];
        return res;
    }
};

BIT<int> cntv;  // dem so A_v = x (dich 1)
ll total = 0;

void changeVal(int oldv, int newv) {
    cntv.UPD(oldv + 1, -1);
    cntv.UPD(newv + 1, 1);
    total += newv - oldv;
}

ll beauty(int t) {
    ll fl = 0;
    for (int k = t; k <= VMAX; k += t) fl += n - cntv.GET(k);  // so A_v >= k
    return total - 1LL * t * fl;
}

namespace sub1 {  // N, Q <= 5000: di tung dinh tren duong
    bool check() {
        return n <= 5000 && q <= 5000;
    }

    int par[MAXN * 2], dep[MAXN * 2];

    void dfs(int u, int p) {
        for (int v : adj[u])
            if (v != p) {
                par[v] = u;
                dep[v] = dep[u] + 1;
                dfs(v, u);
            }
    }

    void solve() {
        dfs(1, 0);
        FOR(t, 1, q) {
            int x = X[t], y = Y[t], w = Wt[t];
            auto mod = [&](int v) {
                if (a[v] >= w) {
                    changeVal(a[v], a[v] % w);
                    a[v] %= w;
                }
            };

            while (x != y) {
                if (dep[x] < dep[y]) swap(x, y);
                mod(x);
                x = par[x];
            }

            mod(x);
            cout << beauty(t) << endl;
        }
    }
}

namespace sub5 {  // HLD + cay phan doan max: chi xuong nhung nut co max >= w
    int par[MAXN * 2], dep[MAXN * 2], heavy[MAXN * 2], sz[MAXN * 2], head[MAXN * 2], pos[MAXN * 2],
        who[MAXN * 2], cur = 0;

    int mx[MAXN * 8];

    void dfs1(int u, int p) {
        sz[u] = 1;
        heavy[u] = 0;

        for (int v : adj[u])
            if (v != p) {
                par[v] = u;
                dep[v] = dep[u] + 1;
                dfs1(v, u);
                sz[u] += sz[v];
                if (!heavy[u] || sz[v] > sz[heavy[u]]) heavy[u] = v;
            }
    }

    void dfs2(int u, int h) {
        head[u] = h;
        pos[u] = ++cur;
        who[cur] = u;
        if (heavy[u]) dfs2(heavy[u], h);

        for (int v : adj[u])
            if (v != par[u] && v != heavy[u]) dfs2(v, v);
    }

    void build(int k, int l, int r) {
        if (l == r) {
            mx[k] = a[who[l]];
            return;
        }

        int mid = (l + r) >> 1;
        build(k << 1, l, mid);
        build(k << 1 | 1, mid + 1, r);
        mx[k] = max(mx[k << 1], mx[k << 1 | 1]);
    }

    void update(int k, int l, int r, int u, int v, int w) {
        if (v < l || r < u || mx[k] < w) return;

        if (l == r) {
            int x = who[l];
            changeVal(a[x], a[x] % w);
            a[x] %= w;
            mx[k] = a[x];

            return;
        }

        int mid = (l + r) >> 1;
        update(k << 1, l, mid, u, v, w);
        update(k << 1 | 1, mid + 1, r, u, v, w);
        mx[k] = max(mx[k << 1], mx[k << 1 | 1]);
    }

    void solve() {
        // dfs de quy co the sau 2e5: dung ngan xep he thong lon (g++ tren VNOJ ok), giu dang de quy
        // cho de doc
        dfs1(1, 0);
        dfs2(1, 1);
        build(1, 1, n);

        FOR(t, 1, q) {
            int x = X[t], y = Y[t], w = Wt[t];
            while (head[x] != head[y]) {
                if (dep[head[x]] < dep[head[y]]) swap(x, y);
                update(1, 1, n, pos[head[x]], pos[x], w);
                x = par[head[x]];
            }

            if (pos[x] > pos[y]) swap(x, y);
            update(1, 1, n, pos[x], pos[y], w);
            cout << beauty(t) << endl;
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
    cntv.init(VMAX + 1);

    FOR(i, 1, n) {
        cin >> a[i];
        cntv.UPD(a[i] + 1, 1);
        total += a[i];
    }

    FOR(i, 1, n - 1) {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    FOR(t, 1, q) cin >> X[t] >> Y[t] >> Wt[t];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub5::solve();

    return 0;
}
