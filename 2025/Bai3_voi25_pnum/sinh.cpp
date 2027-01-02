#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937_64 rng(atoi(argv[1]));
    auto rnd = [&](long long l, long long r) {
        return (long long)(rng() % (r - l + 1)) + l;
    };

    int k = rnd(1, 2), t = rnd(1, 5);
    printf("%d\n%d\n", k, t);

    while (t--) {
        long long mx = rnd(0, 1) ? 2000000 : rnd(1, 300);
        long long l = rnd(1, mx), h = rnd(l, min(mx, l + 60000));
        printf("%lld %lld\n", l, h);
    }
}
