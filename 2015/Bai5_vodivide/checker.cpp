// ./checker input out_sol out_trau: tong dung bang trau va cac cap thuc su cho tong do.
#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    ifstream in(argv[1]), o1(argv[2]), o2(argv[3]);
    int n;
    in >> n;
    vector<long long> a(n + 1), b(n + 1);

    for (int i = 1; i <= n; i++) in >> a[i];
    for (int i = 1; i <= n; i++) in >> b[i];
    long long s1, s2;

    if (!(o1 >> s1) || !(o2 >> s2) || s1 != s2) {
        puts("tong sai");
        return 1;
    }

    vector<bool> used(n + 1, false);
    long long got = 0;

    for (int t = 0; t < n / 2; t++) {
        int x, y;
        if (!(o1 >> x >> y) || x < 1 || y < 1 || x > n || y > n || x == y || used[x] || used[y]) {
            puts("cap sai");
            return 1;
        }

        used[x] = used[y] = true;
        got += a[x] < a[y] ? b[x] : a[x] > a[y] ? b[y] : max(b[x], b[y]);
    }

    if (got != s1) {
        puts("cap khong cho dung tong");
        return 1;
    }

    return 0;
}
