// Trau: thu moi bo (K_1..K_N), kiem tra dieu kien quan ly va san luong.
#include <bits/stdc++.h>

using namespace std;
int n, S;
vector<long long> Q, W, C;
vector<vector<int>> g;
vector<int> par, K;
long long best = LLONG_MAX;

void go(int i) {
    if (i > n) {
        long long y = 0, c = 0;
        for (int v = 1; v <= n; v++) {
            if (K[v] > 0 && v != 1 && K[par[v]] == 0) return;
            y += K[v] * W[v];
            c += (long long)K[v] * K[v] * C[v];
        }

        if (y >= S) best = min(best, c);
        return;
    }

    for (int k = 0; k <= Q[i]; k++) {
        K[i] = k;
        go(i + 1);
    }
}

int main() {
    cin >> n >> S;
    Q.resize(n + 1);
    W = C = Q;
    for (int i = 1; i <= n; i++) cin >> Q[i] >> W[i] >> C[i];
    g.resize(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    par.assign(n + 1, 0);
    K.assign(n + 1, 0);
    vector<int> st = {1};
    vector<bool> vis(n + 1);

    vis[1] = 1;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();

        for (int v : g[u])
            if (!vis[v]) {
                vis[v] = 1;
                par[v] = u;
                st.push_back(v);
            }
    }

    go(1);
    cout << (best == LLONG_MAX ? -1 : best) << '\n';
}
