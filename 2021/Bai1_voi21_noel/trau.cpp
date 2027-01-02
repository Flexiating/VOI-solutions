// Trau: thu moi m giam dan, thu moi cach chon 2m chi so (bitmask) cho n nho.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, d;
    cin >> n >> d;
    int N = 2 * n;
    vector<int> c(N);

    for (auto &x : c) cin >> x;
    int best = 0;

    for (int mask = 0; mask < (1 << N); mask++) {
        int k = __builtin_popcount(mask);
        if (k % 2 || k / 2 <= best) continue;
        vector<int> id;

        for (int i = 0; i < N; i++)
            if (mask >> i & 1) id.push_back(c[i]);

        int m = k / 2;
        bool ok = true;

        for (int t = 0; t < m; t++)
            if (abs(id[t] - id[m + t]) > d) ok = false;

        if (ok) best = m;
    }

    cout << best << '\n';
}
