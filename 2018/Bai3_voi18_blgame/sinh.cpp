#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int m = rnd(1, 9), n = rnd(1, 9), a = rnd(1, 3), b = rnd(1, 3), c = rnd(1, 3);
    if (rng() % 5 == 0) a = b = c = 1;
    set<pair<int, int>> R;
    int k = rnd(0, m * n / 4);

    while ((int)R.size() < k) {
        int x = rnd(1, m), y = rnd(1, n);
        if (x <= a && y <= b) {
            k--;
            continue;
        }

        R.insert({x, y});
    }

    printf("%d %d %d %d %d %d\n", a, b, c, m, n, (int)R.size());
    for (auto [x, y] : R) printf("%d %d\n", x, y);
}
