// Trau: chay dung he thong, moi buoc tim lai hop khong rong dau tien.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    string h(n, ' ');

    for (int i = 0; i < n; i++) cin >> a[i] >> h[i];

    while (q--) {
        int i;
        cin >> i;
        i--;
        h[i] = h[i] == 'L' ? 'R' : 'L';
        auto b = a;
        auto d = h;
        long long step = 0;

        while (true) {
            int p = 0;
            while (p < n && !b[p]) p++;
            if (p == n) break;
            int z = d[p] == 'L' ? p - 1 : p + 1;

            b[p]--;
            d[p] = d[p] == 'L' ? 'R' : 'L';
            step++;
            if (0 <= z && z < n) b[z]++;
        }

        cout << step % 1000000007 << '\n';
    }
}
