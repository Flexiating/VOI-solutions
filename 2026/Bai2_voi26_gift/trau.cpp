// Trau: voi moi T, quy hoach dong chon c_i in [0, min(S_i, T)], tong = T*K, chi phi nho nhat.
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
int n, q;
ll W[20], S[20];

ll best(ll T, ll K) {
    ll need = T * K;
    if (need > 200) return LLONG_MAX;
    vector<ll> dp(need + 1, LLONG_MAX);

    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        vector<ll> nd(need + 1, LLONG_MAX);
        for (ll s = 0; s <= need; s++)
            if (dp[s] != LLONG_MAX)
                for (ll c = 0; c <= min(S[i], T) && s + c <= need; c++)
                    nd[s + c] = min(nd[s + c], dp[s] + c * W[i]);

        dp = nd;
    }

    return dp[need];
}

int main() {
    cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> W[i];
    for (int i = 1; i <= n; i++) cin >> S[i];

    while (q--) {
        ll t, M, K, T;
        cin >> t >> M >> K;

        if (t == 1) {
            cin >> T;
            cout << (best(T, K) <= M) << '\n';
        } else {
            ll r = 0;
            for (ll x = 1; x * K <= 200; x++)
                if (best(x, K) <= M) r = x;

            cout << r << '\n';
        }
    }
}
