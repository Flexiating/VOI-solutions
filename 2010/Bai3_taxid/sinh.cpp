// Sinh bo du lieu co dap an (thu lai den khi nhom cua p du q phan tu).
#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](long long l, long long r) {
        return (long long)(rng() % (r - l + 1)) + l;
    };

    while (true) {
        long long n = rnd(36, rng() % 2 ? 2000 : 60000);
        int m = rnd(3, 9), k = (m - 1) / 2;
        set<int> cs;

        while ((int)cs.size() < k) cs.insert(rnd(2, 35));
        vector<int> c(cs.begin(), cs.end());
        c.push_back(36);
        int p = rnd(1, m), g = (p + 1) / 2;

        if (g > (int)c.size()) g = c.size();
        long long cnt = 0;

        for (long long y = 1; y <= n; y++) {
            int mx = 0;
            long long t = y;

            while (t) {
                mx = max(mx, (int)(t % 36));
                t /= 36;
            }

            int grp = 0;
            while (mx >= c[grp]) grp++;
            if (grp == g - 1) cnt++;
        }

        if (cnt == 0) continue;
        long long q = rnd(1, cnt);
        printf("%lld %d %d %lld\n", n, m, p, q);
        for (int i = 0; i < k; i++) printf("%d ", c[i]);
        puts("");

        return 0;
    }
}
