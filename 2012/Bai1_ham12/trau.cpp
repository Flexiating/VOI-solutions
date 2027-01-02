#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, m, k;
    cin >> n >> m >> k;
    string g;
    cin >> g;
    int best = INT_MAX;

    while (k--) {
        string p;
        cin >> p;

        for (int s = 0; s < n; s++) {
            int d = 0;
            for (int j = 0; j < m; j++) d += g[(s + j) % n] != p[j];
            best = min(best, d);
        }
    }

    cout << best << '\n';
}
