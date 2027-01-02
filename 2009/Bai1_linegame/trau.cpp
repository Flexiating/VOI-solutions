#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);

    for (auto &x : a) cin >> x;
    long long best = LLONG_MIN;

    for (int mask = 1; mask < (1 << n); mask++) {
        long long s = 0;
        int k = 0;

        for (int i = 0; i < n; i++)
            if (mask >> i & 1) {
                s += k % 2 ? -a[i] : a[i];
                k++;
            }

        best = max(best, s);
    }

    cout << best << '\n';
}
