// Trau: duyet tung X, dem doan xor = 0 bang O(len^2).
#include <bits/stdc++.h>

using namespace std;

int main() {
    long long k, t;
    cin >> k >> t;

    while (t--) {
        long long L, H;
        cin >> L >> H;
        long long res = 0;

        for (long long x = L; x <= H; x++) {
            string s = to_string(x);
            long long w = 0;
            bool bad = false;

            for (size_t i = 0; i + 1 < s.size(); i++)
                if (((s[i] - '0') + (s[i + 1] - '0')) % 5 == 0) bad = true;

            if (!bad)
                for (size_t i = 0; i < s.size(); i++) {
                    int x2 = 0;
                    for (size_t j = i; j < s.size(); j++) {
                        x2 ^= s[j] - '0';
                        if (!x2) w++;
                    }
                }

            res += k == 1 ? w : w * w;
        }

        cout << res % 1000000007 << '\n';
    }
}
