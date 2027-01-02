#include <bits/stdc++.h>

using namespace std;

int main() {
    int q;
    string t;
    cin >> q >> t;
    int m = t.size();

    while (q--) {
        int k;
        cin >> k;
        int best = 0;

        for (int p = 0; p < m; p++)
            for (int qq = p; qq < m; qq++) {
                int L = qq - p + 1;
                if (qq + L >= m) break;
                int c = 0;

                for (int j = 0; j < L; j++) c += t[p + j] != t[qq + 1 + j];
                if (c <= k) best = max(best, L);
            }

        cout << best << '\n';
    }
}
