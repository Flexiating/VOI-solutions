#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int k = rng() % 3 + 1;
    printf("%d\n", k);

    while (k--) {
        int n = rng() % 6 + 1;
        printf("%d\n", n);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) printf("%d ", (int)(rng() % 4) + 1);
            puts("");
        }
    }
}
