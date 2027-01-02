// Trau: BFS tren toan bo trang thai 3^len, chon dung X den +1 va Y den -1 khac nhau.
#include <bits/stdc++.h>

using namespace std;
int n, q, X, Y, a[20];

int main() {
    cin >> n >> q >> X >> Y;
    for (int i = 1; i <= n; i++) cin >> a[i];

    while (q--) {
        int l, r;
        cin >> l >> r;
        int len = r - l + 1;
        vector<int> pw(len + 1, 1);

        for (int i = 1; i <= len; i++) pw[i] = pw[i - 1] * 3;
        int s = 0;
        for (int i = 0; i < len; i++) s += a[l + i] * pw[i];
        vector<int> d(pw[len], -1);
        queue<int> Q;

        Q.push(s);
        d[s] = 0;
        int ans = -1;

        while (!Q.empty()) {
            int u = Q.front();
            Q.pop();

            if (u == 0) {
                ans = d[u];
                break;
            }

            // gan nhan moi den: 0 = khong chon, 1 = +1, 2 = -1
            vector<int> lab(len, 0);
            function<void(int, int, int)> go = [&](int i, int x, int y) {
                if (i == len) {
                    if (x != X || y != Y) return;
                    int v = 0;

                    for (int j = 0; j < len; j++) {
                        int c = u / pw[j] % 3;
                        c = (c + (lab[j] == 1) + 2 * (lab[j] == 2)) % 3;
                        v += c * pw[j];
                    }

                    if (d[v] == -1) {
                        d[v] = d[u] + 1;
                        Q.push(v);
                    }

                    return;
                }

                lab[i] = 0;
                go(i + 1, x, y);

                if (x < X) {
                    lab[i] = 1;
                    go(i + 1, x + 1, y);
                }

                if (y < Y) {
                    lab[i] = 2;
                    go(i + 1, x, y + 1);
                }

                lab[i] = 0;
            };

            go(0, 0, 0);
        }

        cout << ans << '\n';
    }
}
