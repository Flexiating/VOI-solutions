// Trau: liet ke moi cach chia hop le cua C', sap xep theo thu tu tu dien nguoc, so sanh.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int m, q;
    cin >> m >> q;
    vector<int> c(m + 1);

    for (int i = 1; i <= m; i++) cin >> c[i];

    while (q--) {
        int L, R;
        long long X, Y;
        cin >> L >> R >> X >> Y;
        vector<vector<int>> all;
        vector<int> cur;

        function<void(int)> go = [&](int i) {
            if (i > R) {
                all.push_back(cur);
                return;
            }

            set<int> s;
            for (int j = i; j <= R && !s.count(c[j]); j++) {
                s.insert(c[j]);
                cur.push_back(j - i + 1);
                go(j + 1);
                cur.pop_back();
            }
        };

        go(L);
        sort(all.begin(), all.end(),
             [](const vector<int> &a, const vector<int> &b) { return a > b; });

        auto &a = all[X - 1], &b = all[Y - 1];
        int k = 0;
        while (k < (int)a.size() && k < (int)b.size() && a[k] == b[k]) k++;
        cout << k << '\n';
    }
}
