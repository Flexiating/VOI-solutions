#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(2, 10), q = rnd(1, n - 1), k = rnd(1, 4);
    printf("%d %d\n", n, q);
    for (int i = 1; i <= n; i++) printf("%d ", rnd(1, k));
    puts("");
    vector<int> p(n);

    iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    for (int i = 0; i < q; i++) printf("%d\n", p[i]);
}
