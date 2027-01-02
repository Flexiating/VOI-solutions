// Trau: cap ghep tang dan (Kuhn) theo thu tu xe; dung o xe dau tien khong tim duoc duong tang.
#include <bits/stdc++.h>

using namespace std;
int m, n;
vector<int> a, b, mt;
vector<bool> vis;

bool aug(int i) {
    for (int p = a[i]; p <= b[i]; p++)
        if (!vis[p]) {
            vis[p] = 1;
            if (mt[p] < 0 || aug(mt[p])) {
                mt[p] = i;
                return true;
            }
        }

    return false;
}

int main() {
    int T;
    cin >> T;

    while (T--) {
        cin >> m >> n;
        a.resize(n);
        b.resize(n);
        for (int i = 0; i < n; i++) cin >> a[i] >> b[i];
        mt.assign(m + 1, -1);
        int k = 0;

        for (int i = 0; i < n; i++) {
            vis.assign(m + 1, 0);
            if (!aug(i)) break;
            k++;
        }

        cout << k << '\n';
    }
}
