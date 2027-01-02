// ./checker input out_sol out_trau: chi phi bang trau; day B tang chat va dung chi phi da in.
#include <bits/stdc++.h>

int main(int argc, char **argv) {
    std::ifstream in(argv[1]), o1(argv[2]), o2(argv[3]);
    int n;
    in >> n;
    std::vector<long long> a(n);
    for (auto &x : a) in >> x;
    long long c1, c2;

    if (!(o1 >> c1) || !(o2 >> c2)) return 1;

    if (c1 != c2) {
        puts("chi phi sai");
        return 1;
    }

    long long s = 0, prev = LLONG_MIN;
    for (int i = 0; i < n; i++) {
        long long b;
        if (!(o1 >> b)) {
            puts("thieu");
            return 1;
        }

        if (b <= prev) {
            puts("khong tang");
            return 1;
        }

        prev = b;
        s += llabs(a[i] - b);
    }

    if (s != c1) {
        puts("tong khong khop");
        return 1;
    }

    return 0;
}
