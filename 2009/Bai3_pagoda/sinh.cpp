// A, B dung chu so 1..6 con C dung 0..9 de nhieu test co dap an.
#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 7 + 2;
    auto num = [&](int lo, int hi) {
        string s;
        for (int i = 0; i < n; i++) s += char('0' + lo + rng() % (hi - lo + 1));
        return s;
    };

    printf("%d\n%s\n%s\n%s\n", n, num(1, 6).c_str(), num(1, 6).c_str(), num(0, 9).c_str());
}
