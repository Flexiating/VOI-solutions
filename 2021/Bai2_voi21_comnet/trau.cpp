// Trau: thu moi tap k dinh; canh (u, v) can thiet khi ca hai phia deu co dinh duoc chon.
#include <bits/stdc++.h>

using namespace std;
int n, k, A, B;
vector<vector<int>> g;
vector<int> par, ord_;

int main() {
    cin >> n >> k >> A >> B;
    g.resize(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    par.assign(n + 1, 0);
    vector<int> st = {1};
    par[1] = -1;

    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        ord_.push_back(u);

        for (int v : g[u])
            if (v != par[u]) {
                par[v] = u;
                st.push_back(v);
            }
    }

    long long res = 0;
    vector<int> sel(n, 0);
    fill(sel.end() - k, sel.end(), 1);

    do {
        vector<int> sub(n + 1, 0);
        for (int i = 0; i < n; i++)
            if (sel[i]) sub[i + 1] = 1;

        for (int i = n - 1; i > 0; i--) {
            int u = ord_[i];
            sub[par[u]] += sub[u];
        }

        int s = 0;
        for (int u = 2; u <= n; u++)
            if (sub[u] > 0 && sub[u] < k) s++;

        if (s >= A && s <= B) res++;
    } while (next_permutation(sel.begin(), sel.end()));

    cout << res << '\n';
}
