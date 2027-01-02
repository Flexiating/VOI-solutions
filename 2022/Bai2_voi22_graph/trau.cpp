// Trau doc lap: liet ke MOI do thi n dinh, gom theo day dac trung; day hop le khi khop cac o da
// biet, co it nhat mot do thi va moi do thi cua no co bac <= b.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, b;
    cin >> n >> b;
    vector<int> a(n);

    for (auto &x : a) cin >> x;
    vector<pair<int, int>> E;

    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) E.push_back({i, j});

    map<vector<int>, bool> ok;
    for (int m = 0; m < (1 << E.size()); m++) {
        vector<int> f(n, 0), deg(n, 0);
        for (size_t e = 0; e < E.size(); e++)
            if (m >> e & 1) {
                f[E[e].second]++;
                deg[E[e].first]++;
                deg[E[e].second]++;
            }

        bool good = *max_element(deg.begin(), deg.end()) <= b;
        if (!ok.count(f))
            ok[f] = good;
        else
            ok[f] = ok[f] && good;
    }

    long long res = 0;
    for (auto &[f, g] : ok) {
        if (!g) continue;
        bool match = true;

        for (int i = 0; i < n; i++)
            if (a[i] != -1 && a[i] != f[i]) match = false;

        if (match) res++;
    }

    cout << res << '\n';
}
