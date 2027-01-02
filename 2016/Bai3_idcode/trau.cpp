// Trau: thu moi hoan vi, in "strict" neu ton tai cach danh so lam nhan tang chat, nguoc lai "weak".
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> E(m);

    for (auto &e : E) cin >> e.first >> e.second;
    vector<int> d(n);
    iota(d.begin(), d.end(), 1);

    do {
        vector<set<int>> adj(n + 1);
        for (auto [u, v] : E) {
            adj[d[u - 1]].insert(d[v - 1]);
            adj[d[v - 1]].insert(d[u - 1]);
        }

        vector<vector<int>> Q(n + 1);
        vector<int> st(n + 1, 0);
        Q[1] = {0};
        st[1] = 1;
        bool ok = true;

        for (int it = 0; it < n; it++) {
            int u = -1;
            for (int v = 1; v <= n; v++)
                if (st[v] == 1) {
                    u = v;
                    break;
                }

            if (u < 0) {
                ok = false;
                break;
            }

            st[u] = 2;
            for (int v : adj[u]) {
                if (!st[v]) {
                    Q[v] = {u};
                    st[v] = 1;
                } else if (st[v] == 1)
                    Q[v].push_back(u);
            }
        }

        for (int u = 1; u < n && ok; u++)
            if (!(Q[u] < Q[u + 1])) ok = false;

        if (ok) {
            cout << "strict\n";
            return 0;
        }
    } while (next_permutation(d.begin(), d.end()));

    cout << "weak\n";
}
