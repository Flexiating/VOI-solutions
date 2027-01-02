#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 10 + 1, V = rng() % 2 ? 10 : 1000000000;
    printf("%d\n", n);

    for (int t = 0; t < 2; t++) {
        for (int i = 0; i < n; i++) printf("%lld ", (long long)(rng() % (2LL * V + 1)) - V);
        puts("");
    }
}
