#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int T = rnd(1, 5);
    printf("%d\n", T);
    vector<int> base = {1, 2, 3, 4, 5, 6, 8, 9, 10, 12, 15, 18, 20, 24, 30, 36, 45, 60, 72, 90};

    while (T--) {
        int n = rnd(1, 5);
        printf("%d\n", n);
        for (int i = 0; i < n; i++) printf("%d ", base[rnd(0, base.size() - 1)]);
        printf("\n%d\n", rng() % 3 ? base[rnd(0, base.size() - 1)] : rnd(1, 400));
    }
}
