// Trau: DFS tu moi r, tinh min canh va so canh tren duong.
#include <bits/stdc++.h>

using namespace std;
int n;
vector<vector<pair<int, long long>>> g;

int main() {
    cin >> n;
    g.resize(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }

    for (int r = 1; r <= n; r++) {
        long long res = 0;
        function<void(int, int, long long, long long)> dfs = [&](int u, int p, long long mn,
                                                                 long long d) {
            if (u != r) res = (res + mn % 998244353 * (d * d % 998244353)) % 998244353;

            for (auto [v, w] : g[u])
                if (v != p) dfs(v, u, min(mn, w), d + 1);
        };

        dfs(r, 0, LLONG_MAX, 0);
        cout << res << '\n';
    }
}
