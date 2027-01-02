// Trau: Bellman-Ford kieu lap tren luoi (cap nhat den khi on dinh).
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, m, p, q, s, t;
    cin >> n >> m >> p >> q >> s >> t;
    set<pair<int, int>> b;

    for (int i = 0; i < m; i++) {
        int r, c;
        cin >> r >> c;
        b.insert({r, c});
    }

    const int INF = 1e9;
    vector<vector<int>> d(n + 1, vector<int>(n + 1, INF));
    d[p][q] = 0;
    bool ch = true;

    while (ch) {
        ch = false;
        for (int r = 1; r <= n; r++)
            for (int c = 1; c <= n; c++) {
                if (d[r][c] == INF) continue;

                for (int dr : {-1, 1})
                    for (int dc : {-1, 1}) {
                        int x = r + dr, y = c + dc;
                        while (x >= 1 && y >= 1 && x <= n && y <= n && !b.count({x, y})) {
                            if (d[x][y] > d[r][c] + 1) {
                                d[x][y] = d[r][c] + 1;
                                ch = true;
                            }

                            x += dr;
                            y += dc;
                        }
                    }
            }
    }

    cout << (d[s][t] == INF ? -1 : d[s][t]) << '\n';
}
