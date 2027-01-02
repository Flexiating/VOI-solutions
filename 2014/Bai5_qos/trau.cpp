// Trau: DFS moi duong don tu 1 toi t, loc theo QoS, sap theo tu dien, lay thu k.
#include <bits/stdc++.h>

using namespace std;
int n, m, t;
long long k;
vector<vector<pair<int, int>>> g;
vector<pair<long long, vector<int>>> all_;
vector<int> cur;
vector<bool> vis;

void dfs(int v, long long len) {
    if (v == t) {
        all_.push_back({len, cur});
        return;
    }

    for (auto [w, c] : g[v])
        if (!vis[w]) {
            vis[w] = true;
            cur.push_back(w);
            dfs(w, len + c);
            cur.pop_back();
            vis[w] = false;
        }
}

int main() {
    cin >> n >> m >> t >> k;
    g.resize(n + 1);
    int Cmin = INT_MAX;

    for (int i = 0; i < m; i++) {
        int u, v, c;
        cin >> u >> v >> c;
        g[u].push_back({v, c});
        Cmin = min(Cmin, c);
    }

    vis.assign(n + 1, false);
    vis[1] = true;
    cur = {1};
    dfs(1, 0);

    if (all_.empty()) {
        puts("-1");
        return 0;
    }

    long long T = LLONG_MAX;
    for (auto &p : all_) T = min(T, p.first);
    vector<vector<int>> ok;

    for (auto &p : all_)
        if (p.first <= T + Cmin) ok.push_back(p.second);

    sort(ok.begin(), ok.end());
    if ((long long)ok.size() < k) {
        puts("-1");
        return 0;
    }

    auto &p = ok[k - 1];
    printf("%d\n", (int)p.size());
    for (size_t i = 0; i < p.size(); i++) printf("%d%c", p[i], i + 1 < p.size() ? ' ' : '\n');
}
