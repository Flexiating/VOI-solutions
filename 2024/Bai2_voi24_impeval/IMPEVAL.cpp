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
const str NAME = "IMPEVAL";

// Nhan xet: sau khi giam canh (u, v), moi Y != u co d1'(Y) <= d1'(u) thi d1'(Y) = d1(Y)
// (neu duong moi toi Y di qua canh thi d1'(Y) > d1'(u)). Tuong tu voi d2.
// => R'(u) = #{Y : d1(Y) <= A, d2(Y) <= B} (khoang cach CU) voi A = d1'(u), B = d2'(u), cong 1 neu
// u khong tu duoc dem.
int n, m, p;
int U[MAXN], V[MAXN];
ll Wt[MAXN];
int T[MAXN];
ll NW[MAXN];
vector<pair<int, ll>> adj[MAXN];

vector<ll> dijkstra(int s, function<ll(int)> w) {
    vector<ll> d(n + 1, LLONG_MAX);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    d[s] = 0;
    pq.push({0, s});

    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();
        if (du != d[u]) continue;

        for (auto [v, id] : adj[u]) {
            ll nd = du + w(id);
            if (nd < d[v]) {
                d[v] = nd;
                pq.push({nd, v});
            }
        }
    }

    return d;
}

namespace sub1 {  // M, P <= 1000: chay lai Dijkstra moi phuong an
    bool check() {
        return m <= 1000 && p <= 1000;
    }

    void solve() {
        FOR(j, 1, p) {
            auto w = [&](int id) {
                return id == T[j] ? NW[j] : Wt[id];
            };

            auto d1 = dijkstra(1, w), d2 = dijkstra(2, w);
            auto rankOf = [&](int x) {
                int c = 0;
                FOR(y, 1, n) c += d1[y] <= d1[x] && d2[y] <= d2[x];
                return c;
            };

            cout << rankOf(U[T[j]]) << " " << rankOf(V[T[j]]) << endl;
        }
    }
}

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

namespace sub5 {  // dem troi 2 chieu offline tren khoang cach cu
    void solve() {
        auto w = [&](int id) {
            return Wt[id];
        };

        auto d1 = dijkstra(1, w), d2 = dijkstra(2, w);

        // moi phuong an sinh 2 truy van (A, B, chi so dinh)
        struct qry {
            ll A, B;
            int x, id;
        };

        vector<qry> qs;
        FOR(j, 1, p) {
            int u = U[T[j]], v = V[T[j]];
            ll nw = NW[j];
            ll a1u = min(d1[u], d1[v] + nw), a2u = min(d2[u], d2[v] + nw);
            ll a1v = min(d1[v], d1[u] + nw), a2v = min(d2[v], d2[u] + nw);

            qs.pb({a1u, a2u, u, 2 * j});
            qs.pb({a1v, a2v, v, 2 * j + 1});
        }

        vector<ll> ys(d2.begin() + 1, d2.end());
        sort(all(ys));
        ys.erase(unique(all(ys)), ys.end());
        vector<int> ord(n);

        iota(all(ord), 1);
        sort(all(ord), [&](int a, int b) { return d1[a] < d1[b]; });
        sort(all(qs), [&](const qry &a, const qry &b) { return a.A < b.A; });
        BIT<int> bit;
        bit.init(ys.size());
        vector<int> res(2 * p + 2);
        int ptr = 0;

        for (auto &qq : qs) {
            while (ptr < n && d1[ord[ptr]] <= qq.A) {
                bit.UPD(lower_bound(all(ys), d2[ord[ptr]]) - ys.begin() + 1, 1);
                ptr++;
            }

            int c = bit.GET(upper_bound(all(ys), qq.B) - ys.begin());
            bool selfCounted = d1[qq.x] <= qq.A && d2[qq.x] <= qq.B;
            res[qq.id] = c + (selfCounted ? 0 : 1);
        }

        FOR(j, 1, p) cout << res[2 * j] << " " << res[2 * j + 1] << endl;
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

    cin >> n >> m >> p;
    FOR(i, 1, m) {
        cin >> U[i] >> V[i] >> Wt[i];
        adj[U[i]].pb({V[i], i});
        adj[V[i]].pb({U[i], i});
    }

    FOR(j, 1, p) cin >> T[j] >> NW[j];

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
