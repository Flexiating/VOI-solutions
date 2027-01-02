#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 8);
    printf("%d\n", n);
    string ops = "+-*";

    for (int i = 0; i < n; i++) {
        int k = rnd(2, 4);
        string s;

        for (int j = 0; j < k; j++) {
            if (j) s += ops[rnd(0, 2)];
            s += to_string(rnd(0, 4));
        }

        puts(s.c_str());
    }
}
