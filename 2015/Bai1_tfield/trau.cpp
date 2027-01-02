// Trau: thu moi tap khoang doi mau (<= k) va mau moi; tinh vung cung mau lon nhat bang cach quet.
#include <bits/stdc++.h>

using namespace std;
typedef long double ld;

int main() {
    int m, k;
    cin >> m >> k;
    vector<pair<ld, int>> p(m);

    for (auto &[a, c] : p) {
        int n;
        cin >> n >> c;
        vector<ld> x(n), y(n);

        for (int j = 0; j < n; j++) cin >> x[j] >> y[j];
        ld s = 0;

        for (int j = 0; j < n; j++) {
            int q = (j + 1) % n;
            s += x[j] * y[q] - x[q] * y[j];
        }

        a = fabsl(s) / 2;
    }

    sort(p.begin(), p.end());
    vector<ld> ring(m);
    for (int i = 0; i < m; i++) ring[i] = p[i].first - (i ? p[i - 1].first : 0);
    ld best = 0;

    for (int mask = 0; mask < (1 << m); mask++) {
        if (__builtin_popcount(mask) > k) continue;

        for (int c = 1; c <= m; c++) {
            ld cur = 0;
            for (int i = 0; i < m; i++) {
                int col = (mask >> i & 1) ? c : p[i].second;
                if (col == c) {
                    cur += ring[i];
                    best = max(best, cur);
                } else
                    cur = 0;
            }
        }
    }

    printf("%.1Lf\n", best);
}
