// Trau: thu moi 4 o, voi moi o thuong kiem tra truc tiep xem co quan nao khong che.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int K;
    cin >> K;
    vector<int> r(K), c(K);
    vector<long long> v(K);
    bool b[8][8] = {};

    for (int i = 0; i < K; i++) {
        cin >> r[i] >> c[i] >> v[i];
        r[i]--;
        c[i]--;
        b[r[i]][c[i]] = true;
    }

    auto hit = [&](int t, int pr, int pc, int x, int y) {
        int dr = abs(pr - x), dc = abs(pc - y);
        if (!dr && !dc) return false;
        if (t == 0) return pr == x || pc == y || dr == dc;
        if (t == 1) return pr == x || pc == y;
        if (t == 2) return dr == dc;

        return (dr == 1 && dc == 2) || (dr == 2 && dc == 1);
    };

    long long best = 0;
    for (int a = 0; a < 64; a++)
        for (int bb = 0; bb < 64; bb++)
            for (int cc = 0; cc < 64; cc++)
                for (int d = 0; d < 64; d++) {
                    int p[4] = {a, bb, cc, d};
                    bool ok = true;

                    for (int i = 0; i < 4 && ok; i++) {
                        if (b[p[i] / 8][p[i] % 8]) ok = false;

                        for (int j = 0; j < i; j++)
                            if (p[i] == p[j]) ok = false;
                    }

                    if (!ok) continue;
                    long long s = 0;

                    for (int i = 0; i < K; i++) {
                        bool h = false;
                        for (int t = 0; t < 4 && !h; t++)
                            h = hit(t, p[t] / 8, p[t] % 8, r[i], c[i]);

                        if (h) s += v[i];
                    }

                    best = max(best, s);
                }

    cout << best << '\n';
}
