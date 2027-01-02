// Trau: bo tung dinh a, kiem tra t con den duoc tu s.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    vector<vector<int>> g(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
    }

    int ans = 0;
    for (int a = 1; a <= n; a++) {
        if (a == s || a == t) continue;
        vector<bool> vis(n + 1, false);
        vis[s] = true;
        vis[a] = true;
        vector<int> st = {s};

        while (!st.empty()) {
            int u = st.back();
            st.pop_back();

            for (int v : g[u])
                if (!vis[v]) {
                    vis[v] = true;
                    st.push_back(v);
                }
        }

        if (!vis[t]) ans++;
    }

    cout << ans << '\n';
}
