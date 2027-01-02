// Trau: BFS tren cap vi tri (o robot 1, o robot 2) theo thoi gian.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<vector<int>> bad(n + 2, vector<int>(n + 2, 1));

    for (int r = 1; r <= n; r++)
        for (int c = 1; c <= n; c++) bad[r][c] = 0;

    for (int i = 0; i < k; i++) {
        int u, v;
        cin >> u >> v;
        bad[u][v] = 1;
    }

    set<array<int, 4>> cur = {{1, 1, 1, n}};
    for (int t = 0; t <= 4 * n; t++) {
        for (auto &s : cur)
            if (s[0] == s[2] && s[1] == s[3]) {
                cout << t << '\n';
                return 0;
            }

        set<array<int, 4>> nx;
        int d1[3][2] = {{0, 1}, {1, 0}, {1, 1}}, d2[3][2] = {{0, -1}, {1, 0}, {1, -1}};

        for (auto &s : cur)
            for (auto &x : d1)
                for (auto &y : d2) {
                    int a = s[0] + x[0], b = s[1] + x[1], c = s[2] + y[0], d = s[3] + y[1];
                    if (a > n || b > n || c > n || d < 1 || bad[a][b] || bad[c][d]) continue;
                    nx.insert({a, b, c, d});
                }

        cur = nx;
    }

    cout << -1 << '\n';
}
