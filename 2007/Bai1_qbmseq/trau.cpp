#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);

    for (auto &x : a) cin >> x;
    set<long long> T;
    for (long long k = 1, u = 1; u <= 200000000; k++, u += k) T.insert(u);
    int best = 0;

    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++) {
            bool ok = true;
            for (int t = i; t <= j; t++) {
                if (!T.count(a[t])) ok = false;
                if (t > i && a[t] < a[t - 1]) ok = false;
            }

            if (ok) best = max(best, j - i + 1);
        }

    cout << best << '\n';
}
