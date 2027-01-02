// Trau: de quy tren (l, r, j) khong nho.
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
int n, k;
vector<ll> a;

ll go(int l, int r, int j) {
    if (j == 0) return 0;
    if (r - l + 1 < 2 * j) return LLONG_MIN / 4;
    ll b = max(go(l + 1, r, j), go(l, r - 1, j));

    b = max(b, go(l + 2, r, j - 1) + llabs(a[l] - a[l + 1]));
    b = max(b, go(l, r - 2, j - 1) + llabs(a[r] - a[r - 1]));
    b = max(b, go(l + 1, r - 1, j - 1) + llabs(a[l] - a[r]));

    return b;
}

int main() {
    cin >> n >> k;
    a.resize(n);
    for (auto &x : a) cin >> x;
    cout << go(0, n - 1, k) << '\n';
}
