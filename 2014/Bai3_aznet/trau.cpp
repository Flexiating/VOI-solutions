// Trau: moi tap n-1 canh, la cay khung thi tinh chi phi; in chi phi nho nhat moi bo.
#include <bits/stdc++.h>

using namespace std;
int p[20];

int f(int x) {
    return p[x] == x ? x : p[x] = f(p[x]);
}

int main() {
    int T;
    cin >> T;

    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<long long> a(n, 0), b(n, 0);

        for (int i = 1; i < n; i++) cin >> a[i];
        for (int i = 1; i < n; i++) cin >> b[i];
        vector<array<int, 3>> e(m);

        for (auto &x : e) cin >> x[0] >> x[1] >> x[2];
        long long best = LLONG_MAX;

        for (int mask = 0; mask < (1 << m); mask++) {
            if (__builtin_popcount(mask) != n - 1) continue;
            for (int i = 1; i <= n; i++) p[i] = i;
            bool ok = true;
            int k = 0;

            for (int i = 0; i < m; i++)
                if (mask >> i & 1) {
                    int x = f(e[i][0]), y = f(e[i][1]);
                    if (x == y) {
                        ok = false;
                        break;
                    }

                    p[x] = y;
                    k += e[i][2] == 1;
                }

            if (ok) best = min(best, a[k] + b[n - 1 - k]);
        }

        cout << best << '\n';
    }
}
