// Trau: thu moi tap canh bi bo (n + 1 canh), kiem tra do thi con lai la hai phia.
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int main() {
    int n;
    cin >> n;
    vector<array<ll, 3>> E;

    for (int i = 1; i <= n; i++) {
        ll p, w;
        cin >> p >> w;
        E.push_back({i, p, w});
    }

    int m;
    cin >> m;
    vector<array<ll, 3>> Q(m);

    for (auto &q : Q) cin >> q[0] >> q[1] >> q[2];
    auto solve = [&](vector<array<ll, 3>> e) {
        int k = e.size();
        ll best = LLONG_MAX;

        for (int mask = 0; mask < (1 << k); mask++) {
            ll c = 0;
            vector<vector<int>> g(n + 1);

            for (int i = 0; i < k; i++) {
                if (mask >> i & 1)
                    c += e[i][2];
                else {
                    g[e[i][0]].push_back(e[i][1]);
                    g[e[i][1]].push_back(e[i][0]);
                }
            }

            if (c >= best) continue;
            vector<int> col(n + 1, -1);
            bool ok = true;

            for (int s = 1; s <= n && ok; s++)
                if (col[s] < 0) {
                    col[s] = 0;
                    vector<int> st = {s};

                    while (!st.empty() && ok) {
                        int u = st.back();
                        st.pop_back();

                        for (int v : g[u]) {
                            if (col[v] < 0) {
                                col[v] = col[u] ^ 1;
                                st.push_back(v);
                            } else if (col[v] == col[u])
                                ok = false;
                        }
                    }
                }

            if (ok) best = c;
        }

        return best;
    };

    cout << solve(E) << '\n';
    for (auto &q : Q) {
        auto e = E;
        e.push_back(q);
        cout << solve(e) << '\n';
    }
}
