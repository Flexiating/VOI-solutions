// Trau: BFS tren (tap dinh da tham, dinh dang dung).
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<vector<int>> g(n);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    while (q--) {
        int s, L, best = 0;
        cin >> s >> L;
        s--;
        vector<vector<int>> d(1 << n, vector<int>(n, -1));
        queue<pair<int, int>> Q;

        Q.push({1 << s, s});
        d[1 << s][s] = 0;

        while (!Q.empty()) {
            auto [m, u] = Q.front();
            Q.pop();
            best = max(best, __builtin_popcount(m));
            if (d[m][u] == L) continue;

            for (int v : g[u]) {
                int &x = d[m | 1 << v][v];
                if (x < 0) x = d[m][u] + 1, Q.push({m | 1 << v, v});
            }
        }

        cout << best << '\n';
    }
}
