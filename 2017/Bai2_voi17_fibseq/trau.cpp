// Trau: duyet moi tap con (n nho), in tap dau tien tim duoc hoac 0.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        long long n, i, k;
        cin >> n >> i >> k;
        vector<long long> f(i + n + 2);

        f[1] = f[2] = 1 % k;
        for (long long x = 3; x <= i + n; x++) f[x] = (f[x - 1] + f[x - 2]) % k;
        bool ok = false;

        for (int mask = 1; mask < (1 << n) && !ok; mask++) {
            long long s = 0;
            for (int b = 0; b < n; b++)
                if (mask >> b & 1) s += f[i + b];

            if (s % k == 0) {
                ok = true;
                cout << __builtin_popcount(mask);

                for (int b = 0; b < n; b++)
                    if (mask >> b & 1) cout << ' ' << i + b;

                cout << '\n';
            }
        }

        if (!ok) cout << 0 << '\n';
    }
}
