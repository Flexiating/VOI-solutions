// Trau: thu moi tap nhiem vu duoc lam (2^K), mo phong.
#include <bits/stdc++.h>

using namespace std;
int n;
vector<vector<int>> g;
vector<long long> w;

long long pathMax(int s, int t) {
    vector<int> par(n + 1, -1);
    queue<int> q;
    q.push(s);
    par[s] = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : g[u])
            if (par[v] == -1) {
                par[v] = u;
                q.push(v);
            }
    }

    long long r = 0;
    for (int v = t; v; v = par[v]) r = max(r, w[v]);
    return r;
}

int main() {
    cin >> n;
    w.resize(n + 1);
    for (int i = 1; i <= n; i++) cin >> w[i];
    g.resize(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    int k;
    cin >> k;
    vector<int> U(k), V(k);

    for (int i = 0; i < k; i++) cin >> U[i] >> V[i];
    long long best = 0;

    for (int m = 0; m < (1 << k); m++) {
        int cur = 1;
        long long s = 0;
        bool ok = true;

        for (int i = 0; i < k && ok; i++)
            if (m >> i & 1) {
                if (U[i] != cur)
                    ok = false;
                else {
                    s += pathMax(U[i], V[i]);
                    cur = V[i];
                }
            }

        if (ok) best = max(best, s);
    }

    cout << best << '\n';
}
