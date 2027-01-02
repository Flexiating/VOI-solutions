// Trau: thu moi canh bo di va moi cap dinh chua co canh, kiem tra lien thong bang DSU.
#include <bits/stdc++.h>

using namespace std;
int p[100];

int f(int x) {
    return p[x] == x ? x : p[x] = f(p[x]);
}

int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> E(m);
    set<pair<int, int>> has;

    for (auto &[u, v] : E) {
        cin >> u >> v;
        has.insert({min(u, v), max(u, v)});
    }

    long long ans = 0;
    for (int e = 0; e < m; e++)
        for (int a = 1; a <= n; a++)
            for (int b = a + 1; b <= n; b++) {
                if (has.count({a, b})) continue;
                for (int i = 1; i <= n; i++) p[i] = i;
                int comps = n;
                auto uni = [&](int x, int y) {
                    x = f(x);
                    y = f(y);

                    if (x != y) {
                        p[x] = y;
                        comps--;
                    }
                };

                for (int i = 0; i < m; i++)
                    if (i != e) uni(E[i].first, E[i].second);

                uni(a, b);
                if (comps == 1) ans++;
            }

    cout << ans << '\n';
}
