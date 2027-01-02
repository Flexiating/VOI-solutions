// Trau: Floyd, ket qua cho i la d[i][i] voi d[i][i] khoi tao vo cung.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int n, m;
        cin >> n >> m;
        const long long INF = 1e18;
        vector<vector<long long>> d(n + 1, vector<long long>(n + 1, INF));

        for (int i = 0; i < m; i++) {
            int u, v;
            long long c;
            cin >> u >> v >> c;
            d[u][v] = min(d[u][v], c);
        }

        for (int k = 1; k <= n; k++)
            for (int i = 1; i <= n; i++)
                for (int j = 1; j <= n; j++)
                    if (d[i][k] < INF && d[k][j] < INF) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);

        for (int i = 1; i <= n; i++) cout << (d[i][i] >= INF ? -1 : d[i][i]) << '\n';
    }
}
