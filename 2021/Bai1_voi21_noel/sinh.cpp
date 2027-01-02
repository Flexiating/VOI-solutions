#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 8 + 1, d = rng() % 5 + 1;
    vector<int> c(2 * n);

    iota(c.begin(), c.end(), 1);
    shuffle(c.begin(), c.end(), rng);
    printf("%d %d\n", n, d);
    for (int x : c) printf("%d ", x);
    puts("");
}
