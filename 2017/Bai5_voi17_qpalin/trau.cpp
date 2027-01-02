// Trau: liet ke moi xau theo thu tu tu dien, kiem tra dinh nghia truc tiep.
#include <bits/stdc++.h>

using namespace std;

bool lv0(const string &s) {
    map<char, int> c;
    for (char ch : s) c[ch]++;
    int odd = 0;

    for (auto &[x, y] : c) odd += y & 1;
    return odd <= 1;
}

int main() {
    int n, k;
    string om;
    long long t;
    cin >> n >> k >> om >> t;
    sort(om.begin(), om.end());
    om.erase(unique(om.begin(), om.end()), om.end());
    int A = om.size();
    long long tot = 1;

    for (int i = 0; i < n; i++) tot *= A;

    for (long long x = 0; x < tot; x++) {
        string s(n, ' ');
        long long y = x;

        for (int i = n - 1; i >= 0; i--) {
            s[i] = om[y % A];
            y /= A;
        }

        if (!lv0(s)) continue;
        int cnt = 0;
        for (int i = 2; i <= n - 1; i++) cnt += lv0(s.substr(0, i));
        if (cnt < k) continue;

        if (--t == 0) {
            cout << s << '\n';
            return 0;
        }
    }

    cout << "?\n";
}
