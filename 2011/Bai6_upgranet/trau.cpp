// Trau: thong luong lon nhat moi cap bang Floyd bien the (max-min), cong (best - w) cho moi canh.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<long long>> b(n + 1, vector<long long>(n + 1, 0));
    vector<array<long long, 3>> e(m);

    for (auto &x : e) {
        cin >> x[0] >> x[1] >> x[2];
        b[x[0]][x[1]] = b[x[1]][x[0]] = max(b[x[0]][x[1]], x[2]);
    }

    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++) b[i][j] = max(b[i][j], min(b[i][k], b[k][j]));

    long long s = 0;
    for (auto &x : e) s += b[x[0]][x[1]] - x[2];
    cout << s << '\n';
}
