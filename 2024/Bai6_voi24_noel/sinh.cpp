#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](long long l, long long r) {
        return (long long)(rng() % (r - l + 1)) + l;
    };

    int m = rnd(1, 14), q = rnd(1, 10), k = rnd(2, m + 1);
    printf("%d %d\n", m, q);
    vector<int> c(m + 1);

    for (int i = 1; i <= m; i++) {
        do c[i] = rnd(1, min(k, m));
        while (i > 1 && c[i] == c[i - 1] && min(k, m) > 1);
        if (i > 1 && c[i] == c[i - 1]) c[i] = c[i - 1] % m + 1;
        printf("%d ", c[i]);
    }

    puts("");
    while (q--) {
        int L = rnd(1, m), R = rnd(L, m);
        // dem so cach chia
        vector<long long> f(R + 2, 0);

        f[R + 1] = 1;
        for (int i = R; i >= L; i--) {
            set<int> s;
            for (int j = i; j <= R && !s.count(c[j]); j++) {
                s.insert(c[j]);
                f[i] += f[j + 1];
            }
        }

        printf("%d %d %lld %lld\n", L, R, rnd(1, f[L]), rnd(1, f[L]));
    }
}
