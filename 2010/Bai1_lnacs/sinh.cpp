#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int m = rng() % 11 + 2, n = rng() % 11 + 2, V = rng() % 4 + 1;
    printf("%d %d\n", m, n);
    for (int i = 0; i < m; i++) printf("%d\n", (int)(rng() % V));
    for (int i = 0; i < n; i++) printf("%d\n", (int)(rng() % V));
}
