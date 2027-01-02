#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(3, 11), k = rnd(2, min(4, n - 1)), a = rnd(2, n - 1), b = rnd(a, n - 1);
    printf("%d %d %d %d\n", n, k, a, b);
    vector<int> lab(n);

    iota(lab.begin(), lab.end(), 1);
    shuffle(lab.begin(), lab.end(), rng);
    for (int i = 1; i < n; i++) printf("%d %d\n", lab[rnd(0, i - 1)], lab[i]);
}
