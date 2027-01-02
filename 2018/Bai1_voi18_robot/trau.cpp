// Trau: mo phong tung giay.
#include <bits/stdc++.h>

using namespace std;

int main() {
    long long n, x, y, s;
    cin >> n >> x >> y >> s;
    vector<string> g(n);

    for (auto &r : g) cin >> r;
    auto bl = [&](long long a, long long b) {
        return a >= 1 && a <= n && b >= 1 && b <= n && g[b - 1][a - 1] == '#';
    };

    int dx[4] = {0, -1, 0, 1}, dy[4] = {-1, 0, 1, 0}, d = 0;
    while (s--) {
        while (bl(x + dx[d], y + dy[d])) d = (d + 1) % 4;
        x += dx[d];
        y += dy[d];
    }

    cout << x << ' ' << y << '\n';
}
