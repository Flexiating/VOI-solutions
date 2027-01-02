// Trau: DFS moi day doi co do dai <= K (K nho), ghi so lan it nhat cho moi bo co gia tri.
#include <bits/stdc++.h>

using namespace std;
int K, z0, s0, m0;
vector<array<int, 6>> rules;
map<array<int, 3>, int> best;

void go(array<int, 3> c, int dep) {
    if (c[0] >= z0 && c[1] >= s0 && c[2] >= m0) {
        auto it = best.find(c);
        if (it == best.end() || it->second > dep) best[c] = dep;
        return;
    }

    if (dep == K) return;

    for (auto &x : rules) {
        array<int, 3> n = {c[0] - x[0] + x[3], c[1] - x[1] + x[4], c[2] - x[2] + x[5]};
        if (c[0] < x[0] || c[1] < x[1] || c[2] < x[2]) continue;
        if (n[0] > 4 || n[1] > 4 || n[2] > 4) continue;
        go(n, dep + 1);
    }
}

int main() {
    cin >> K;
    array<int, 3> c;
    cin >> c[0] >> c[1] >> c[2] >> z0 >> s0 >> m0;
    array<int, 6> r;
    while (cin >> r[0] >> r[1] >> r[2] >> r[3] >> r[4] >> r[5]) rules.push_back(r);
    go(c, 0);

    if (best.empty()) {
        puts("-1");
        return 0;
    }

    printf("%d\n", (int)best.size());
    for (auto &[k, v] : best) printf("%d %d %d %d\n", k[0], k[1], k[2], v);
}
