// Sinh n, k, Omega roi chon t hop le bang cach dem truoc (dem bang liet ke, n nho).
#include <bits/stdc++.h>

using namespace std;

bool lv0(const string &s) {
    map<char, int> c;
    for (char ch : s) c[ch]++;
    int odd = 0;

    for (auto &[x, y] : c) odd += y & 1;
    return odd <= 1;
}

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    while (true) {
        int n = rnd(2, 8), k = rnd(0, n - 2), A = rnd(1, 3);
        string pool = "abcdenvz";
        shuffle(pool.begin(), pool.end(), rng);
        string om = pool.substr(0, A);
        string so = om;

        sort(so.begin(), so.end());
        long long tot = 1, cnt = 0;
        for (int i = 0; i < n; i++) tot *= A;

        for (long long x = 0; x < tot; x++) {
            string s(n, ' ');
            long long y = x;

            for (int i = n - 1; i >= 0; i--) {
                s[i] = so[y % A];
                y /= A;
            }

            if (!lv0(s)) continue;
            int c = 0;
            for (int i = 2; i <= n - 1; i++) c += lv0(s.substr(0, i));
            if (c >= k) cnt++;
        }

        if (!cnt) continue;
        printf("%d %d\n%s\n%lld\n", n, k, om.c_str(), (long long)rnd(1, cnt));
        break;
    }
}
