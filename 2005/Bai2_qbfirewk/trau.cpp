// Trau: liet ke moi day vong, lay phep quay nho nhat, loc theo so canh mau C, sap xep va tim vi
// tri.
#include <bits/stdc++.h>

using namespace std;
int n, m, K, C, L;
set<vector<int>> codes;
vector<int> cur;

void go(int i) {
    if (i == L) {
        if (abs(cur[L - 1] - cur[0]) != 1) return;
        int k = count(cur.begin(), cur.end(), C);
        if (k != K) return;
        vector<int> best = cur;

        for (int r = 1; r < L; r++) {
            vector<int> t(cur.begin() + r, cur.end());
            t.insert(t.end(), cur.begin(), cur.begin() + r);
            best = min(best, t);
        }

        codes.insert(best);
        return;
    }

    for (int c = 1; c <= m; c++) {
        if (i > 0 && abs(c - cur[i - 1]) != 1) continue;
        cur[i] = c;
        go(i + 1);
    }
}

int main() {
    cin >> n >> m >> K >> C;
    L = 2 * n;
    vector<int> s(L);

    for (auto &x : s) cin >> x;
    cur.assign(L, 0);
    go(0);
    int r = 1;

    for (auto &c : codes) {
        if (c == s) break;
        r++;
    }

    cout << codes.size() << '\n' << r << '\n';
}
