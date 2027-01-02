// Trau: tung doan, thu moi so chuyen n tu 1 den X / K + 1.
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
ll L, Q, K, D;

ll g(ll X, ll d) {
    if (X < d || K < d) return -1;
    ll best = -1;

    for (ll n = 1; n <= X / K + 1; n++) {
        ll carry = min(
            X, n * K);  // n chuyen: n - 1 chuyen di-ve can K > 2d moi co ich, chuyen cuoi can >= d

        if (n > 1 && K <= 2 * d) break;
        ll lastLoad = carry - (n - 1) * K;
        if (lastLoad < d) continue;
        best = max(best, carry - (2 * n - 1) * d);
    }

    return best;
}

int main() {
    cin >> L >> Q >> K >> D;
    ll X = Q;
    for (ll i = 0; i < L / D && X >= 0; i++) X = g(X, D);
    if (X >= 0 && L % D) X = g(X, L % D);
    cout << X << '\n';
}
