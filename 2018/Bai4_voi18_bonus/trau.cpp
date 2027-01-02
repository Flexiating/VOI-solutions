// Trau: danh dau o cho tung phuong an.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, k, r, p;
    cin >> n >> k >> r >> p;
    vector<vector<long long>> a(n + 1, vector<long long>(n + 1));

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) cin >> a[i][j];

    long long best = 0;
    while (k--) {
        set<pair<int, int>> st;
        for (int h = 0; h < p; h++) {
            int x, y;
            cin >> x >> y;

            for (int i = x; i < x + r; i++)
                for (int j = y; j < y + r; j++) st.insert({i, j});
        }

        long long s = 0;
        for (auto [i, j] : st) s += a[i][j];
        best = max(best, s);
    }

    cout << best << '\n';
}
