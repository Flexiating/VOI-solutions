// Trau: moi cach chia (bitmask diem cat), dem truc tiep cac hoan vi co <= w vi tri giam (k nho).
#include <bits/stdc++.h>

using namespace std;

long long cntPerm(int k, int w) {
    vector<int> p(k);
    iota(p.begin(), p.end(), 0);
    long long c = 0;

    do {
        int d = 0;
        for (int i = 0; i + 1 < k; i++) d += p[i] > p[i + 1];
        c += d <= w;
    } while (next_permutation(p.begin(), p.end()));

    return c;
}

int main() {
    int T;
    cin >> T;

    while (T--) {
        int n, s, w;
        long long m, lo, hi;
        cin >> n >> s >> w >> m >> lo >> hi;
        vector<long long> h(n);

        for (auto &x : h) cin >> x;
        long long best = -1;

        for (int mask = 0; mask < (1 << (n - 1)); mask++) {
            if (__builtin_popcount(mask) != s - 1) continue;
            long long tot = 0, sum = 0;
            int len = 0;
            bool ok = true;

            for (int i = 0; i < n; i++) {
                sum += h[i] * m;
                len++;

                if (i == n - 1 || (mask >> i & 1)) {
                    if (sum < lo || sum > hi) {
                        ok = false;
                        break;
                    }

                    tot += cntPerm(len, w);
                    sum = 0;
                    len = 0;
                }
            }

            if (ok) best = max(best, tot);
        }

        cout << (best < 0 ? 0 : best) << '\n';
    }
}
