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
const str NAME = "FBUY";

// W_k^2 = so cap co thu tu (x, y) tren duong di cung loai k (ke ca x = y).
// => Tong = sum_x C[A_x] * through(x) + 2 * sum_{x < y cung loai} C * f(x, y),
// f(x, y) = (so dinh phia x khi bo canh dau tren x->y) * (so dinh phia y) = so xe di qua ca x va y.
// Doi loai mot lang t: tru/cong 2 * C * S(t, k), S(t, k) = sum_{y loai k, y != t} f(t, y).
const ll MOD = 998244353;

int n, k, q;
int A[MAXN * 2];
ll Cc[25];
int TQ[MAXN * 2], BQ[MAXN * 2];
vector<int> adj[MAXN * 2];
int par[MAXN * 2], sz[MAXN * 2], heavy[MAXN * 2], head[MAXN * 2], tin[MAXN * 2], tout[MAXN * 2],
    timer = 0;
ll sumChildC2[MAXN * 2];

ll C2(ll x) {
    return x * (x - 1) / 2;
}

ll through(int x) {  // so xe (u < v) di qua x
    return C2(n) - sumChildC2[x] - C2(n - sz[x]);
}

void buildTree() {  // khong de quy
    vector<int> order;
    order.reserve(n);
    vector<int> st = {1};

    par[1] = 0;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.pb(u);

        for (int v : adj[u])
            if (v != par[u]) {
                par[v] = u;
                st.pb(v);
            }
    }

    REP(i, n - 1, 0) {
        int u = order[i];
        sz[u] = 1;
        heavy[u] = 0;

        for (int v : adj[u])
            if (v != par[u]) {
                sz[u] += sz[v];
                sumChildC2[u] += C2(sz[v]);
                if (!heavy[u] || sz[v] > sz[heavy[u]]) heavy[u] = v;
            }
    }

    // HLD + Euler: duyet heavy truoc
    st = {1};
    head[1] = 1;

    while (!st.empty()) {
        int u = st.back();
        st.pop_back();

        if (u < 0) {
            tout[-u] = timer;
            continue;
        }

        tin[u] = ++timer;
        st.pb(-u);

        for (int v : adj[u])
            if (v != par[u] && v != heavy[u]) {
                head[v] = v;
                st.pb(v);
            }

        if (heavy[u]) {
            head[heavy[u]] = head[u];
            st.pb(heavy[u]);
        }
    }
}

namespace sub1234 {  // N <= 5000: moi lan doi tinh S(t, k) bang cach coi t la goc, O(N)
    bool check() {
        return (ll)n * q <= 50000000LL;
    }

    ll S(int t, int kk) {
        // goc t: side(y, t) = kich thuoc cay con cua y; side(t, y) = n - kich thuoc nhanh chua y
        vector<int> p(n + 1, 0), ord, br(n + 1, 0);
        vector<ll> s(n + 1, 1);
        vector<int> st = {t};

        p[t] = -1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            ord.pb(u);

            for (int v : adj[u])
                if (v != p[u]) {
                    p[v] = u;
                    br[v] = (u == t ? v : br[u]);
                    st.pb(v);
                }
        }

        REP(i, n - 1, 1) s[p[ord[i]]] += s[ord[i]];
        ll res = 0;

        FOR(y, 1, n)
            if (y != t && A[y] == kk) res += s[y] * (n - s[br[y]]);

        return res;
    }

    void solve() {
        ll tot = 0;
        FOR(x, 1, n) tot = (tot + Cc[A[x]] % MOD * (through(x) % MOD)) % MOD;

        FOR(x, 1, n)
            tot = (tot + Cc[A[x]] % MOD * (S(x, A[x]) % MOD)) %
                  MOD;  // moi cap dem 2 lan = 2 * sum x<y

        cout << tot << endl;
        FOR(j, 1, q) {
            int t = TQ[j], b = BQ[j], a = A[t];
            if (a != b) {
                tot = (tot - Cc[a] % MOD * ((through(t) + 2 * S(t, a)) % MOD) % MOD + MOD) % MOD;
                A[t] = b;
                tot = (tot + Cc[b] % MOD * ((through(t) + 2 * S(t, b)) % MOD)) % MOD;
            }

            cout << tot << endl;
        }
    }
}

namespace sub7 {
    template <class T>
    struct BIT {
        int sz;
        vector<T> bit;

        void init(int n) {
            sz = n;
            bit.assign(n + 2, 0);
        }

        void UPD(int x, T v) {
            for (; x <= sz; x += x & -x) bit[x] += v;
        }

        T GET(int x) {
            T r = 0;
            for (; x > 0; x -= x & -x) r += bit[x];
            return r;
        }

        void rangeAdd(int l, int r, T v) {
            UPD(l, v);
            UPD(r + 1, -v);
        }
    };

    BIT<ll> subSz[21], ancCnt[21], ancSz[21], ancH[21];
    vector<vector<ll>> Lt;  // Lt[p][k] = sum con nhe c cua p: sz[c] * SubSum_k(c)
    ll totSz[21];

    ll subSum(int kk, int v) {
        return subSz[kk].GET(tout[v]) - subSz[kk].GET(tin[v] - 1);
    }

    void modify(int y, int kk, int sgn) {  // them (sgn = 1) / bo (sgn = -1) dinh y khoi loai kk
        subSz[kk].UPD(tin[y], sgn * sz[y]);
        ancCnt[kk].rangeAdd(tin[y], tout[y], sgn);
        ancSz[kk].rangeAdd(tin[y], tout[y], sgn * sz[y]);
        ancH[kk].rangeAdd(tin[y], tout[y], sgn * (heavy[y] ? sz[heavy[y]] : 0));
        totSz[kk] += sgn * sz[y];

        for (int v = y; head[v] != 1;) {
            int h = head[v], p = par[h];
            Lt[p][kk] += sgn * (ll)sz[h] * sz[y];
            v = p;
        }
    }

    ll S(int t, int kk) {  // t chua co trong loai kk
        ll cnt = ancCnt[kk].GET(tin[t]), aSz = ancSz[kk].GET(tin[t]), aCh = ancH[kk].GET(tin[t]);
        for (int v = t;
             head[v] != 1;) {  // sua cac canh nhe: con huong ve t la h chu khong phai heavy[p]
            int h = head[v], p = par[h];
            if (A[p] == kk) aCh += sz[h] - sz[heavy[p]];
            v = p;
        }

        ll sub = subSum(kk, t);
        ll other = totSz[kk] - aSz - sub;
        ll part1 = sz[t] * (other + (ll)n * cnt - aCh);
        ll childW = Lt[t][kk] + (heavy[t] ? (ll)sz[heavy[t]] * subSum(kk, heavy[t]) : 0);
        ll part3 = (ll)n * sub - childW;

        return part1 + part3;
    }

    void solve() {
        FOR(kk, 1, k) {
            subSz[kk].init(n);
            ancCnt[kk].init(n);
            ancSz[kk].init(n);
            ancH[kk].init(n);
        }

        Lt.assign(n + 1, vector<ll>(k + 1, 0));
        ll tot = 0;

        FOR(x, 1, n) {
            ll s = S(x, A[x]);
            tot = (tot + Cc[A[x]] % MOD * ((through(x) + 2 * s) % MOD)) % MOD;
            modify(x, A[x], 1);
        }

        cout << tot << endl;
        FOR(j, 1, q) {
            int t = TQ[j], b = BQ[j], a = A[t];
            if (a != b) {
                modify(t, a, -1);
                tot = (tot - Cc[a] % MOD * ((through(t) + 2 * S(t, a)) % MOD) % MOD + MOD) % MOD;
                A[t] = b;
                tot = (tot + Cc[b] % MOD * ((through(t) + 2 * S(t, b)) % MOD)) % MOD;
                modify(t, b, 1);
            }

            cout << tot << endl;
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

    cin >> n >> k >> q;
    FOR(i, 1, n) cin >> A[i];
    FOR(i, 1, k) cin >> Cc[i];

    FOR(i, 1, n - 1) {
        int x, y;
        cin >> x >> y;
        adj[x].pb(y);
        adj[y].pb(x);
    }

    FOR(j, 1, q) cin >> TQ[j] >> BQ[j];
    buildTree();

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1234::check())
        sub1234::solve();
    else
        sub7::solve();

    return 0;
}
