#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> b(n), c(n);

    for (auto &x : b) cin >> x;
    for (auto &x : c) cin >> x;
    long long best = LLONG_MAX;

    for (auto x : b)
        for (auto y : c) best = min(best, llabs(x + y));

    cout << best << '\n';
}
