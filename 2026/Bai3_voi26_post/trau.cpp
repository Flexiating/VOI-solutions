// Trau: kiem tra truc tiep tung doan [L, R] trong [U, V].
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> a(n + 1);

    for (int i = 1; i <= n; i++) cin >> a[i];

    while (q--) {
        int u, v;
        cin >> u >> v;
        long long c = 0;

        for (int L = u; L <= v; L++)
            for (int R = L; R <= v; R++) {
                bool ok = true;
                for (int j = L; j <= R && ok; j++)
                    for (int i = 1; i <= n; i++)
                        if ((i < L || i > R) && a[i] == a[j]) {
                            ok = false;
                            break;
                        }

                c += ok;
            }

        cout << c << '\n';
    }
}
