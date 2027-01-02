// Trau: liet ke moi diem nguyen duoc phu, sap theo x + y, lay phan tu thu K.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    long long K;
    cin >> n >> K;
    set<pair<int, int>> S;

    for (int i = 0; i < n; i++) {
        int l, b, r, t;
        cin >> l >> b >> r >> t;

        for (int x = l; x <= r; x++)
            for (int y = b; y <= t; y++) S.insert({x, y});
    }

    vector<int> c;
    for (auto [x, y] : S) c.push_back(x + y);
    sort(c.begin(), c.end());
    cout << c[K - 1] << '\n';
}
