// Trau: thu moi cach tron (chon vi tri cua X trong T bang bitmask).
#include <bits/stdc++.h>

using namespace std;

int main() {
    int Q;
    cin >> Q;

    while (Q--) {
        int m, n;
        cin >> m >> n;
        vector<vector<long long>> c(m, vector<long long>(n));

        for (auto &r : c)
            for (auto &x : r) cin >> x;

        long long best = LLONG_MAX;
        for (int mask = 0; mask < (1 << (m + n)); mask++) {
            if (__builtin_popcount(mask) != m) continue;
            int i = 0, j = 0, last = -1;
            long long s = 0;

            for (int k = 0; k < m + n; k++) {
                int fromX = mask >> k & 1;
                if (last >= 0 && fromX != last) s += c[fromX ? i : i - 1][fromX ? j - 1 : j];

                if (fromX)
                    i++;
                else
                    j++;

                last = fromX;
            }

            best = min(best, s);
        }

        cout << best << '\n';
    }
}
