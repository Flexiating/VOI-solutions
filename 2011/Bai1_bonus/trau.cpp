#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<vector<long long>> a(n, vector<long long>(n));

    for (auto &r : a)
        for (auto &x : r) cin >> x;

    long long best = 0;
    for (int i = 0; i + k <= n; i++)
        for (int j = 0; j + k <= n; j++) {
            long long s = 0;
            for (int x = 0; x < k; x++)
                for (int y = 0; y < k; y++) s += a[i + x][j + y];

            best = max(best, s);
        }

    cout << best << '\n';
}
