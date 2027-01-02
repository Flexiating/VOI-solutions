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
const str NAME = "STRING";

// Doc het thao tac, sap xep moi xau mot lan, roi dung BIT dem xau da co de tim xau thu k.
int n, q;
str s;

struct Op {
    int type, p, l, r;
    char c;
};

vector<Op> op;

void answer(const vector<int> &o) {  // o: chi so cac xau theo thu tu tu dien
    int m = o.size(), lg = 1, cur = 0;
    while (lg * 2 <= m) lg *= 2;
    vector<int> at(m), bit(m + 1);

    FOD(i, 0, m) at[o[i]] = i + 1;
    auto add = [&](int i) {
        for (; i <= m; i += i & -i) bit[i]++;
    };

    add(at[0]);
    for (auto &x : op) {
        if (x.type == 1) {
            add(at[++cur]);
            continue;
        }

        int pos = 0, k = x.p;
        for (int b = lg; b; b /= 2)
            if (pos + b <= m && bit[pos + b] < k) pos += b, k -= bit[pos];

        cout << o[pos] << endl;
    }
}

namespace sub2 {  // N * Q <= 10^7: luu han tung xau
    bool check() {
        return 1LL * n * q <= 10000000;
    }

    void solve() {
        vector<str> v{s};
        for (auto &x : op)
            if (x.type == 1) {
                str t = v[x.p];
                fill(t.begin() + x.l - 1, t.begin() + x.r, x.c);
                v.pb(t);
            }

        vector<int> o(v.size());
        iota(all(o), 0);
        stable_sort(all(o), [&](int a, int b) { return v[a] < v[b]; });
        answer(o);
    }
}

namespace sub5 {  // Cay phan doan ben vung + bam; nut "ca doan la ky tu c" dung chung nen gan doan
                  // chi O(log N)

    const unsigned long long MD = (1ULL << 61) - 1;
    typedef unsigned long long ull;

    ull mul(ull a, ull b) {
        __uint128_t c = (__uint128_t)a * b;
        ull x = (ull)(c & MD) + (ull)(c >> 61);
        return x >= MD ? x - MD : x;
    }

    vector<int> lc, rc;  // la: lc = -1 - ky tu
    vector<ull> h;
    ull pw[21];  // pw[k] = B^(2^k)
    int same[26][21], K = 0, col;

    int node(int l, int r, int k) {  // k: nut dai 2^k
        ull x = mul(h[l], pw[k - 1]) + h[r];
        lc.pb(l);
        rc.pb(r);
        h.pb(x >= MD ? x - MD : x);

        return (int)h.size() - 1;
    }

    int build(int l, int k) {
        if (k == 0) return same[l < n ? s[l] - 'a' : 0][0];
        int a = build(l, k - 1), b = build(l + (1 << (k - 1)), k - 1);
        return node(a, b, k);
    }

    int update(int id, int l, int k, int u, int v) {
        if (u <= l && l + (1 << k) - 1 <= v) return same[col][k];
        int mid = l + (1 << (k - 1)), a = lc[id], b = rc[id];
        if (u < mid) a = update(a, l, k - 1, u, v);
        if (v >= mid) b = update(b, mid, k - 1, u, v);

        return node(a, b, k);
    }

    void solve() {
        while ((1 << K) < n) K++;
        mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
        pw[0] = rng() % (MD - 1000) + 500;
        FOR(k, 1, K) pw[k] = mul(pw[k - 1], pw[k - 1]);
        size_t cap = (2u << K) + 1000 + 2ULL * op.size() * (K + 1);
        lc.reserve(cap);
        rc.reserve(cap);
        h.reserve(cap);

        FOD(c, 0, 26) {
            lc.pb(-1 - c);
            rc.pb(0);
            h.pb(c + 1);
            same[c][0] = (int)h.size() - 1;
            FOR(k, 1, K) same[c][k] = node(same[c][k - 1], same[c][k - 1], k);
        }

        vector<int> root{build(0, K)};
        for (auto &x : op)
            if (x.type == 1) {
                col = x.c - 'a';
                root.pb(update(root[x.p], 0, K, x.l - 1, x.r - 1));
            }

        vector<int> o(root.size());
        iota(all(o), 0);
        sort(all(o), [&](int x, int y) {
            int a = root[x], b = root[y];
            if (h[a] == h[b]) return x < y;

            while (lc[a] >= 0) {  // di xuong vi tri khac nhau dau tien
                int u = lc[a], v = lc[b];
                if (u != v && h[u] != h[v])
                    a = u, b = v;  // chung nut thi khoi doc bam
                else
                    a = rc[a], b = rc[b];
            }

            return lc[a] > lc[b];
        });

        answer(o);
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

    cin >> n >> q >> s;
    op.resize(q);

    for (auto &x : op) {
        cin >> x.type >> x.p;
        if (x.type == 1) cin >> x.l >> x.r >> x.c;
    }

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub2::check())
        sub2::solve();
    else
        sub5::solve();

    return 0;
}
