// Trau: dung do thi bang cach xet moi cap; voi moi canh thu xoa roi BFS xem con duong khac khong.
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int main() {
    int n;
    cin >> n;
    vector<ll> x1(n), y1(n), x2(n), y2(n);

    for (int i = 0; i < n; i++) {
        ll x, y, p, q;
        cin >> x >> y >> p >> q;
        x1[i] = x;
        x2[i] = p;
        y1[i] = q;
        y2[i] = y;
    }

    vector<pair<int, int>> E;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            // diem chung cua hai bien: hai hinh dong khong giao phan trong, chi can hai hinh dong
            // co diem chung
            if (max(x1[i], x1[j]) <= min(x2[i], x2[j]) && max(y1[i], y1[j]) <= min(y2[i], y2[j]))
                E.push_back({i, j});
        }

    auto reach = [&](int s, int skip) {
        vector<vector<int>> g(n);
        for (int e = 0; e < (int)E.size(); e++)
            if (e != skip) {
                g[E[e].first].push_back(E[e].second);
                g[E[e].second].push_back(E[e].first);
            }

        vector<bool> v(n);
        vector<int> st = {s};
        v[s] = 1;
        int c = 1;

        while (!st.empty()) {
            int u = st.back();
            st.pop_back();

            for (int w : g[u])
                if (!v[w]) {
                    v[w] = 1;
                    c++;
                    st.push_back(w);
                }
        }

        return make_pair(c, v);
    };

    ll best = -1;
    for (int e = 0; e < (int)E.size(); e++) {
        auto [cu, vu] = reach(E[e].first, e);
        if (vu[E[e].second]) continue;
        int cv = reach(E[e].second, e).first;
        ll d = llabs(cu - cv);

        if (best < 0 || d < best) best = d;
    }

    cout << best << '\n';
}
