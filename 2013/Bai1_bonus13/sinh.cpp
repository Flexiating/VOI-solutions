#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int K = rnd(1, 4);
    set<pair<int, int>> s;
    while ((int)s.size() < K) s.insert({rnd(1, 8), rnd(1, 8)});
    printf("%d\n", K);
    for (auto [u, v] : s) printf("%d %d %d\n", u, v, rnd(1, 100));
}
