// Trau: liet ke 1..n, chia nhom dung nhu de, lay phan tu thu q.
#include <bits/stdc++.h>

using namespace std;

int main() {
    long long n, q;
    int m, p;
    cin >> n >> m >> p >> q;
    vector<int> c;
    int x;

    while (cin >> x) c.push_back(x);
    c.push_back(36);
    int g = (p + 1) / 2;

    if (g > (int)c.size()) g = c.size();
    vector<long long> v;

    for (long long y = 1; y <= n; y++) {
        int mx = 0;
        long long t = y;

        while (t) {
            mx = max(mx, (int)(t % 36));
            t /= 36;
        }

        int grp = 0;
        while (mx >= c[grp]) grp++;
        if (grp == g - 1) v.push_back(y);
    }

    long long r = p % 2 ? v[q - 1] : v[v.size() - q];
    string s;

    while (r) {
        int d = r % 36;
        s += d < 10 ? char('0' + d) : char('a' + d - 10);
        r /= 36;
    }

    reverse(s.begin(), s.end());
    cout << s << '\n';
}
