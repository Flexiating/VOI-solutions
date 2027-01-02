#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 4 + 1;
    bool neg = rng() % 4 == 0;

    printf("%d\n", n);
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < 4; i++)
            printf("%d ", neg ? -(int)(rng() % 9) - 1 : (int)(rng() % 21) - 10);

        puts("");
    }
}
