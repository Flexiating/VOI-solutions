#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(2, 7);
    set<pair<int, int>> E;
    int want = rnd(1, n * (n - 1));

    for (int t = 0; t < 100 && (int)E.size() < want; t++) {
        int a = rnd(1, n), b = rnd(1, n);
        if (a != b) E.insert({a, b});
    }

    vector<pair<int, int>> v(E.begin(), E.end());
    shuffle(v.begin(), v.end(), rng);
    printf("%d %d %d %d %d\n", n, (int)v.size(), rnd(1, n), rnd(1, n), rng() % 2 ? 0 : rnd(1, 5));
    for (auto [a, b] : v) printf("%d %d %d\n", a, b, rnd(1, 20));
}
