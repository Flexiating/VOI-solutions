#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(2, 9), q = rnd(1, 6), w = rnd(1, n);
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0);
    shuffle(p.begin() + 1, p.end(), rng);
    printf("%d %d\n", n, q);
    for (int i = 2; i <= n; i++) printf("%d %d\n", p[i], p[rnd(max(1, i - w), i - 1)]);

    while (q--) {
        int s = rnd(1, n);
        printf("%d %d\n", s, rnd(1, 2 * n - 2));
    }
}
