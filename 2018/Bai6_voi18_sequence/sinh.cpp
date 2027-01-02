#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 12), V = rnd(0, 20);
    printf("%d\n", n);
    for (int i = 0; i < n; i++) printf("%d ", rnd(0, V));
    puts("");
}
