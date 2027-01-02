// Hinh vuong long nhau quanh goc toa do (dinh nguoc chieu kim dong ho), xao tron thu tu.
#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int m = rnd(1, 8), k = rnd(1, m);
    vector<int> s;
    set<int> used;

    while ((int)s.size() < m) {
        int v = rnd(1, 30);
        if (used.insert(v).second) s.push_back(v);
    }

    printf("%d %d\n", m, k);
    for (int v : s) {
        int c = rnd(1, min(m, 3));
        if (rng() % 2)
            printf("4 %d %d %d %d %d %d %d %d %d\n", c, -v, -v, v, -v, v, v, -v, v);
        else
            printf("3 %d %d %d %d %d %d %d\n", c, -v, -v, 2 * v, -v, -v, 2 * v + 1);
    }
}
