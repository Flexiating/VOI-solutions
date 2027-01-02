// Trau: thu moi hoan vi gan cot cho canh sat.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> c(n), t(n);

    for (int i = 0; i < n; i++) cin >> c[i] >> t[i];
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    long long best = LLONG_MAX;

    do {
        long long w = 0;
        for (int i = 0; i < n; i++) w = max(w, t[i] * llabs(c[i] - p[i]));
        best = min(best, w);
    } while (next_permutation(p.begin(), p.end()));

    cout << best << '\n';
}
