// Trau: thu moi bo so lan bam (0..2) cho tat ca cong tac.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int m, n, k;
    cin >> m >> n >> k;
    vector<vector<int>> a(m, vector<int>(n));

    for (auto &r : a)
        for (auto &x : r) cin >> x;

    vector<array<int, 4>> s(k);
    for (auto &x : s) {
        cin >> x[0] >> x[1] >> x[2] >> x[3];
    }

    int tot = 1;
    for (int i = 0; i < k; i++) tot *= 3;
    long long best = -1;

    for (int code = 0; code < tot; code++) {
        auto b = a;
        int c = code;
        long long cost = 0;

        for (int i = 0; i < k; i++) {
            int p = c % 3;
            c /= 3;
            cost += p;

            for (int u = s[i][0] - 1; u < s[i][2]; u++)
                for (int v = s[i][1] - 1; v < s[i][3]; v++) b[u][v] = (b[u][v] + p) % 3;
        }

        bool ok = b[0][0] != 0;
        for (auto &r : b)
            for (int x : r)
                if (x != b[0][0]) ok = false;

        if (ok && (best < 0 || cost < best)) best = cost;
    }

    cout << best << '\n';
}
