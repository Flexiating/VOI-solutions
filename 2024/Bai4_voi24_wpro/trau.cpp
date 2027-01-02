// Trau: BFS tren trang thai day cac thanh hien tai (cat, dan) voi tong do dai nho; Dijkstra theo
// chi phi.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    long long L1, L2, C, D;
    cin >> n >> L1 >> L2 >> C >> D;
    vector<int> a(n);

    for (auto &x : a) cin >> x;
    map<vector<int>, long long> dist;
    priority_queue<pair<long long, vector<int>>, vector<pair<long long, vector<int>>>, greater<>>
        pq;

    dist[a] = 0;
    pq.push({0, a});

    while (!pq.empty()) {
        auto [d, v] = pq.top();
        pq.pop();
        if (dist[v] != d) continue;
        bool done = true;

        for (int x : v)
            if (x != L1 && x != L2) done = false;

        if (done) {
            cout << d << '\n';
            return 0;
        }

        for (size_t i = 0; i < v.size(); i++)
            for (int c = 1; c < v[i]; c++) {
                auto w = v;
                w[i] = c;
                w.insert(w.begin() + i + 1, v[i] - c);

                if (!dist.count(w) || dist[w] > d + C) {
                    dist[w] = d + C;
                    pq.push({d + C, w});
                }
            }

        for (size_t i = 0; i + 1 < v.size(); i++) {
            auto w = v;
            w[i] += w[i + 1];
            w.erase(w.begin() + i + 1);

            if (!dist.count(w) || dist[w] > d + D) {
                dist[w] = d + D;
                pq.push({d + D, w});
            }
        }
    }
}
