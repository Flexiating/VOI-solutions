// Trau: tim duong bang BFS tu x, gan modulo, tinh tong truc tiep.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> a(n + 1);

    for (int i = 1; i <= n; i++) cin >> a[i];
    vector<vector<int>> g(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    for (int t = 1; t <= q; t++) {
        int x, y, w;
        cin >> x >> y >> w;
        vector<int> par(n + 1, -1);
        queue<int> Q;

        Q.push(x);
        par[x] = 0;

        while (!Q.empty()) {
            int u = Q.front();
            Q.pop();

            for (int v : g[u])
                if (par[v] == -1) {
                    par[v] = u;
                    Q.push(v);
                }
        }

        for (int v = y; v != 0; v = par[v]) a[v] %= w;
        long long s = 0;
        for (int i = 1; i <= n; i++) s += a[i] % t;
        cout << s << '\n';
    }
}
