// Trau: thoi gian moi nguoi bang BFS ca hai chieu; Dijkstra tren trang thai (tap nguoi o bo ben
// kia, vi tri den).
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> r(n);

    for (auto &x : r) cin >> x;
    string s;
    cin >> s;
    vector<int> ok(m + 2, 1);

    for (int i = 1; i <= m; i++) ok[i] = s[i - 1] == '0';
    auto bfs = [&](int R, int from, int to) {
        vector<int> d(m + 2, -1);
        deque<int> q = {from};
        d[from] = 0;

        while (!q.empty()) {
            int p = q.front();
            q.pop_front();

            for (int k = 1; k <= R; k++) {
                int x = from < to ? p + k : p - k;
                if (x < 0 || x > m + 1 || !ok[x] || d[x] >= 0) continue;
                d[x] = d[p] + 1;
                q.push_back(x);
            }
        }

        return d[to] < 0 ? (long long)1e12 : (long long)d[to];
    };

    vector<long long> go(n), back(n);
    for (int i = 0; i < n; i++) {
        go[i] = bfs(r[i], 0, m + 1);
        back[i] = bfs(r[i], m + 1, 0);
    }

    int F = (1 << n) - 1;
    vector<long long> D(2 << n, LLONG_MAX);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;

    D[0] = 0;
    pq.push({0, 0});

    while (!pq.empty()) {
        auto [d, st] = pq.top();
        pq.pop();
        if (d != D[st]) continue;
        int mask = st >> 1, side = st & 1;

        if (mask == F) {
            cout << d << '\n';
            return 0;
        }

        auto relax = [&](int ns, long long c) {
            if (d + c < D[ns]) {
                D[ns] = d + c;
                pq.push({D[ns], ns});
            }
        };

        if (side == 0) {
            for (int i = 0; i < n; i++)
                if (!(mask >> i & 1)) {
                    relax(((mask | 1 << i) << 1) | 1, go[i]);
                    for (int j = i + 1; j < n; j++)
                        if (!(mask >> j & 1))
                            relax(((mask | 1 << i | 1 << j) << 1) | 1, max(go[i], go[j]));
                }
        } else
            for (int i = 0; i < n; i++)
                if (mask >> i & 1) relax((mask ^ 1 << i) << 1, back[i]);
    }

    cout << -1 << '\n';
}
