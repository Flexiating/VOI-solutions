// Trau: thu moi duong di bang DFS tu moi the (n nho).
#include <bits/stdc++.h>

using namespace std;
int n, m;
vector<string> c;
vector<long long> p;
set<pair<long long, long long>> L;
long long best = 0;

void go(int i, long long s) {
    best = max(best, s);
    for (int j = i + 1; j < n; j++) {
        bool ok = c[j].size() < c[i].size() && c[i].substr(0, c[j].size()) == c[j];
        if (L.count({p[i], p[j]}) || L.count({p[j], p[i]})) ok = true;
        if (ok) go(j, s + p[j]);
    }
}

int main() {
    cin >> n >> m;
    c.resize(n);
    p.resize(n);
    for (int i = 0; i < n; i++) cin >> c[i] >> p[i];

    for (int i = 0; i < m; i++) {
        long long x, y;
        cin >> x >> y;
        L.insert({x, y});
    }

    for (int i = 0; i < n; i++) go(i, p[i]);
    cout << best << '\n';
}
