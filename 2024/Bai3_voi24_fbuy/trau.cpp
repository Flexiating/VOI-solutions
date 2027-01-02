// Trau: voi moi cap (u, v) tim duong di, dem khoi luong tung loai, cong chi phi.
#include <bits/stdc++.h>

using namespace std;

const long long MOD = 998244353;

int main() {
    int n, k, q;
    cin >> n >> k >> q;
    vector<int> A(n + 1);

    for (int i = 1; i <= n; i++) cin >> A[i];
    vector<long long> C(k + 1);
    for (int i = 1; i <= k; i++) cin >> C[i];
    vector<vector<int>> g(n + 1);

    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }

    auto calc = [&]() {
        long long tot = 0;
        for (int u = 1; u <= n; u++) {
            vector<int> par(n + 1, -1);
            queue<int> Q;
            Q.push(u);
            par[u] = 0;

            while (!Q.empty()) {
                int x = Q.front();
                Q.pop();

                for (int y : g[x])
                    if (par[y] == -1) {
                        par[y] = x;
                        Q.push(y);
                    }
            }

            for (int v = u + 1; v <= n; v++) {
                vector<long long> w(k + 1, 0);
                for (int x = v; x; x = par[x]) w[A[x]]++;
                for (int t = 1; t <= k; t++) tot = (tot + C[t] % MOD * (w[t] * w[t] % MOD)) % MOD;
            }
        }

        return tot;
    };

    cout << calc() << '\n';
    while (q--) {
        int t, b;
        cin >> t >> b;
        A[t] = b;
        cout << calc() << '\n';
    }
}
