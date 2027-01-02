#include <bits/stdc++.h>

using namespace std;
int S, n;
vector<int> c, m;

long long go(int i, int rem) {
    if (i == n) return rem == 0;
    long long r = 0;
    for (int t = 0; t <= m[i] && t * c[i] <= rem; t++) r += go(i + 1, rem - t * c[i]);

    return r;
}

int main() {
    cin >> S >> n;
    c.resize(n);
    m.resize(n);
    for (int i = 0; i < n; i++) cin >> c[i] >> m[i];
    cout << go(0, S) << '\n';
}
