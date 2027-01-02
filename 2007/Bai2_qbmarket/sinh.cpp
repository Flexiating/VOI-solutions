#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 6 + 1, S = rng() % 40 + 1;
    printf("%d %d\n", S, n);
    for (int i = 0; i < n; i++) printf("%d %d\n", (int)(rng() % 8) + 1, (int)(rng() % 5) + 1);
}
