#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = 2 * rnd(1, 7), V = rng() % 2 ? 4 : 400000;
    bool same = rng() % 4 == 0;
    vector<int> a(n);

    printf("%d\n", n);
    for (auto &x : a) {
        x = rnd(1, V);
        printf("%d ", x);
    }

    puts("");
    for (int i = 0; i < n; i++) printf("%d ", same ? a[i] : rnd(1, V));
    puts("");
}
