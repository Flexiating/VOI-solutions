#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    while (true) {
        int n = rnd(1, 6), x = rnd(-3, n + 4), y = rnd(-3, n + 4), S = rnd(1, 300);
        int p = rnd(10, 60);
        vector<string> g(n, string(n, '.'));

        for (auto &r : g)
            for (auto &c : r)
                if (rnd(1, 100) <= p) c = '#';

        auto bl = [&](int a, int b) {
            return a >= 1 && a <= n && b >= 1 && b <= n && g[b - 1][a - 1] == '#';
        };

        if (bl(x, y)) continue;
        if (bl(x + 1, y) && bl(x - 1, y) && bl(x, y + 1) && bl(x, y - 1)) continue;
        printf("%d %d %d %d\n", n, x, y, S);
        for (auto &r : g) puts(r.c_str());
        break;
    }
}
