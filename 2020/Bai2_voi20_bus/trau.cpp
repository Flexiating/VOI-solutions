// Trau: thu moi cap nguong (a, b) trong cac gia, kiem tra lien thong bang BFS.
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int main() {
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    vector<array<ll, 4>> e(m);

    for (auto &x : e) cin >> x[0] >> x[1] >> x[2] >> x[3];
    vector<ll> A = {0}, B = {0};
    for (auto &x : e) (x[0] == 1 ? A : B).push_back(x[3]);
    ll best = LLONG_MAX;

    for (ll a : A)
        for (ll b : B) {
            vector<vector<int>> g(n + 1);
            for (auto &x : e)
                if (x[3] <= (x[0] == 1 ? a : b)) {
                    g[x[1]].push_back(x[2]);
                    g[x[2]].push_back(x[1]);
                }

            vector<bool> vis(n + 1);
            vector<int> st = {s};
            vis[s] = 1;

            while (!st.empty()) {
                int u = st.back();
                st.pop_back();

                for (int v : g[u])
                    if (!vis[v]) {
                        vis[v] = 1;
                        st.push_back(v);
                    }
            }

            if (vis[t]) best = min(best, a + b);
        }

    cout << best << '\n';
}
