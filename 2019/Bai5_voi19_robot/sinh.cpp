#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 7);
    bool one = rng() % 6 == 0;
    string ch = rng() % 3 ? "ST..*#" : "ST....*##";

    printf("%d\n", n);
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < n; c++) putchar(one && r > 0 ? '#' : ch[rnd(0, ch.size() - 1)]);
        puts("");
    }
}
