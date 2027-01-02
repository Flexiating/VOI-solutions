#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int m1 = rnd(1, 4), m2 = rnd(1, 4), m = m1 + m2 + rnd(0, 25), r = rnd(0, m1 + m2),
        A = rnd(2, 3);

    string s;
    for (int i = 0; i < m; i++) s += char('A' + rnd(0, A - 1));
    printf("%d %d %d %d\n%s\n", m, m1, m2, r, s.c_str());
}
