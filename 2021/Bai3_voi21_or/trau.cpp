// Trau: DP dem so bo k phan tu theo gia tri OR hien tai (gia tri nho).
#include <bits/stdc++.h>

using namespace std;

const long long MOD = 1e9 + 7;

int main() {
    int n, k, L, R;
    cin >> n >> k >> L >> R;
    vector<int> a(n);

    for (auto &x : a) cin >> x;
    int S = 1;
    while (S <= *max_element(a.begin(), a.end())) S <<= 1;
    vector<vector<long long>> dp(k + 1, vector<long long>(S, 0));

    dp[0][0] = 1;
    for (int x : a)
        for (int j = k - 1; j >= 0; j--)
            for (int v = 0; v < S; v++)
                if (dp[j][v]) dp[j + 1][v | x] = (dp[j + 1][v | x] + dp[j][v]) % MOD;

    long long res = 0;
    for (int v = 0; v < S; v++)
        if (v >= L && v <= R && v % 3 == 0) res = (res + dp[k][v]) % MOD;

    cout << res << '\n';
}
