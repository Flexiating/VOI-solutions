// Trau: mo phong dung dinh nghia cho toi khi hai nam lien tiep bang nhau.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> a(n + 1);
    vector<int> L(n + 1), R(n + 1);

    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> L[i] >> R[i];

    for (int t = 1;; t++) {
        auto b = a;
        for (int i = 1; i <= n; i++)
            for (int j = L[i]; j <= R[i]; j++) b[i] = max(b[i], a[j]);

        if (b == a) {
            cout << t << '\n';
            return 0;
        }

        a = b;
    }
}
