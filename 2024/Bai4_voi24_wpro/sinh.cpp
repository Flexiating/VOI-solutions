#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    while (true) {
        int n = rnd(1, 4), L1 = rnd(1, 5), L2 = rnd(1, 5), C = rnd(1, 10), D = rnd(1, 10);
        vector<int> a(n);
        int S = 0;

        for (auto &x : a) {
            x = rnd(1, 4);
            S += x;
        }

        // kiem tra co cach chia S thanh L1, L2
        bool ok = false;

        for (int i = 0; i * L1 <= S; i++)
            if ((S - i * L1) % L2 == 0) ok = true;

        if (!ok || S > 10) continue;
        printf("%d %d %d %d %d\n", n, L1, L2, C, D);
        for (int x : a) printf("%d ", x);
        puts("");
        break;
    }
}
