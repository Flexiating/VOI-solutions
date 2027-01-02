// Trau: thu moi bo ba, in mot bo hop le hoac -1.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    int N = 2 * n;
    vector<long long> x(N + 1), y(N + 1);

    for (int i = 1; i <= N; i++) cin >> x[i] >> y[i];

    for (int i = 1; i <= N; i++)
        for (int j = i + 1; j <= N; j++)
            for (int k = j + 1; k <= N; k++) {
                int r = (i > n) + (j > n) + (k > n);
                if (r == 0 || r == 3) continue;

                if ((x[j] - x[i]) * (y[k] - y[i]) == (y[j] - y[i]) * (x[k] - x[i])) {
                    cout << i << " " << j << " " << k << '\n';
                    return 0;
                }
            }

    cout << -1 << '\n';
}
