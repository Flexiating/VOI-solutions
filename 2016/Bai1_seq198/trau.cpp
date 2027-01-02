#include <bits/stdc++.h>

using namespace std;

int main() {
    int m;
    cin >> m;
    vector<long long> b(m);

    for (auto &x : b) cin >> x;
    int best = 0;

    for (int mask = 0; mask < (1 << m); mask++) {
        bool ok = true;
        for (int i = 0; i < m && ok; i++)
            if (mask >> i & 1)
                for (int j = 0; j < m; j++)
                    if (mask >> j & 1) {
                        long long d = b[i] - b[j];
                        if (d == 1 || d == 8 || d == 9) {
                            ok = false;
                            break;
                        }
                    }

        if (ok) best = max(best, __builtin_popcount(mask));
    }

    cout << m - best << '\n';
}
