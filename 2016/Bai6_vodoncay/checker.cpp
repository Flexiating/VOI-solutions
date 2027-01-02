// ./checker input out_sol out_trau: k bang trau; mo phong theo thu tu: cay duoc cua phai con dung;
// cuoi cung do het.
#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    ifstream in(argv[1]), o1(argv[2]), o2(argv[3]);
    int n;
    in >> n;
    vector<long long> h(n + 1);

    for (int i = 1; i <= n; i++) in >> h[i];
    int k, k2;
    if (!(o1 >> k) || !(o2 >> k2)) return 1;

    if (k != k2) {
        puts("k sai");
        return 1;
    }

    vector<bool> down(n + 1, false);
    for (int t = 0; t < k; t++) {
        long long c;
        if (!(o1 >> c)) {
            puts("thieu");
            return 1;
        }

        int i = llabs(c), dir = c > 0 ? 1 : -1;
        if (i < 1 || i > n || down[i]) {
            puts("cay da do/khong ton tai");
            return 1;
        }

        down[i] = true;
        vector<int> q = {i};

        for (size_t a = 0; a < q.size(); a++) {
            int x = q[a];
            long long lo = dir < 0 ? max(1LL, x - h[x] + 1) : x + 1,
                      hi = dir < 0 ? x - 1 : min((long long)n, x + h[x] - 1);

            for (long long j = lo; j <= hi; j++)
                if (!down[j]) {
                    down[j] = true;
                    q.push_back(j);
                }
        }
    }

    for (int i = 1; i <= n; i++)
        if (!down[i]) {
            puts("con cay dung");
            return 1;
        }

    return 0;
}
