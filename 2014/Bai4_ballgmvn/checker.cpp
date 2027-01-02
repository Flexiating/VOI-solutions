// ./checker input out_sol out_trau: -1 khop; hoac 3 chi so khac nhau, thang hang, khong cung mau.
#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    ifstream in(argv[1]), o1(argv[2]), o2(argv[3]);
    int n;
    in >> n;
    int N = 2 * n;
    vector<long long> x(N + 1), y(N + 1);

    for (int i = 1; i <= N; i++) in >> x[i] >> y[i];
    long long t;
    o2 >> t;
    long long a;

    if (!(o1 >> a)) return 1;
    if (t == -1 || a == -1) return (t == -1 && a == -1) ? 0 : 1;
    long long b, c;

    if (!(o1 >> b >> c)) return 1;

    for (long long v : {a, b, c})
        if (v < 1 || v > N) return 1;

    if (a == b || b == c || a == c) return 1;
    int r = (a > n) + (b > n) + (c > n);

    if (r == 0 || r == 3) {
        puts("cung mau");
        return 1;
    }

    if ((x[b] - x[a]) * (y[c] - y[a]) != (y[b] - y[a]) * (x[c] - x[a])) {
        puts("khong thang hang");
        return 1;
    }

    return 0;
}
