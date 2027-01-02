// Trau: liet ke moi duong don tu s, giu cac duong ngan nhat toi tung dinh (dem tap duong khac
// nhau).
#include <bits/stdc++.h>

using namespace std;
int n, m, s;
vector<set<int>> g;
vector<int> best;
vector<set<vector<int>>> paths;
vector<int> cur;
vector<bool> vis;

void dfs(int u) {
    int L = cur.size();
    if (best[u] < 0 || L < best[u]) {
        best[u] = L;
        paths[u].clear();
    }

    if (L == best[u]) paths[u].insert(cur);

    for (int v : g[u])
        if (!vis[v]) {
            vis[v] = true;
            cur.push_back(v);
            dfs(v);
            cur.pop_back();
            vis[v] = false;
        }
}

int main() {
    cin >> n >> m >> s;
    g.resize(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].insert(v);
    }

    best.assign(n + 1, -1);
    paths.resize(n + 1);
    vis.assign(n + 1, false);
    vis[s] = true;
    cur = {s};
    dfs(s);
    int a = 0;

    for (int i = 1; i <= n; i++)
        if (paths[i].size() >= 2) a++;

    cout << a << '\n';
}
