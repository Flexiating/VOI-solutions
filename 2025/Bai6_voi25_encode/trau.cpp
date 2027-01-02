// Trau: duyet moi day S (K^N), tinh day dac trung bang sap xep hau to.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, k, q;
    cin >> n >> k >> q;
    vector<int> L(n);

    for (auto &x : L) cin >> x;
    vector<pair<int, int>> sw(q);
    for (auto &p : sw) cin >> p.first >> p.second;
    map<vector<int>, long long> cnt;
    vector<int> s(n, 1);

    while (true) {
        vector<vector<int>> suf;
        for (int i = 0; i < n; i++) suf.push_back(vector<int>(s.begin() + i, s.end()));
        sort(suf.begin(), suf.end());
        vector<int> l;

        for (auto &v : suf) l.push_back(v.size());
        cnt[l]++;
        int i = n - 1;

        while (i >= 0 && s[i] == k) {
            s[i] = 1;
            i--;
        }

        if (i < 0) break;
        s[i]++;
    }

    cout << cnt[L] % 1000000007 << '\n';
    for (auto [i, j] : sw) {
        swap(L[i - 1], L[j - 1]);
        cout << cnt[L] % 1000000007 << '\n';
    }
}
