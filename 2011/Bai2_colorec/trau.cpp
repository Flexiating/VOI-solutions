// Trau: thu moi bo 4 diem.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> x(n), y(n), c(n);

    for (int i = 0; i < n; i++) cin >> x[i] >> y[i] >> c[i];
    long long ans = 0;

    for (int a = 0; a < n; a++)
        for (int b = 0; b < n; b++)
            for (int d = 0; d < n; d++)
                for (int e = 0; e < n; e++) {
                    // a: trai duoi, b: phai duoi, d: trai tren, e: phai tren
                    if (!(x[a] < x[b] && y[a] == y[b] && x[d] == x[a] && x[e] == x[b] &&
                          y[d] == y[e] && y[d] > y[a]))

                        continue;

                    set<int> s = {c[a], c[b], c[d], c[e]};
                    if (s.size() == 4) ans++;
                }

    cout << ans << '\n';
}
