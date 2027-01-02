// Trau: voi moi doan, thu moi phep dao, dem day khac nhau bang set.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1);

    for (int i = 1; i <= n; i++) cin >> a[i];
    vector<bool> rem(n + 2, false);

    while (q--) {
        int p;
        cin >> p;
        rem[p] = true;
        long long best = 0;

        for (int l = 1; l <= n; l++) {
            if (rem[l] || (l > 1 && !rem[l - 1])) continue;
            int r = l;
            while (r + 1 <= n && !rem[r + 1]) r++;
            vector<int> b(a.begin() + l, a.begin() + r + 1);
            set<vector<int>> s;

            s.insert(b);
            for (int i = 0; i < (int)b.size(); i++)
                for (int j = i + 1; j < (int)b.size(); j++) {
                    auto c = b;
                    reverse(c.begin() + i, c.begin() + j + 1);
                    s.insert(c);
                }

            best = max(best, (long long)s.size());
        }

        cout << best << '\n';
    }
}
