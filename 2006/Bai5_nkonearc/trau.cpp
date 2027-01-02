// Trau: thu moi canh (u, v) chua co, kiem tra thong suot bang Floyd-Warshall bao dong.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> r(n + 1, vector<int>(n + 1, 0));

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        r[u][v] = 1;
    }

    for (int u = 1; u <= n; u++)
        for (int v = 1; v <= n; v++) {
            if (u == v || r[u][v]) continue;
            auto c = r;
            c[u][v] = 1;
            for (int i = 1; i <= n; i++) c[i][i] = 1;

            for (int k = 1; k <= n; k++)
                for (int i = 1; i <= n; i++)
                    for (int j = 1; j <= n; j++)
                        if (c[i][k] && c[k][j]) c[i][j] = 1;

            bool ok = true;
            for (int i = 1; i <= n; i++)
                for (int j = 1; j <= n; j++)
                    if (!c[i][j]) ok = false;

            if (ok) {
                puts("YES");
                return 0;
            }
        }

    puts("NO");
}
