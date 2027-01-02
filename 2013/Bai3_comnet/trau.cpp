// Trau: liet ke moi cay khung (tap n-1 canh), tim cac cay nho nhat; canh k "khong tiem nang" neu
// khong la cau va khong o cay nao.
#include <bits/stdc++.h>

using namespace std;
int p[20];

int f(int x) {
    return p[x] == x ? x : p[x] = f(p[x]);
}

int main() {
    int T;
    cin >> T;

    while (T--) {
        int n, m, q;
        cin >> n >> m >> q;
        vector<int> u(m + 1), v(m + 1);
        vector<long long> w(m + 1);

        for (int i = 1; i <= m; i++) cin >> u[i] >> v[i] >> w[i];

        while (q--) {
            int k, s;
            cin >> k >> s;
            vector<long long> W = w;

            while (s--) {
                int t;
                long long c;
                cin >> t >> c;
                W[t] = c;
            }

            long long best = LLONG_MAX;
            vector<int> masks;

            for (int mask = 0; mask < (1 << m); mask++) {
                if (__builtin_popcount(mask) != n - 1) continue;
                for (int i = 1; i <= n; i++) p[i] = i;
                bool ok = true;
                long long sum = 0;

                for (int i = 1; i <= m; i++)
                    if (mask >> (i - 1) & 1) {
                        int a = f(u[i]), b = f(v[i]);
                        if (a == b) {
                            ok = false;
                            break;
                        }

                        p[a] = b;
                        sum += W[i];
                    }

                if (!ok) continue;

                if (sum < best) {
                    best = sum;
                    masks.clear();
                }

                if (sum == best) masks.push_back(mask);
            }

            bool inAny = false;
            for (int mk : masks)
                if (mk >> (k - 1) & 1) inAny = true;

            for (int i = 1; i <= n; i++) p[i] = i;
            int comp = n;

            for (int i = 1; i <= m; i++)
                if (i != k) {
                    int a = f(u[i]), b = f(v[i]);
                    if (a != b) {
                        p[a] = b;
                        comp--;
                    }
                }

            cout << (!inAny && comp == 1 ? "YES" : "NO") << '\n';
        }
    }
}
