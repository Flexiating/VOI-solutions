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
const str NAME = "POST";

// Doan [L, R] toan ven <=> moi i trong [L, R]: first[a_i] >= L va last[a_i] <= R.
int n, q;
int a[MAXN * 3], fst[MAXN * 3], lst[MAXN * 3];
int U[MAXN * 3], V[MAXN * 3];
ll ans[MAXN * 3];

namespace sub3 {  // N <= 5000: good[L][R] roi tong tien to 2 chieu
    bool check() {
        return n <= 5000;
    }

    void solve() {
        // P[U][V] = so doan toan ven voi L >= U, R <= V
        vector<vector<int>> P(n + 2, vector<int>(n + 1, 0));

        REP(L, n, 1) {
            int mx = 0, mn = INF;
            vector<int> row(n + 1, 0);

            FOR(R, L, n) {
                mx = max(mx, lst[R]);
                mn = min(mn, fst[R]);
                row[R] = row[R - 1] + (mn >= L && mx <= R);
            }

            FOR(R, 1, n) P[L][R] = P[L + 1][R] + (R >= L ? row[R] : 0);
        }

        FOR(i, 1, q) cout << P[U[i]][V[i]] << endl;
    }
}

namespace sub6 {  // Quet R, f(L) = so "vi pham" cua doan [L, R]; dem lich su so lan f(L) = 0
    // f(L) = #{i in [L, R]: last[a_i] > R} + #{i in [L, R]: first[a_i] < L}
    int mn[MAXN * 12], cnt[MAXN * 12], lz[MAXN * 12], tg[MAXN * 12];
    ll sum[MAXN * 12];

    void build(int k, int l, int r) {
        mn[k] = 0;
        cnt[k] = r - l + 1;
        if (l == r) return;
        int mid = (l + r) >> 1;

        build(k << 1, l, mid);
        build(k << 1 | 1, mid + 1, r);
    }

    void applyAdd(int k, int v) {
        mn[k] += v;
        lz[k] += v;
    }

    void applyTime(int k, int t) {
        if (mn[k] == 0) {
            sum[k] += 1LL * cnt[k] * t;
            tg[k] += t;
        }
    }

    void push(int k) {
        if (lz[k]) {
            applyAdd(k << 1, lz[k]);
            applyAdd(k << 1 | 1, lz[k]);
            lz[k] = 0;
        }

        if (tg[k]) {  // chi con nao co min bang min cha moi duoc cong lich su
            FOR(c, k << 1, k << 1 | 1)
                if (mn[c] == mn[k]) {
                    sum[c] += 1LL * cnt[c] * tg[k];
                    tg[c] += tg[k];
                }

            tg[k] = 0;
        }
    }

    void pull(int k) {
        mn[k] = min(mn[k << 1], mn[k << 1 | 1]);
        cnt[k] = 0;
        if (mn[k << 1] == mn[k]) cnt[k] += cnt[k << 1];
        if (mn[k << 1 | 1] == mn[k]) cnt[k] += cnt[k << 1 | 1];
        sum[k] = sum[k << 1] + sum[k << 1 | 1];
    }

    void add(int k, int l, int r, int u, int v, int val) {
        if (v < l || r < u || u > v) return;

        if (u <= l && r <= v) {
            applyAdd(k, val);
            return;
        }

        push(k);
        int mid = (l + r) >> 1;
        add(k << 1, l, mid, u, v, val);
        add(k << 1 | 1, mid + 1, r, u, v, val);
        pull(k);
    }

    void addTime(int k, int l, int r, int u, int v) {
        if (v < l || r < u) return;

        if (u <= l && r <= v) {
            applyTime(k, 1);
            return;
        }

        push(k);
        int mid = (l + r) >> 1;
        addTime(k << 1, l, mid, u, v);
        addTime(k << 1 | 1, mid + 1, r, u, v);
        pull(k);
    }

    ll get(int k, int l, int r, int u, int v) {
        if (v < l || r < u) return 0;
        if (u <= l && r <= v) return sum[k];
        push(k);
        int mid = (l + r) >> 1;

        return get(k << 1, l, mid, u, v) + get(k << 1 | 1, mid + 1, r, u, v);
    }

    vector<int> endAt[MAXN * 3], qs[MAXN * 3];

    void solve() {
        build(1, 1, n);
        FOR(i, 1, n)
            if (lst[i] > i) endAt[lst[i]].pb(i);

        FOR(i, 1, q) qs[V[i]].pb(i);

        FOR(R, 1, n) {
            if (lst[R] > R) add(1, 1, n, 1, R, 1);          // R chua dong: moi L <= R bi vi pham
            for (int i : endAt[R]) add(1, 1, n, 1, i, -1);  // vi tri i da dong tai R

            if (fst[R] < R)
                add(1, 1, n, fst[R] + 1, R, 1);  // L trong (first, R] cat ngang gia tri a_R

            addTime(1, 1, n, 1, R);
            for (int i : qs[R]) ans[i] = get(1, 1, n, U[i], R);
        }

        FOR(i, 1, q) cout << ans[i] << endl;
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
    vector<int> b(a + 1, a + n + 1);

    sort(all(b));
    b.erase(unique(all(b)), b.end());
    vector<int> F(b.size(), 0), Lt(b.size(), 0);

    FOR(i, 1, n) {
        a[i] = lower_bound(all(b), a[i]) - b.begin();
        if (!F[a[i]]) F[a[i]] = i;
        Lt[a[i]] = i;
    }

    FOR(i, 1, n) fst[i] = F[a[i]], lst[i] = Lt[a[i]];
    FOR(i, 1, q) cin >> U[i] >> V[i];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub3::check())
        sub3::solve();
    else
        sub6::solve();

    return 0;
}
