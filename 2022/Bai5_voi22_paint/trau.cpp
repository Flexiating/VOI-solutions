// Trau: tap da giac chua diem B; vung = da giac nho nhat trong B (hoac bang ve) tru cac da giac
// ma tap da giac chua dinh cua no dung bang B.
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int main() {
    ll W, H;
    int n, m, q;
    cin >> W >> H >> n >> m >> q;
    vector<vector<pair<ll, ll>>> P(n, vector<pair<ll, ll>>(m));

    for (auto &p : P)
        for (auto &[x, y] : p) cin >> x >> y;

    auto inPoly = [&](int t, ll x, ll y) {
        auto &p = P[t];
        for (int i = 0; i < m; i++) {
            auto [x1, y1] = p[i];
            auto [x2, y2] = p[(i + 1) % m];
            if ((x2 - x1) * (y - y1) - (y2 - y1) * (x - x1) > 0) return false;
        }

        return true;
    };

    auto area2 = [&](int t) {
        ll s = 0;
        for (int i = 0; i < m; i++) {
            auto [x1, y1] = P[t][i];
            auto [x2, y2] = P[t][(i + 1) % m];
            s += x1 * y2 - x2 * y1;
        }

        return llabs(s);
    };

    auto setOf = [&](ll x, ll y, int skip) {
        vector<int> b;
        for (int t = 0; t < n; t++)
            if (t != skip && inPoly(t, x, y)) b.push_back(t);

        return b;
    };

    while (q--) {
        ll x, y;
        cin >> x >> y;
        auto B = setOf(x, y, -1);
        ll a = 2 * W * H;

        for (int t : B) a = min(a, area2(t));

        for (int t = 0; t < n; t++)
            if (setOf(P[t][0].first, P[t][0].second, t) == B) a -= area2(t);

        printf("%lld.%d\n", a / 2, a % 2 ? 5 : 0);
    }
}
