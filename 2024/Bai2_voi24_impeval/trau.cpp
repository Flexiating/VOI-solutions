// Trau: Floyd tren do thi moi cho tung phuong an.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, m, p;
    cin >> n >> m >> p;
    vector<int> U(m + 1), V(m + 1);
    vector<long long> W(m + 1);

    for (int i = 1; i <= m; i++) cin >> U[i] >> V[i] >> W[i];

    while (p--) {
        int t;
        long long nw;
        cin >> t >> nw;
        vector<vector<long long>> d(n + 1, vector<long long>(n + 1, LLONG_MAX / 4));

        for (int i = 1; i <= n; i++) d[i][i] = 0;

        for (int i = 1; i <= m; i++) {
            long long w = i == t ? nw : W[i];
            d[U[i]][V[i]] = min(d[U[i]][V[i]], w);
            d[V[i]][U[i]] = min(d[V[i]][U[i]], w);
        }

        for (int k = 1; k <= n; k++)
            for (int i = 1; i <= n; i++)
                for (int j = 1; j <= n; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);

        auto R = [&](int x) {
            int c = 0;
            for (int y = 1; y <= n; y++) c += d[y][1] <= d[x][1] && d[y][2] <= d[x][2];
            return c;
        };

        cout << R(U[t]) << " " << R(V[t]) << '\n';
    }
}
