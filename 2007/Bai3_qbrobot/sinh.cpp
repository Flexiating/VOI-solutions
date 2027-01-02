#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 7 + 2;
    set<pair<int, int>> E;

    for (int i = 2; i <= n; i++) E.insert({(int)(rng() % (i - 1)) + 1, i});
    int extra = rng() % 8;

    while (extra--) {
        int a = rng() % n + 1, b = rng() % n + 1;
        if (a != b) E.insert({min(a, b), max(a, b)});
    }

    printf("%d\n", n);
    for (int i = 0; i < n; i++) printf("%d ", (int)(rng() % 2));
    printf("\n%d\n", (int)E.size());
    for (auto [a, b] : E) printf("%d %d %d %d\n", a, b, (int)(rng() % 3) + 1, (int)(rng() % 9) + 1);
}
