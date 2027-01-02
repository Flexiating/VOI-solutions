// Trau: thuc hien tung lenh R / D mot.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int m, n;
    cin >> m >> n;
    vector<vector<long long>> g(m, vector<long long>(n));

    for (auto &r : g)
        for (auto &x : r) cin >> x;

    int q;
    cin >> q;

    while (q--) {
        int p;
        cin >> p;

        if (p == 0) {
            int x, y;
            cin >> x >> y;

            while (x--) {
                auto h = g;
                for (int i = 0; i < m; i++)
                    for (int j = 0; j < n; j++) h[i][j] = g[i][(j + 1) % n];

                g = h;
            }

            while (y--) {
                auto h = g;
                for (int i = 0; i < m; i++)
                    for (int j = 0; j < n; j++) h[i][j] = g[(i + 1) % m][j];

                g = h;
            }
        } else {
            int u, v, s, t;
            cin >> u >> v >> s >> t;
            long long sum = 0;

            for (int i = u; i <= s; i++)
                for (int j = v; j <= t; j++) sum += g[i - 1][j - 1];

            cout << sum << '\n';
        }
    }
}
