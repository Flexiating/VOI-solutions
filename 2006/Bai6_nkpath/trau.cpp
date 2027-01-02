// Trau: DFS liet ke moi duong.
#include <bits/stdc++.h>

using namespace std;
int m, n;
vector<vector<int>> a;
long long cnt = 0;

void go(int i, int j) {
    if (j == n) {
        cnt++;
        return;
    }

    for (int p = i; p <= m; p++)
        for (int q = j; q <= n; q++) {
            if (p + q <= i + j) continue;
            if (__gcd(a[i][j], a[p][q]) > 1) go(p, q);
        }
}

int main() {
    cin >> m >> n;
    a.assign(m + 1, vector<int>(n + 1));

    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) cin >> a[i][j];

    for (int i = 1; i <= m; i++) go(i, 1);
    cout << cnt % 1000000000 << '\n';
}
