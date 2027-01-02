// Trau: thu moi tap hinh vuong roi nhau (chi chay duoc voi bang rat nho).
#include <bits/stdc++.h>

using namespace std;
int n, k, d;
long long a[10][10], best = -1;
bool used[10][10];
vector<pair<int, int>> cur, res;

void go(int p, long long sum) {
    int m = n - d + 1;
    if (sum > best) best = sum, res = cur;
    if ((int)cur.size() == k) return;

    for (; p < m * m; p++) {
        int x = p / m, y = p % m;
        bool ok = true;
        long long v = 0;

        for (int i = x; i < x + d; i++)
            for (int j = y; j < y + d; j++) ok &= !used[i][j], v += a[i][j];

        if (!ok) continue;

        for (int t = 0; t < 2; t++) {
            for (int i = x; i < x + d; i++)
                for (int j = y; j < y + d; j++) used[i][j] = !t;

            if (t == 0) {
                cur.push_back({x, y});
                go(p + 1, sum + v);
                cur.pop_back();
            }
        }
    }
}

int main() {
    cin >> n >> k >> d;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) cin >> a[i][j];

    go(0, 0);
    printf("%d\n", (int)res.size());
    for (auto [x, y] : res) printf("%d %d\n", x + 1, y + 1);
}
