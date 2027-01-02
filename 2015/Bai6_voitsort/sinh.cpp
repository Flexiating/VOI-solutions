#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 8);
    int k = rng() % 2 ? rnd(1, 2000) : rnd(1, 50000);
    vector<int> q(n);

    iota(q.begin(), q.end(), 1);
    shuffle(q.begin(), q.end(), rng);
    printf("%d %d\n", n, k);
    for (int x : q) printf("%d ", x);
    puts("");
}
