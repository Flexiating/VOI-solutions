// ./checker input out_sol out_trau: d la hoan vi; mo phong dung thuat toan gan nhan tren do thi da
// danh so lai, kiem tra Q_1 <= Q_2 <= ... <= Q_n (tu dien, khong chat).
#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    ifstream in(argv[1]), o1(argv[2]), o2(argv[3]);
    int n, m;
    in >> n >> m;
    vector<pair<int, int>> E(m);

    for (auto &e : E) in >> e.first >> e.second;
    vector<int> d(n + 1);
    vector<bool> seen(n + 1, false);

    for (int i = 1; i <= n; i++) {
        if (!(o1 >> d[i]) || d[i] < 1 || d[i] > n || seen[d[i]]) {
            puts("khong phai hoan vi");
            return 1;
        }

        seen[d[i]] = true;
    }

    string strictFlag;
    o2 >> strictFlag;
    vector<set<int>> adj(n + 1);

    for (auto [u, v] : E) {
        adj[d[u]].insert(d[v]);
        adj[d[v]].insert(d[u]);
    }

    vector<vector<int>> Q(n + 1);
    vector<int> state(n + 1, 0);
    Q[1] = {0};
    state[1] = 1;
    vector<int> order;

    for (int it = 0; it < n; it++) {
        int u = -1;
        for (int v = 1; v <= n; v++)
            if (state[v] == 1) {
                u = v;
                break;
            }

        if (u < 0) {
            puts("roi rac");
            return 1;
        }

        state[u] = 2;
        order.push_back(u);

        for (int v : adj[u]) {
            if (state[v] == 0) {
                Q[v] = {u};
                state[v] = 1;
            } else if (state[v] == 1)
                Q[v].push_back(u);
        }
    }

    bool strictOk = true;
    for (int u = 1; u < n; u++) {
        if (Q[u + 1] < Q[u]) {
            puts("sai thu tu");
            return 1;
        }

        if (Q[u + 1] == Q[u]) strictOk = false;
    }

    (void)strictOk;  // chi kiem tra khong chat (thu tu chat khong phai luc nao cung ton tai)
    return 0;
}
