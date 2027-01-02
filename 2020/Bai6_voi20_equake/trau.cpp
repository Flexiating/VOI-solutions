// Trau: thu moi tap r thanh pho nhan them 1 nguoi, tinh chi phi theo luong qua tung canh. Chi in
// tong chi phi.
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int main() {
    int n;
    ll c;
    cin >> n >> c;
    vector<ll> p(n);
    ll P = 0;

    for (auto &x : p) {
        cin >> x;
        P += x;
    }

    vector<array<ll, 3>> E(n - 1);
    vector<vector<int>> g(n);

    for (auto &e : E) {
        cin >> e[0] >> e[1] >> e[2];
        e[0]--;
        e[1]--;
    }

    ll base = P / n;
    int r = P % n;
    ll best = LLONG_MAX;

    for (int mask = 0; mask < (1 << n); mask++) {
        if (__builtin_popcount(mask) != r) continue;
        ll cost = 0;

        for (auto &e : E) {
            // phia chua e[0] khi bo canh
            vector<vector<int>> adj(n);

            for (auto &f : E)
                if (&f != &e) {
                    adj[f[0]].push_back(f[1]);
                    adj[f[1]].push_back(f[0]);
                }

            vector<bool> v(n);
            vector<int> st = {(int)e[0]};
            v[e[0]] = 1;

            while (!st.empty()) {
                int u = st.back();
                st.pop_back();

                for (int w : adj[u])
                    if (!v[w]) {
                        v[w] = 1;
                        st.push_back(w);
                    }
            }

            ll s = 0;
            for (int i = 0; i < n; i++)
                if (v[i]) s += p[i] - base - (mask >> i & 1);

            cost += (llabs(s) + c - 1) / c * e[2];
        }

        best = min(best, cost);
    }

    cout << best << '\n';
}
