// Trau: voi moi cach ghep cap, cuc tieu ham loi f(s1, s2) bang tim kiem tam phan long nhau 4 chieu.
#include <bits/stdc++.h>

using namespace std;
typedef double ld;

struct P {
    ld x, y;
};

ld D(P a, P b) {
    return hypot(a.x - b.x, a.y - b.y);
}

P T[4];
int A, B, C, Dd;
ld lx, hx, ly, hy;

ld f(ld x1, ld y1, ld x2, ld y2) {
    P s{x1, y1}, t{x2, y2};
    return D(T[A], s) + D(T[B], s) + D(s, t) + D(T[C], t) + D(T[Dd], t);
}

template <class F>
ld tern(ld lo, ld hi, F g) {
    for (int i = 0; i < 38; i++) {
        ld m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (g(m1) < g(m2))
            hi = m2;
        else
            lo = m1;
    }

    return g((lo + hi) / 2);
}

int main() {
    int n;
    cin >> n;
    vector<P> p(n);

    for (auto &q : p) cin >> q.x >> q.y;
    cin >> T[2].x >> T[2].y >> T[3].x >> T[3].y;
    T[0] = p[0];
    T[1] = p[1];

    // da giac: bao loi bang cach dem: canh (i, j) la canh neu moi dinh khac cung phia
    ld per = 0, mx = 0, ab = D(p[0], p[1]);

    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            int pos = 0, neg = 0;
            for (int k = 0; k < n; k++)
                if (k != i && k != j) {
                    ld cr = (p[j].x - p[i].x) * (p[k].y - p[i].y) -
                            (p[j].y - p[i].y) * (p[k].x - p[i].x);

                    (cr > 0 ? pos : neg)++;
                }

            if (pos == 0 || neg == 0) {
                per
                    += D(p[i], p[j]);

                if (!(i == 0 && j == 1)) mx = max(mx, D(p[i], p[j]));
            }
        }

    lx = ly = 1e18;
    hx = hy = -1e18;

    for (auto &q : T) {
        lx = min(lx, q.x);
        hx = max(hx, q.x);
        ly = min(ly, q.y);
        hy = max(hy, q.y);
    }

    int pr[3][4] = {{0, 1, 2, 3}, {0, 2, 1, 3}, {0, 3, 1, 2}};
    ld best = 1e30;

    for (auto &q : pr) {
        A = q[0];
        B = q[1];
        C = q[2];
        Dd = q[3];
        best = min(best, tern(lx, hx, [&](ld x1) {
                       return tern(ly, hy, [&](ld y1) {
                           return tern(lx, hx, [&](ld x2) {
                               return tern(ly, hy, [&](ld y2) { return f(x1, y1, x2, y2); });
                           });
                       });
                   }));
    }

    printf("%.4f\n", per - ab - mx + best);
}
