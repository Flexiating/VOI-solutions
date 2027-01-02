#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(2, 12), a = rnd(1, n - 1), b = rnd(1, n - a);
    set<int> used;
    printf("%d %d %d\n", n, a, b);

    while ((int)used.size() < n) {
        int d = rnd(1, 60);
        if (used.insert(d).second) printf("%d %d\n", d, rnd(1, 2));
    }
}
