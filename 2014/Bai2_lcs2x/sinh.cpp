#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int T = rnd(1, 3);
    printf("%d\n", T);
    vector<int> vals = {0, 0, 1, 2, 3, 4, 5, 6, 8, 10, 12, 16, 20, 25, 33};

    while (T--) {
        int m = rnd(1, 10), n = rnd(1, 10);
        printf("%d %d\n", m, n);
        for (int i = 0; i < m; i++) printf("%d ", vals[rnd(0, vals.size() - 1)]);
        puts("");
        for (int i = 0; i < n; i++) printf("%d ", vals[rnd(0, vals.size() - 1)]);
        puts("");
    }
}
