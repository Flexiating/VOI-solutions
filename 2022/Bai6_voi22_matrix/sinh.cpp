#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int m = rng() % 4 == 0 ? 1 : rng() % 120 + 1, n = rng() % 120 + 1;
    printf("%d %d\n", m, n);
}
