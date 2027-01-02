// Trau: moi phuong an, thu moi bo 3 duong, tinh tong truc tiep tren tung tram.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        long long n;
        int m, q;
        cin >> n >> m >> q;
        vector<long long> r(m), c(m), w(m);

        for (int i = 0; i < m; i++) cin >> r[i] >> c[i] >> w[i];
        auto best = [&]() {
            long long res = 0;
            for (int a = 0; a < 2 * n; a++)
                for (int b = a + 1; b < 2 * n; b++)
                    for (int d = b + 1; d < 2 * n; d++) {
                        long long s = 0;
                        for (int i = 0; i < m; i++) {
                            bool cov = false;
                            for (int x : {a, b, d})
                                if (x < n ? r[i] == x + 1 : c[i] == x - n + 1) cov = true;

                            if (cov) s += w[i];
                        }

                        res = max(res, s);
                    }

            return res;
        };

        cout << best() << '\n';
        while (q--) {
            int t;
            long long dd;
            cin >> t >> dd;
            w[t - 1] += dd;
            cout << best() << '\n';
            w[t - 1] -= dd;
        }
    }
}
