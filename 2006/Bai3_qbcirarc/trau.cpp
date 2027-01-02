// Trau: liet ke moi mach vong don (n nho), giao cac tap canh.
#include <bits/stdc++.h>

using namespace std;
int n, m;
vector<pair<int, int>> E;
vector<vector<pair<int, int>>> g;
vector<set<int>> cycles;
vector<int> path;
vector<bool> vis;
int start;

void dfs(int u) {
    for (auto [v, id] : g[u]) {
        if (v == start) {
            path.push_back(id);
            cycles.push_back(set<int>(path.begin(), path.end()));
            path.pop_back();
        } else if (v > start && !vis[v]) {
            vis[v] = true;
            path.push_back(id);
            dfs(v);
            path.pop_back();
            vis[v] = false;
        }
    }
}

int main() {
    cin >> n >> m;
    E.resize(m);
    g.resize(n + 1);

    for (int i = 0; i < m; i++) {
        cin >> E[i].first >> E[i].second;
        g[E[i].first].push_back({E[i].second, i});
    }

    vis.assign(n + 1, false);
    for (start = 1; start <= n; start++) {
        vis[start] = true;
        dfs(start);
        vis[start] = false;
    }

    if (cycles.empty()) {
        puts("-1");
        return 0;
    }

    vector<pair<int, int>> res;
    for (int i = 0; i < m; i++) {
        bool all = true;
        for (auto &c : cycles)
            if (!c.count(i)) all = false;

        if (all) res.push_back(E[i]);
    }

    if (res.empty()) {
        puts("-1");
        return 0;
    }

    sort(res.begin(), res.end());
    printf("%d\n", (int)res.size());
    for (auto [u, v] : res) printf("%d %d\n", u, v);
}
