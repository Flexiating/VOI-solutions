#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    while (true) {
        int n = rnd(2, 7), m = rnd(1, 2);
        vector<int> S;
        set<int> used;
        int sum = 0;

        for (int j = 0; j < m; j++) {
            int s;
            do s = rnd(2, 4);
            while (used.count(s));
            used.insert(s);
            S.push_back(s);
            sum += s;
        }

        if (sum > n) continue;
        printf("%d %d %d %d\n", n, m, rnd(1, 30), rnd(1, 5));
        int mv = rnd(1, 12);

        for (int i = 0; i < n; i++) printf("%d ", rnd(1, mv));
        puts("");
        for (int s : S) printf("%d ", s);
        puts("");
        break;
    }
}
