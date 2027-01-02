// Trau: liet ke moi duong ngan nhat cua Nam va cua tung ban, moi gio xuat phat (ban de tinh), tinh
// hop cac canh di chung.
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
int n, m, k;
vector<vector<pair<int, ll>>> g;
ll dist[10][10];

vector<vector<int>> paths(int s, int t) {
    vector<vector<int>> res;
    vector<int> cur = {s};
    function<void(int, ll)> go = [&](int u, ll len) {
        if (u == t) {
            if (len == dist[s][t]) res.push_back(cur);
            return;
        }

        for (auto [v, w] : g[u])
            if (len + w + dist[v][t] == dist[s][t]) {
                cur.push_back(v);
                go(v, len + w);
                cur.pop_back();
            }
    };

    go(s, 0);
    return res;
}

int main() {
    cin >> n >> m >> k;
    g.assign(n + 1, {});

    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= n; j++) dist[i][j] = i == j ? 0 : (ll)1e18;

    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
        dist[u][v] = dist[v][u] = min(dist[u][v], w);
    }

    for (int c = 1; c <= n; c++)
        for (int a = 1; a <= n; a++)
            for (int b = 1; b <= n; b++) dist[a][b] = min(dist[a][b], dist[a][c] + dist[c][b]);

    vector<int> a(k + 1), b(k + 1), p(k + 1, 0);
    cin >> a[1] >> b[1];
    for (int i = 2; i <= k; i++) cin >> p[i] >> a[i] >> b[i];
    ll best = 0;

    for (auto &np : paths(a[1], b[1])) {
        int L = np.size() - 1;
        vector<ll> wt(L), tm(L + 1, 0);

        for (int e = 0; e < L; e++) {
            for (auto [v, w] : g[np[e]])
                if (v == np[e + 1]) wt[e] = w;

            tm[e + 1] = tm[e] + wt[e];
        }

        // moi ban: tap cac lua chon (bitmask canh cua Nam)
        vector<vector<int>> opts(k + 1);

        for (int i = 2; i <= k; i++) {
            set<int> st;
            for (auto &fp : paths(a[i], b[i])) {
                vector<ll> ft(fp.size(), 0);
                for (size_t e = 0; e + 1 < fp.size(); e++)
                    for (auto [v, w] : g[fp[e]])
                        if (v == fp[e + 1]) ft[e + 1] = ft[e] + w;

                for (ll off = (p[i] ? -200 : 0); off <= (p[i] ? 200 : 0); off++) {
                    int mask = 0;
                    for (int e = 0; e < L; e++)
                        for (size_t f = 0; f + 1 < fp.size(); f++)
                            if (fp[f] == np[e] && fp[f + 1] == np[e + 1] && off + ft[f] == tm[e])
                                mask |= 1 << e;

                    st.insert(mask);
                }
            }

            opts[i] = vector<int>(st.begin(), st.end());
        }

        function<void(int, int)> rec = [&](int i, int mask) {
            if (i > k) {
                ll s = 0;
                for (int e = 0; e < L; e++)
                    if (mask >> e & 1) s += wt[e];

                best = max(best, s);
                return;
            }

            for (int o : opts[i]) rec(i + 1, mask | o);
        };

        rec(2, 0);
    }

    cout << best << '\n';
}
