// Kiem tra output: dung dang cay, diem trong hinh tron, in do dai B va diem 13 - 12^(B/A).
// ./checker input output
#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    ifstream in(argv[1]), out(argv[2]);
    int K;
    in >> K;
    vector<double> x(K + 30), y(K + 30);
    const double PI = 3.14159265359;

    for (int i = 1; i <= K; i++) {
        int a;
        in >> a;
        x[i] = 100 * cos(a * PI / 180);
        y[i] = 100 * sin(a * PI / 180);
    }

    double A;
    in >> A;
    int M;

    out >> M;
    if (M < 0 || M > 25) {
        puts("M sai");
        return 1;
    }

    for (int i = K + 1; i <= K + M; i++) {
        out >> x[i] >> y[i];
        if (hypot(x[i], y[i]) > 100 + 1e-6) {
            puts("ngoai hinh tron");
            return 1;
        }
    }

    vector<int> p(K + M + 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> F = [&](int u) {
        return p[u] == u ? u : p[u] = F(p[u]);
    };

    double B = 0;
    for (int i = 0; i < K + M - 1; i++) {
        int u, v;
        if (!(out >> u >> v)) {
            puts("thieu canh");
            return 1;
        }

        if (F(u) == F(v)) {
            puts("co chu trinh");
            return 1;
        }

        p[F(u)] = F(v);
        B += hypot(x[u] - x[v], y[u] - y[v]);
    }

    double s = B <= A ? 1 : (B > 1.03 * A ? 0 : 13 - pow(12, B / A));
    printf("B = %.4f  A = %.4f  diem = %.4f\n", B, A, s);
    return s > 0.999 ? 0 : 1;
}
