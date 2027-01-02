#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, m;
    cin >> n;
    vector<long long> p(n);

    for (auto &x : p) cin >> x;
    cin >> m;
    vector<pair<int, int>> c(m);

    for (auto &[u, v] : c) {
        cin >> u >> v;
        u--;
        v--;
    }

    long long best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        bool ok = true;
        for (auto [u, v] : c)
            if ((mask >> u & 1) && !(mask >> v & 1)) ok = false;

        if (!ok) continue;
        long long s = 0;

        for (int i = 0; i < n; i++)
            if (mask >> i & 1) s += p[i];

        best = max(best, s);
    }

    cout << best << '\n';
}
