#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int k = rnd(1, 5);
    printf("%d\n", k);

    while (k--) {
        int u = rnd(1, 300), v = u + rnd(1, rng() % 3 ? 60 : 600);
        printf("%d %d\n", u, v);
    }
}
