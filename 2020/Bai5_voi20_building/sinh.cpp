// Sinh hinh chu nhat khong giao nhau tren luoi nho bang cach dat tham lam.
#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int G = rnd(3, 9), want = rnd(1, 9);
    vector<array<int, 4>> R;

    for (int t = 0; t < 400 && (int)R.size() < want; t++) {
        int a = rnd(0, G - 1), b = rnd(0, G - 1), c = rnd(a + 1, min(G, a + 3)),
            d = rnd(b + 1, min(G, b + 3));

        bool ok = true;
        for (auto &r : R)
            if (max(a, r[0]) < min(c, r[2]) && max(b, r[1]) < min(d, r[3])) ok = false;

        if (ok) R.push_back({a, b, c, d});
    }

    printf("%d\n", (int)R.size());
    for (auto &r : R) printf("%d %d %d %d\n", r[0], r[3], r[2], r[1]);  // trai tren, phai duoi
}
