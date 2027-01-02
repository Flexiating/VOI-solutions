#include <bits/stdc++.h>

using namespace std;

int main() {
    int m, n, k;
    cin >> m >> n >> k;
    vector<vector<long long>> a(m + 1, vector<long long>(n + 1));

    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) cin >> a[i][j];

    auto sum = [&](int x, int y, int u, int v) {
        long long s = 0;
        for (int i = x; i <= u; i++)
            for (int j = y; j <= v; j++) s += a[i][j];

        return s;
    };

    while (k--) {
        int x, y, u, v;
        cin >> x >> y >> u >> v;
        long long S = sum(x, y, u, v), b = LLONG_MAX;

        for (int r = x; r < u; r++) b = min(b, llabs(S - 2 * sum(x, y, r, v)));
        for (int c = y; c < v; c++) b = min(b, llabs(S - 2 * sum(x, y, u, c)));
        cout << b << '\n';
    }
}
