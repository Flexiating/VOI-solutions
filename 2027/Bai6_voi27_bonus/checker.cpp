// Kiem tra output: hinh vuong nam trong bang, roi nhau, khong qua k. In tong T va diem theo cong
// thuc trong de.
// ./checker input output [output cua giam khao]   (tra 0 neu T >= G)
#include <bits/stdc++.h>

using namespace std;
int n, k, d;
vector<vector<long long>> a;

long long total(const char *file) {  // -1 neu sai
    ifstream f(file);
    int h;
    if (!(f >> h) || h < 0 || h > k) return -1;
    vector<vector<char>> used(n + 1, vector<char>(n + 1));
    long long sum = 0;

    while (h--) {
        int x, y;
        if (!(f >> x >> y) || x < 1 || y < 1 || x + d - 1 > n || y + d - 1 > n) return -1;

        for (int i = x; i < x + d; i++)
            for (int j = y; j < y + d; j++) {
                if (used[i][j]) return -1;
                used[i][j] = 1;
                sum += a[i][j];
            }
    }

    return sum;
}

int main(int argc, char **argv) {
    ifstream in(argv[1]);
    in >> n >> k >> d;
    a.assign(n + 1, vector<long long>(n + 1));

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) in >> a[i][j];

    long long T = total(argv[2]);
    if (T < 0) {
        puts("output sai");
        return 1;
    }

    if (argc < 4) {
        printf("T = %lld\n", T);
        return 0;
    }

    long long G = total(argv[3]);
    double x = G > 0 ? min(1.0, (double)T / G) : 1;
    printf("T = %lld  G = %lld  diem = %.4f\n", T, G, log(1 - 0.9999 * x) / log(0.0001));

    return T >= G ? 0 : 1;
}
