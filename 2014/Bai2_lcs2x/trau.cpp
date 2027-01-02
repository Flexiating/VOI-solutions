// Trau: moi day con cua A (bitmask), kiem tra dieu kien bo hai va la day con cua B.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int m, n;
        cin >> m >> n;
        vector<long long> A(m), B(n);

        for (auto &x : A) cin >> x;
        for (auto &x : B) cin >> x;
        int best = 0;

        for (int mask = 1; mask < (1 << m); mask++) {
            vector<long long> c;
            for (int i = 0; i < m; i++)
                if (mask >> i & 1) c.push_back(A[i]);

            bool ok = true;
            for (size_t i = 0; i + 1 < c.size(); i++)
                if (2 * c[i] > c[i + 1]) ok = false;

            if (!ok) continue;
            size_t p = 0;

            for (int j = 0; j < n && p < c.size(); j++)
                if (B[j] == c[p]) p++;

            if (p == c.size()) best = max(best, (int)c.size());
        }

        cout << best << '\n';
    }
}
