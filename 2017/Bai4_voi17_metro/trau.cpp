// Trau: Bellman-Ford tren trang thai "vua di qua tuyen i" voi chi phi chuyen tuyen F(i, j) day du.
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int main() {
    int n, m, u, v;
    ll dl;
    cin >> n >> m >> u >> v >> dl;
    vector<array<ll, 3>> e(m + 1);

    for (int k = 1; k <= m; k++) cin >> e[k][0] >> e[k][1] >> e[k][2];

    if (u == v) {
        cout << 0 << '\n';
        return 0;
    }

    const ll INF = LLONG_MAX / 4;
    vector<ll> d(m + 1, INF);

    for (int k = 1; k <= m; k++)
        if (e[k][0] == u) d[k] = e[k][2];

    for (int it = 0; it < 2 * m + 2; it++)
        for (int i = 1; i <= m; i++)
            if (d[i] < INF)
                for (int j = 1; j <= m; j++)
                    if (e[j][0] == e[i][1]) d[j] = min(d[j], d[i] + i * dl + j + e[j][2]);

    ll best = INF;
    for (int k = 1; k <= m; k++)
        if (e[k][1] == v) best = min(best, d[k]);

    cout << (best >= INF ? -1 : best) << '\n';
}
