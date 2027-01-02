// Trau: DP tren moi gia tri nguyen b_i trong mot khoang rong, chi in chi phi.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);

    for (auto &x : a) cin >> x;
    int LO = -30, HI = 60;
    vector<long long> f(HI - LO + 1, 0);

    for (int i = 0; i < n; i++) {
        vector<long long> g(HI - LO + 1, LLONG_MAX / 4);
        long long best = LLONG_MAX / 4;

        for (int v = LO; v <= HI; v++) {
            if (i == 0) best = 0;
            g[v - LO] = best + llabs(a[i] - v);
            if (i) best = min(best, f[v - LO]);
        }

        f = g;
    }

    cout << *min_element(f.begin(), f.end()) << '\n';
}
