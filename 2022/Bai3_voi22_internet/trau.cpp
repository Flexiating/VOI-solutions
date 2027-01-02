// Trau: Prim O(n^2) tren do thi day du; lay cac canh cay > s, sap xep, cong k canh nho nhat.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, k;
    long long s;
    cin >> n >> s >> k;
    vector<long long> x(n), y(n);

    for (int i = 0; i < n; i++) cin >> x[i] >> y[i];
    vector<long long> d(n, LLONG_MAX);
    vector<bool> in(n, false);

    d[0] = 0;
    vector<long long> w;

    for (int it = 0; it < n; it++) {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!in[i] && (u == -1 || d[i] < d[u])) u = i;

        in[u] = true;
        if (it) w.push_back(d[u]);

        for (int v = 0; v < n; v++)
            if (!in[v]) d[v] = min(d[v], llabs(x[u] - x[v]) + llabs(y[u] - y[v]));
    }

    sort(w.begin(), w.end());
    long long c = 0;
    int t = 0;

    for (long long v : w)
        if (v > s && t < k) {
            c += v;
            t++;
        }

    cout << c << '\n';
}
