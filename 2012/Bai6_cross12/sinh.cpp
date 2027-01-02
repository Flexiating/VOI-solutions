#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 6), m = rnd(1, 20);
    vector<int> r(n);
    for (auto &x : r) x = rnd(1, 5);
    int mx = *max_element(r.begin(), r.end());
    string s(m, '0');

    for (auto &c : s)
        if (rng() % 3 == 0) c = '1';

    // bao dam nguoi nhanh nhat qua duoc: khong co mx doan hong lien tiep
    int run = 0;

    for (auto &c : s) {
        if (c == '1') {
            if (++run >= mx) {
                c = '0';
                run = 0;
            }
        } else
            run = 0;
    }

    // moi nguoi deu phai qua duoc: dat r toi thieu bang do dai doan hong dai nhat + 1
    int longest = 0;
    run = 0;

    for (char c : s) {
        run = c == '1' ? run + 1 : 0;
        longest = max(longest, run);
    }

    for (auto &x : r) x = max(x, longest + 1);
    printf("%d %d\n", n, m);
    for (int x : r) printf("%d ", x);
    printf("\n%s\n", s.c_str());
}
