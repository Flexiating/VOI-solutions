// Trau: luu moi xau, moi cau hoi sap xep lai tu dau.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, q;
    string s;
    cin >> n >> q >> s;
    vector<pair<string, int>> v{{s, 0}};

    while (q--) {
        int t, p;
        cin >> t >> p;

        if (t == 1) {
            int l, r;
            char c;
            cin >> l >> r >> c;
            s = v[p].first;
            for (int i = l - 1; i < r; i++) s[i] = c;
            v.push_back({s, (int)v.size()});
        } else {
            auto o = v;
            sort(o.begin(), o.end());
            cout << o[p - 1].second << '\n';
        }
    }
}
