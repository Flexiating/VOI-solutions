#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<array<long long, 4>> a(n);

    for (auto &c : a)
        for (auto &x : c) cin >> x;

    int N = 4 * n;
    long long best = LLONG_MIN;

    for (int mask = 1; mask < (1 << N); mask++) {
        bool ok = true;
        long long s = 0;

        for (int b = 0; b < N && ok; b++)
            if (mask >> b & 1) {
                int j = b / 4, i = b % 4;
                s += a[j][i];
                if (i < 3 && (mask >> (b + 1) & 1)) ok = false;
                if (j + 1 < n && (mask >> (b + 4) & 1)) ok = false;
            }

        if (ok) best = max(best, s);
    }

    cout << best << '\n';
}
