#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int m = rng() % 3 + 2, n = rng() % 3 + 2;
    printf("%d %d\n", m, n);
    int vals[] = {2, 3, 4, 5, 6, 9, 10, 15, 7};

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) printf("%d ", vals[rng() % 9]);
        puts("");
    }
}
