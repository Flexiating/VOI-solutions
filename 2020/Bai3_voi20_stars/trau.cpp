// Trau: quay tung ngay mot (d nho), dung lai canh doc bang cach ghep dinh cung x; o don vi nam
// trong neu so canh doc ben trai cat qua tam o la le; dem o nam trong it nhat mot da giac.
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int main() {
    int n;
    ll d;
    cin >> n >> d;
    vector<vector<pair<ll, ll>>> P(n);
    vector<int> R(n);

    for (int s = 0; s < n; s++) {
        int g;
        cin >> g >> R[s];
        P[s].resize(g);
        for (auto &[x, y] : P[s]) cin >> x >> y;
    }

    for (int s = 0; s < n; s++)
        for (ll day = 0; day < d; day++)
            for (int t = 0; t < R[s] / 90; t++) {
                ll cx = P[s][0].first, cy = P[s][0].second;
                for (auto &[x, y] : P[s]) {
                    ll dx = x - cx, dy = y - cy;
                    x = cx + dy;
                    y = cy - dx;
                }
            }

    ll lo = LLONG_MAX, hi = LLONG_MIN, lo2 = LLONG_MAX, hi2 = LLONG_MIN;
    for (auto &p : P)
        for (auto [x, y] : p) {
            lo = min(lo, x);
            hi = max(hi, x);
            lo2 = min(lo2, y);
            hi2 = max(hi2, y);
        }

    vector<vector<array<ll, 3>>> V(n);
    for (int s = 0; s < n; s++) {
        map<ll, vector<ll>> byx;
        for (auto [x, y] : P[s]) byx[x].push_back(y);

        for (auto &[x, v] : byx) {
            sort(v.begin(), v.end());
            for (size_t i = 0; i < v.size(); i += 2) V[s].push_back({x, v[i], v[i + 1]});
        }
    }

    ll area = 0;
    for (ll x = lo; x < hi; x++)
        for (ll y = lo2; y < hi2; y++) {
            bool in = false;
            for (int s = 0; s < n && !in; s++) {
                int c = 0;
                for (auto &e : V[s])
                    if (e[0] <= x && e[1] <= y && y < e[2]) c++;

                if (c % 2) in = true;
            }

            if (in) area++;
        }

    cout << area << '\n';
}
