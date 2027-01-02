#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 14);
    printf("%d\n", n);
    vector<int> lab(n);

    iota(lab.begin(), lab.end(), 1);
    shuffle(lab.begin(), lab.end(), rng);
    int mw = rnd(0, 1) ? 3 : 1000000000;

    for (int i = 1; i < n; i++) printf("%d %d %d\n", lab[rnd(0, i - 1)], lab[i], rnd(1, mw));
}
