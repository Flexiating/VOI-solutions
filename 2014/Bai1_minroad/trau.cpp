#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, a, b;
    cin >> n >> a >> b;
    vector<pair<long long, int>> t(n);

    for (auto &[d, k] : t) cin >> d >> k;
    long long best = -1;

    for (auto [L, x] : t)
        for (auto [Rr, y] : t) {
            if (Rr < L) continue;
            int c1 = 0, c2 = 0;

            for (auto [d, k] : t)
                if (L <= d && d <= Rr) (k == 1 ? c1 : c2)++;

            if (c1 >= a && c2 >= b && (best < 0 || Rr - L < best)) best = Rr - L;
        }

    cout << best << '\n';
}
