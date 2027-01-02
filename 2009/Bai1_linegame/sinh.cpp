#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 14 + 1;
    printf("%d\n", n);
    for (int i = 0; i < n; i++) printf("%d ", (int)(rng() % 20) + 1);
    puts("");
}
