#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 12 + 1;
    long long p = (long long)(rng() % 41) - 20;

    printf("%d %lld\n", n, p);
    for (int i = 0; i < n; i++) printf("%d\n", (int)(rng() % 21) - 10);
}
