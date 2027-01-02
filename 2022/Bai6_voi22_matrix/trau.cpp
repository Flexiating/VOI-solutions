// Trau: to tham lam tung o theo dung dinh nghia (o nao cung chon so nho nhat khong xung dot).
#include <bits/stdc++.h>

using namespace std;

int main() {
    long long m, n;
    cin >> m >> n;
    vector<vector<int>> A(m + 1, vector<int>(n + 1));
    long long S = 0;

    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) {
            vector<bool> ban(m + n + 5, false);
            for (int jj = 1; jj < j; jj++)
                if (__gcd(jj, j) == 1) ban[A[i][jj]] = true;

            for (int ii = 1; ii < i; ii++)
                if (__gcd(ii, i) == 1) ban[A[ii][j]] = true;

            int v = 1;
            while (ban[v]) v++;
            A[i][j] = v;
            S += v;
        }

    cout << S % 1000000007 << '\n';
}
