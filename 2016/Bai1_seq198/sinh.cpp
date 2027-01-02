#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int m = rnd(1, 18), V = rnd(5, 60), base = rng() % 2 ? 0 : rnd(0, 1000000000 - 100);
    printf("%d\n", m);
    for (int i = 0; i < m; i++) printf("%d ", base + rnd(0, V));
    puts("");
}
