// Trau: dong tap S bang cach lap gcd/lcm cho den khi khong them duoc (so nho).
#include <bits/stdc++.h>

using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;
        set<long long> S;

        for (int i = 0; i < n; i++) {
            long long x;
            cin >> x;
            S.insert(x);
        }

        long long k;
        cin >> k;
        bool ch = true;

        while (ch) {
            ch = false;
            vector<long long> v(S.begin(), S.end());

            for (auto x : v)
                for (auto y : v) {
                    long long g = __gcd(x, y), l = x / g * y;
                    if (S.insert(g).second) ch = true;
                    if (S.insert(l).second) ch = true;
                }
        }

        cout << (S.count(k) ? "YES" : "NO") << '\n';
    }
}
