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
const str NAME = "GIFT";

// Nhan xet: chon T tui, moi tui K mon khac loai <=> chon so mon c_i cua loai i
// voi c_i <= min(S_i, T) va tong c_i = T * K (xep vong tron vao T tui).
// => chi phi nho nhat = lay T*K mon re nhat, moi loai toi da min(S_i, T) mon.
// Chi phi tang chat theo T (bo 1 tui) -> loai 2 chat nhi phan T.
int n, q;
int W[MAXN], S[MAXN], id[MAXN];

struct query {
    int type;
    ll M, K, T;
} Q[MAXN];

const ll INFLL = 4e18;

namespace sub1 {  // S_i = 1: cost(T) = tong T*K mon re nhat
    bool check() {
        FOR(i, 1, n)
            if (S[i] != 1) return false;

        return true;
    }

    ll pf[MAXN];

    void solve() {
        vector<int> w(W + 1, W + n + 1);
        sort(all(w));
        FOR(i, 1, n) pf[i] = pf[i - 1] + w[i - 1];

        FOR(i, 1, q) {
            auto [type, M, K, T] = Q[i];
            if (type == 1)
                cout << (T * K <= n && pf[T * K] <= M ? 1 : 0) << endl;
            else {
                ll res = 0;
                for (ll t = 1; t * K <= n && pf[t * K] <= M; t++) res = t;
                cout << res << endl;
            }
        }
    }
}

// Tinh cost(T) truc tiep O(N) tren mang da sap xep theo W
ll costSlow(ll T, ll K) {
    ll need = T * K, res = 0;
    FOR(j, 1, n) {
        int i = id[j];
        ll take = min<ll>(S[i], T);
        if (take >= need) return res + need * W[i];
        need -= take;
        res += take * W[i];
    }

    return INFLL;
}

namespace sub3 {  // N, Q <= 1000
    bool check() {
        return n <= 1000 && q <= 1000;
    }

    void solve() {
        FOR(i, 1, q) {
            auto [type, M, K, T] = Q[i];
            if (type == 1) {
                cout << (costSlow(T, K) <= M ? 1 : 0) << endl;
                continue;
            }

            ll left = 1, right = M / K, res = 0;
            while (left <= right) {
                ll mid = (left + right) >> 1;
                if (costSlow(mid, K) <= M) {
                    res = mid;
                    left = mid + 1;
                } else
                    right = mid - 1;
            }

            cout << res << endl;
        }
    }
}

namespace sub5 {  // Persistent segment tree theo T: version T = loai co S_i < T la "nho" (lay het
                  // S_i)

    // loai "lon" (S_i >= T) lay T mon. Node luu: cnt, cost (cua loai nho), bn, bw (so loai lon,
    // tong W loai lon)
    const int MAXNODE = 40 * MAXN;
    int L[MAXNODE], Rr[MAXNODE], nd = 0;
    ll cnt[MAXNODE], cost[MAXNODE], bn[MAXNODE], bw[MAXNODE];
    int root[MAXN];
    int pos[MAXN];  // vi tri cua loai i trong thu tu W tang

    int build(int l, int r) {
        int k = ++nd;
        if (l == r) {
            bn[k] = 1;
            bw[k] = W[id[l]];
            return k;
        }

        int mid = (l + r) >> 1;
        L[k] = build(l, mid);
        Rr[k] = build(mid + 1, r);
        bn[k] = bn[L[k]] + bn[Rr[k]];
        bw[k] = bw[L[k]] + bw[Rr[k]];

        return k;
    }

    int update(int old, int l, int r, int p) {  // chuyen loai o vi tri p tu lon sang nho
        int k = ++nd;
        L[k] = L[old];
        Rr[k] = Rr[old];

        if (l == r) {
            int i = id[l];
            cnt[k] = S[i];
            cost[k] = 1LL * S[i] * W[i];

            return k;
        }

        int mid = (l + r) >> 1;
        if (p <= mid)
            L[k] = update(L[old], l, mid, p);
        else
            Rr[k] = update(Rr[old], mid + 1, r, p);

        cnt[k] = cnt[L[k]] + cnt[Rr[k]];
        cost[k] = cost[L[k]] + cost[Rr[k]];
        bn[k] = bn[L[k]] + bn[Rr[k]];
        bw[k] = bw[L[k]] + bw[Rr[k]];

        return k;
    }

    int maxS;

    ll costFast(ll T, ll K) {
        int k = root[min<ll>(T, maxS + 1)];
        ll need = T * K;
        if (cnt[k] + T * bn[k] < need) return INFLL;
        ll res = 0;
        int l = 1, r = n;

        while (l < r) {
            int mid = (l + r) >> 1, x = L[k];
            ll c = cnt[x] + T * bn[x];

            if (c >= need) {
                k = x;
                r = mid;
            } else {
                need -= c;
                res += cost[x] + T * bw[x];
                k = Rr[k];
                l = mid + 1;
            }
        }

        return res + need * W[id[l]];
    }

    void solve() {
        maxS = *max_element(S + 1, S + n + 1);
        FOR(j, 1, n) pos[id[j]] = j;
        vector<vector<int>> bySize(maxS + 1);

        FOR(i, 1, n) bySize[S[i]].pb(i);
        root[1] = build(1, n);

        FOR(T, 2, maxS + 1) {
            root[T] = root[T - 1];
            for (int i : bySize[T - 1]) root[T] = update(root[T], 1, n, pos[i]);
        }

        FOR(i, 1, q) {
            auto [type, M, K, T] = Q[i];
            if (type == 1) {
                cout << (costFast(T, K) <= M ? 1 : 0) << endl;
                continue;
            }

            ll left = 1, right = M / K, res = 0;
            while (left <= right) {
                ll mid = (left + right) >> 1;
                if (costFast(mid, K) <= M) {
                    res = mid;
                    left = mid + 1;
                } else
                    right = mid - 1;
            }

            cout << res << endl;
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
    FOR(i, 1, n) cin >> W[i];
    FOR(i, 1, n) cin >> S[i];

    FOR(i, 1, q) {
        cin >> Q[i].type >> Q[i].M >> Q[i].K;
        if (Q[i].type == 1) cin >> Q[i].T;
    }

    FOR(i, 1, n) id[i] = i;
    sort(id + 1, id + n + 1, [&](int x, int y) { return W[x] < W[y]; });

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else if (sub3::check())
        sub3::solve();
    else
        sub5::solve();

    return 0;
}
