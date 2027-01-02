// Sinh: chon ngau nhien mot ma hoa hop le (liet ke nhu trau).
#include <bits/stdc++.h>

using namespace std;
int n, m, K, C, L;
set<vector<int>> codes;
vector<int> cur;

void go(int i) {
    if (i == L) {
        if (abs(cur[L - 1] - cur[0]) != 1) return;
        if (count(cur.begin(), cur.end(), C) != K) return;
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

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    while (true) {
        n = rng() % 5 + 1;
        m = rng() % 4 + 2;
        K = rng() % 3;
        C = rng() % m + 1;
        L = 2 * n;
        cur.assign(L, 0);
        codes.clear();
        go(0);
        if (codes.empty()) continue;
        auto it = codes.begin();

        advance(it, rng() % codes.size());
        printf("%d %d %d %d\n", n, m, K, C);
        for (int x : *it) printf("%d ", x);
        puts("");

        return 0;
    }
}
