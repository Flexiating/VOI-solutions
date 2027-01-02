// Trau: duyet moi cach dat k - 1 vach cat.
#include <bits/stdc++.h>

using namespace std;
int n, k;
vector<long long> a;
long long best = LLONG_MAX;

void go(int i, int left, long long cur, long long worst) {
    if (i == n) {
        if (left == 0) best = min(best, worst);
        return;
    }  // a[i] vao doan hien tai

    long long c2 = cur + a[i];
    if (i == n - 1) {
        go(i + 1, left - 1, 0, max(worst, c2));
        return;
    }

    go(i + 1, left, c2, worst);
    if (left > 1) go(i + 1, left - 1, 0, max(worst, c2));
}

int main() {
    cin >> n >> k;
    a.resize(n);
    for (auto &x : a) cin >> x;
    go(0, k, 0, LLONG_MIN);
    cout << best << '\n';
}
