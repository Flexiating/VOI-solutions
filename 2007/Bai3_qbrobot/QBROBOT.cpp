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
const str NAME = "QBROBOT";

// T* = thoi gian nho nhat 1 -> n (Dijkstra). Chi xet canh nam tren mot duong ngan nhat (d1[u] + t +
// dn[v] = T*) -> DAG theo d1. Chat nhi phan w: tren DAG, best[v] = nang luong con lai lon nhat khi
// toi v (nap day neu co tram). Nhieu nang luong luon tot hon.
int n, m;

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<int> st(n + 1);
        FOR(i, 1, n) cin >> st[i];
        cin >> m;
        vector<array<int, 4>> e(m);
        vector<vector<array<int, 3>>> g(n + 1);

        FOD(i, 0, m) {
            auto &x = e[i];
            cin >> x[0] >> x[1] >> x[2] >> x[3];
            g[x[0]].pb({x[1], x[2], x[3]});
            g[x[1]].pb({x[0], x[2], x[3]});
        }

        auto dij = [&](int src) {
            vector<ll> d(n + 1, LLONG_MAX / 4);
            d[src] = 0;
            priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;

            pq.push({0, src});
            while (!pq.empty()) {
                auto [dv, u] = pq.top();
                pq.pop();
                if (dv != d[u]) continue;

                for (auto &x : g[u])
                    if (d[x[0]] > dv + x[1]) {
                        d[x[0]] = dv + x[1];
                        pq.push({d[x[0]], x[0]});
                    }
            }

            return d;
        };

        vector<ll> d1 = dij(1), dn = dij(n);
        ll T = d1[n];
        vector<int> ord(n);

        iota(all(ord), 1);
        sort(all(ord), [&](int a, int b) { return d1[a] < d1[b]; });
        auto ok = [&](ll w) {
            vector<ll> best(n + 1, -1);
            best[1] = w;

            for (int u : ord) {
                if (best[u] < 0) continue;

                for (auto &x : g[u]) {
                    int v = x[0];
                    if (d1[u] + x[1] + dn[v] != T || d1[v] != d1[u] + x[1]) continue;
                    if (best[u] < x[2]) continue;
                    ll rem = st[v] ? w : best[u] - x[2];

                    best[v] = max(best[v], rem);
                }
            }

            return best[n] >= 0;
        };

        ll lo = 0, hi = 10000LL * n;
        while (lo < hi) {
            ll mid = (lo + hi) / 2;
            if (ok(mid))
                hi = mid;
            else
                lo = mid + 1;
        }

        cout << lo << endl;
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

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
