// Trau: thu moi tap cap (de quy), kiem tra max tong - min tong <= d.
#include <bits/stdc++.h>

using namespace std;
int n, d, best = 0;
vector<long long> a;
vector<bool> used;

void go(int i, long long mn, long long mx, int c) {
    best = max(best, c);
    while (i < n && used[i]) i++;
    if (i >= n) return;
    used[i] = true;
    go(i + 1, mn, mx, c);

    for (int j = i + 1; j < n; j++)
        if (!used[j]) {
            long long s = a[i] + a[j];
            long long m1 = min(mn, s), m2 = max(mx, s);

            if (m2 - m1 <= d) {
                used[j] = true;
                go(i + 1, m1, m2, c + 1);
                used[j] = false;
            }
        }

    used[i] = false;
}

int main() {
    cin >> n >> d;
    a.resize(n);
    for (auto &x : a) cin >> x;
    used.assign(n, false);
    go(0, LLONG_MAX / 2, LLONG_MIN / 2, 0);
    cout << best << '\n';
}
