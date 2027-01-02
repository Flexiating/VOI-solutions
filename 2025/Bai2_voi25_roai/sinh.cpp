#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(1, 30);
    vector<int> pts;

    for (int i = 0; i <= n; i++)
        if (rnd(0, 2) == 0) pts.push_back(i);

    if (pts.size() % 2) pts.pop_back();

    if (pts.empty()) {
        pts = {0, n};
        if (n == 0) n = 1, pts = {0, 1};
    }

    printf("%d %d\n", n, (int)pts.size() / 2);
    for (int i = 0; i < (int)pts.size(); i += 2) printf("%d %d\n", pts[i], pts[i + 1]);
}
