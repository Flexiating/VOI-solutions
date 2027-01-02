#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int D = rnd(1, 6), L = rnd(1, 60), K = rnd(1, 40), Q = rnd(1, 3000);
    printf("%d %d %d %d\n", L, Q, K, D);
}
