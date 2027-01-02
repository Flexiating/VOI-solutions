// Trau: de quy co nho tinh tong truc tiep.
#include <bits/stdc++.h>

using namespace std;
int n;
vector<vector<long long>> a;
map<pair<int, int>, bool> memo;

bool win(int r, int c) {
    if (r == 0 || c == 0) return false;
    auto it = memo.find({r, c});
    if (it != memo.end()) return it->second;
    bool w = false;
    long long rs = 0;

    for (int j = 0; j < c; j++) rs += a[r - 1][j];
    long long cs = 0;
    for (int i = 0; i < r; i++) cs += a[i][c - 1];
    if (rs % 2 == 0 && !win(r - 1, c)) w = true;
    if (cs % 2 == 0 && !win(r, c - 1)) w = true;

    return memo[{r, c}] = w;
}

int main() {
    int k;
    cin >> k;

    while (k--) {
        cin >> n;
        a.assign(n, vector<long long>(n));

        for (auto &r : a)
            for (auto &x : r) cin >> x;

        memo.clear();
        cout << (win(n, n) ? "YES" : "NO") << '\n';
    }
}
