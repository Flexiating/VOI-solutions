// Trau: DP O(N^2) tren cac diem da sap: f[i] = max so doan dung cac diem < i; doan tu j toi i (khac
// mau) bat ky.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<pair<long long, int>> p;

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        p.push_back({x, 0});
    }

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        p.push_back({x, 1});
    }

    sort(p.begin(), p.end());
    int N = 2 * n;
    vector<int> f(N + 1, 0);

    for (int i = 1; i <= N; i++) {
        f[i] = f[i - 1];
        for (int j = 1; j < i; j++)
            if (p[j - 1].second != p[i - 1].second) f[i] = max(f[i], f[j - 1] + 1);
    }

    cout << f[N] << '\n';
}
