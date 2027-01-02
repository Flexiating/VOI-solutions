// Trau: tim kiem moi day thao tac tren chinh ma tran (khong dung nhan xet doc lap).
#include <bits/stdc++.h>

using namespace std;
typedef vector<vector<long long>> Mat;
set<Mat> seen;
size_t best = SIZE_MAX;

void go(const Mat &a) {
    if (seen.count(a)) return;
    seen.insert(a);
    int m = a.size(), n = a[0].size();

    best = min(best, (size_t)m * n);
    for (int i = 0; i + 1 < m; i++) {
        long long s1 = 0, s2 = 0;
        for (int j = 0; j < n; j++) {
            s1 += a[i][j];
            s2 += a[i + 1][j];
        }

        if (s1 == s2) {
            Mat b = a;
            for (int j = 0; j < n; j++) b[i][j] += b[i + 1][j];
            b.erase(b.begin() + i + 1);
            go(b);
        }
    }

    for (int j = 0; j + 1 < n; j++) {
        long long s1 = 0, s2 = 0;
        for (int i = 0; i < m; i++) {
            s1 += a[i][j];
            s2 += a[i][j + 1];
        }

        if (s1 == s2) {
            Mat b = a;
            for (int i = 0; i < m; i++) {
                b[i][j] += b[i][j + 1];
                b[i].erase(b[i].begin() + j + 1);
            }

            go(b);
        }
    }
}

int main() {
    int m, n;
    cin >> m >> n;
    Mat a(m, vector<long long>(n));

    for (auto &r : a)
        for (auto &x : r) cin >> x;

    go(a);
    cout << best << '\n';
}
