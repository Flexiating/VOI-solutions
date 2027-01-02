// Trau: moi tap chi so khong lien ke cua A, kiem tra la day con khong lien ke cua B (tham lam: chon
// chi so som nhat hop le).
#include <bits/stdc++.h>

using namespace std;

int main() {
    int m, n;
    cin >> m >> n;
    vector<int> a(m), b(n);

    for (auto &x : a) cin >> x;
    for (auto &x : b) cin >> x;
    int best = 0;

    for (int mask = 1; mask < (1 << m); mask++) {
        if (mask & (mask >> 1)) continue;
        vector<int> c;

        for (int i = 0; i < m; i++)
            if (mask >> i & 1) c.push_back(a[i]);

        int p = 0, last = -2;
        for (int j = 0; j < n && p < (int)c.size(); j++)
            if (j > last + 1 && b[j] == c[p]) {
                p++;
                last = j;
            }

        if (p == (int)c.size()) best = max(best, (int)c.size());
    }

    cout << best << '\n';
}
