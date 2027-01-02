#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 6), k = rnd(1, 4), q = rnd(0, 8);
    if (n == 1) q = 0;
    printf("%d %d %d\n", n, k, q);
    vector<int> p(n);

    iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    for (int x : p) printf("%d ", x);
    puts("");

    while (q--) {
        int i = rnd(1, n), j = rnd(1, n);
        while (j == i) j = rnd(1, n);
        printf("%d %d\n", i, j);
    }
}
