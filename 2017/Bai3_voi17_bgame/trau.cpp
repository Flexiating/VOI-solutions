// Trau: moi tap canh khac rong, lien thong va moi dinh bac chan = mot chu trinh Euler dong; lay max
// (min + max).
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<array<long long, 3>> e(m);

    for (auto &x : e) cin >> x[0] >> x[1] >> x[2];
    long long best = 0;

    for (int mask = 1; mask < (1 << m); mask++) {
        vector<int> deg(n + 1, 0), p(n + 1);
        iota(p.begin(), p.end(), 0);
        function<int(int)> F = [&](int x) {
            return p[x] == x ? x : p[x] = F(p[x]);
        };

        long long mn = LLONG_MAX, mx = LLONG_MIN;
        int comps = 0;
        set<int> vs;

        for (int i = 0; i < m; i++)
            if (mask >> i & 1) {
                deg[e[i][0]]++;
                deg[e[i][1]]++;
                mn = min(mn, e[i][2]);
                mx = max(mx, e[i][2]);
                p[F(e[i][0])] = F(e[i][1]);
                vs.insert(e[i][0]);
                vs.insert(e[i][1]);
            }

        bool ok = true;
        for (int v = 1; v <= n; v++)
            if (deg[v] & 1) ok = false;

        set<int> roots;
        for (int v : vs) roots.insert(F(v));
        if (roots.size() != 1) ok = false;
        if (ok) best = max(best, mn + mx);
    }

    cout << best << '\n';
}
