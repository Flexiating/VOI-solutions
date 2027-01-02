// Trau: dung do thi truc tiep theo bo ba chi so khac nhau, DFS duong dai nhat.
#include <bits/stdc++.h>

using namespace std;
int n;
vector<long long> a;
vector<vector<int>> g;
vector<int> memo;

int go(int u) {
    if (memo[u]) return memo[u];
    int b = 1;
    for (int v : g[u]) b = max(b, 1 + go(v));

    return memo[u] = b;
}

int main() {
    cin >> n;
    a.resize(n);
    for (auto &x : a) cin >> x;
    g.resize(n);
    set<pair<int, int>> E;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            for (int k = 0; k < n; k++)
                if (i != j && i != k && j != k && a[k] == a[i] + a[j]) {
                    E.insert({i, k});
                    E.insert({j, k});
                }

    for (auto [u, v] : E) g[u].push_back(v);
    memo.assign(n, 0);
    int best = 0;

    for (int i = 0; i < n; i++) best = max(best, go(i));
    cout << best << '\n';
}
