// ./checker input out_sol out_trau: YES/NO khop; neu YES thi them canh (u, v) phai lam do thi thong
// suot.
#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    ifstream in(argv[1]), o1(argv[2]), o2(argv[3]);
    int n, m;
    in >> n >> m;
    vector<vector<int>> g(n + 1), rg(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v;
        in >> u >> v;
        g[u].push_back(v);
        rg[v].push_back(u);
    }

    string a, b;
    o1 >> a;
    o2 >> b;
    if (a != b) return 1;
    if (a == "NO") return 0;
    int u, v;

    if (!(o1 >> u >> v) || u < 1 || v < 1 || u > n || v > n || u == v) return 1;
    g[u].push_back(v);
    rg[v].push_back(u);
    auto reach = [&](vector<vector<int>> &G) {
        vector<bool> s(n + 1, false);
        vector<int> st = {1};
        s[1] = true;

        while (!st.empty()) {
            int x = st.back();
            st.pop_back();

            for (int y : G[x])
                if (!s[y]) {
                    s[y] = true;
                    st.push_back(y);
                }
        }

        for (int i = 1; i <= n; i++)
            if (!s[i]) return false;

        return true;
    };

    return reach(g) && reach(rg) ? 0 : 1;
}
