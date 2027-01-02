// Trau: liet ke moi duong don 1 -> n; voi duong co thoi gian nho nhat, w can = max nang luong tieu
// giua hai lan nap.
#include <bits/stdc++.h>

using namespace std;
int n, m;
vector<int> st;
vector<vector<array<int, 3>>> g;
long long bestT = LLONG_MAX, bestW = LLONG_MAX;
vector<bool> vis;

void dfs(int u, long long t, long long seg, long long need) {
    if (u == n) {
        if (t < bestT) {
            bestT = t;
            bestW = need;
        } else if (t == bestT)
            bestW = min(bestW, need);

        return;
    }

    for (auto &x : g[u])
        if (!vis[x[0]]) {
            vis[x[0]] = true;
            long long s2 = seg + x[2];
            long long nd = max(need, s2);

            dfs(x[0], t + x[1], st[x[0]] ? 0 : s2, nd);
            vis[x[0]] = false;
        }
}

int main() {
    cin >> n;
    st.resize(n + 1);
    for (int i = 1; i <= n; i++) cin >> st[i];
    cin >> m;
    g.resize(n + 1);

    for (int i = 0; i < m; i++) {
        int a, b, t, c;
        cin >> a >> b >> t >> c;
        g[a].push_back({b, t, c});
        g[b].push_back({a, t, c});
    }

    vis.assign(n + 1, false);
    vis[1] = true;
    dfs(1, 0, 0, 0);
    cout << bestW << '\n';
}
