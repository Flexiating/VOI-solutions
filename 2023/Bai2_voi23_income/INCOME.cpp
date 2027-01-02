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
const str NAME = "INCOME";

// Do thi i -> j voi j thuoc [L_i, R_i]. A_i^(t) = max A_j voi dist(i, j) <= t.
// F_i = max A tren tap dat duoc tu i; A_i doi lan cuoi o nam d_i = khoang cach ngan nhat tu i toi
// mot j co A_j = F_i. Dap so = max d_i + 1. Moi dinh tren duong di ngan nhat do deu co F = F_i ->
// BFS nguoc nhieu nguon chi theo canh cung F.
int n;
ll a[MAXN * 3];
int L[MAXN * 3], R[MAXN * 3];

namespace sub1 {  // N <= 500: mo phong tung nam
    bool check() {
        return n <= 500;
    }

    void solve() {
        vector<ll> cur(a + 1, a + n + 1);
        int t = 0;

        while (true) {
            t++;
            vector<ll> nx(n);

            FOD(i, 0, n) {
                nx[i] = cur[i];
                FOR(j, L[i + 1], R[i + 1]) nx[i] = max(nx[i], cur[j - 1]);
            }

            if (nx == cur) {
                cout << t << endl;
                return;
            }

            cur = nx;
        }
    }
}

namespace sub5 {
    // cay phan doan tren cac dinh k (da sap theo khoa), luu max R cua dinh chua tham; lay ra roi
    // xoa
    int sz;
    vector<int> mx, at;  // mx = max R, at = vi tri dat max
    vector<int> ordR;

    void build(const vector<int> &ord) {
        ordR = ord;
        sz = 1;
        while (sz < (int)ord.size()) sz <<= 1;
        mx.assign(2 * sz, -1);
        at.assign(2 * sz, -1);

        FOD(i, 0, (int)ord.size()) {
            mx[sz + i] = R[ord[i]];
            at[sz + i] = i;
        }

        REP(i, sz - 1, 1) {
            int l = 2 * i, r = 2 * i + 1;
            if (mx[l] >= mx[r]) {
                mx[i] = mx[l];
                at[i] = at[l];
            } else {
                mx[i] = mx[r];
                at[i] = at[r];
            }
        }
    }

    void erase(int p) {
        p += sz;
        mx[p] = -1;

        for (p >>= 1; p; p >>= 1) {
            int l = 2 * p, r = 2 * p + 1;
            if (mx[l] >= mx[r]) {
                mx[p] = mx[l];
                at[p] = at[l];
            } else {
                mx[p] = mx[r];
                at[p] = at[r];
            }
        }
    }

    pii query(int l, int r) {  // (max R, vi tri) tren [l, r]
        pii res = {-1, -1};
        for (l += sz, r += sz + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) {
                res = max(res, {mx[l], at[l]});
                l++;
            }

            if (r & 1) {
                --r;
                res = max(res, {mx[r], at[r]});
            }
        }

        return res;
    }

    void solve() {
        // buoc 1: F theo A giam dan, BFS nguoc tren cac dinh chua gan
        vector<int> ord(n);
        iota(all(ord), 1);
        sort(all(ord), [&](int x, int y) { return L[x] < L[y]; });
        vector<int> Ls(n);

        FOD(i, 0, n) Ls[i] = L[ord[i]];
        build(ord);
        vector<int> pos(n + 1);

        FOD(i, 0, n) pos[ord[i]] = i;
        vector<ll> F(n + 1, -1);
        vector<int> byA(n);

        iota(all(byA), 1);
        sort(all(byA), [&](int x, int y) { return a[x] > a[y]; });

        for (int src : byA) {
            if (F[src] != -1) continue;
            F[src] = a[src];
            erase(pos[src]);
            vector<int> qu = {src};

            for (int h = 0; h < (int)qu.size(); h++) {
                int x = qu[h];
                int hi = upper_bound(all(Ls), x) - Ls.begin() - 1;  // cac k co L_k <= x

                while (hi >= 0) {
                    auto [r, p] = query(0, hi);
                    if (r < x) break;
                    int k = ordR[p];

                    erase(p);
                    F[k] = a[src];
                    qu.pb(k);
                }
            }
        }

        // buoc 2: sap theo (F, L), BFS nguoc nhieu nguon tu cac j co A_j = F_j, chi trong cung nhom
        // F
        sort(all(ord), [&](int x, int y) { return F[x] != F[y] ? F[x] < F[y] : L[x] < L[y]; });
        build(ord);
        FOD(i, 0, n) pos[ord[i]] = i;
        vector<int> d(n + 1, -1), qu;

        FOR(j, 1, n)
            if (a[j] == F[j]) {
                d[j] = 0;
                qu.pb(j);
                erase(pos[j]);
            }

        int best = 0;
        for (int h = 0; h < (int)qu.size(); h++) {
            int x = qu[h];
            best = max(best, d[x]);

            // nhom F[x]: [lo, hi] trong ord, va L <= x
            int lo =
                lower_bound(all(ord), x, [&](int y, int v) { return F[y] < F[v]; }) - ord.begin();

            int hi =
                lower_bound(all(ord), x,
                            [&](int y, int v) { return F[y] != F[v] ? F[y] < F[v] : L[y] <= x; }) -

                ord.begin() - 1;

            while (hi >= lo) {
                auto [r, p] = query(lo, hi);
                if (r < x) break;
                int k = ordR[p];

                erase(p);
                d[k] = d[x] + 1;
                qu.pb(k);
            }
        }

        cout << best + 1 << endl;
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

    cin >> n;
    FOR(i, 1, n) cin >> a[i];
    FOR(i, 1, n) cin >> L[i] >> R[i];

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
