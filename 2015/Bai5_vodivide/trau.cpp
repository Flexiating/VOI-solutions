// Trau: DP tren tap dong con lai, thu moi cap; bang a thi Son lay dong co b lon hon.
#include <bits/stdc++.h>

using namespace std;
int n;
long long a[20], b[20];
map<int, long long> memo;

long long f(int mask) {
    if (!mask) return 0;
    auto it = memo.find(mask);
    if (it != memo.end()) return it->second;
    int i = __builtin_ctz(mask);
    long long best = LLONG_MIN;

    for (int j = i + 1; j < n; j++)
        if (mask >> j & 1) {
            long long g = a[i] < a[j] ? b[i] : a[i] > a[j] ? b[j] : max(b[i], b[j]);
            best = max(best, g + f(mask ^ (1 << i) ^ (1 << j)));
        }

    return memo[mask] = best;
}

int main() {
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];
    cout << f((1 << n) - 1) << '\n';
}
