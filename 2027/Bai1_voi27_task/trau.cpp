// Trau: thu moi cach chia ngay.
#include <bits/stdc++.h>

using namespace std;
int n, L, R;
long long w[50], best = LLONG_MIN;

void go(int i, int day, long long sum) {
    if (i == n) {
        best = max(best, sum);
        return;
    }

    for (int k = 1; k <= R && i + k <= n; k++) {
        sum += w[i + k - 1] * day;
        if (k >= L) go(i + k, day + 1, sum);
    }
}

int main() {
    cin >> n >> L >> R;
    for (int i = 0; i < n; i++) cin >> w[i];
    go(0, 1, 0);
    cout << best << '\n';
}
