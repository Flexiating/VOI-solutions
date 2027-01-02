// ./checker input out_sol out_trau: neu trau in 0 thi sol in 0; nguoc lai cap cua sol phai hop le
// (doan noi chi cham cac doan khac tai hai dau).
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
vector<ll> X, Y;

ll orient(int a, int b, int c) {
    return (X[b] - X[a]) * (Y[c] - Y[a]) - (Y[b] - Y[a]) * (X[c] - X[a]);
}

bool onSeg(int a, int b, int i) {
    return orient(a, b, i) == 0 && min(X[a], X[b]) <= X[i] && X[i] <= max(X[a], X[b]) &&
           min(Y[a], Y[b]) <= Y[i] && Y[i] <= max(Y[a], Y[b]);
}

int main(int argc, char **argv) {
    ifstream in(argv[1]), o1(argv[2]), o2(argv[3]);
    int T;
    in >> T;

    while (T--) {
        X.clear();
        Y.clear();
        vector<pair<int, int>> E;
        int na = 0;

        for (int c = 0; c < 2; c++) {
            int n, m;
            in >> n >> m;
            int base = X.size();

            if (c == 0) na = n;

            for (int i = 0; i < n; i++) {
                ll x, y;
                in >> x >> y;
                X.push_back(x);
                Y.push_back(y);
            }

            for (int i = 0; i < m; i++) {
                int p, q;
                in >> p >> q;
                E.push_back({p - 1 + base, q - 1 + base});
            }
        }

        ll a1, a2;
        if (!(o1 >> a1) || !(o2 >> a2)) return 1;
        if (a2 != 0) o2 >> a2;

        if (a1 == 0) {
            if (a2 != 0) {
                puts("sol bao 0 nhung co dap an");
                return 1;
            }

            continue;
        }

        ll b1;
        o1 >> b1;
        int a = a1 - 1, b = na + b1 - 1;

        if (a < 0 || a >= na || b < na || b >= (int)X.size()) {
            puts("chi so sai");
            return 1;
        }

        for (auto [p, q] : E) {
            // moi diem chung cua [a,b] va [p,q] phai la a hoac b
            ll d1 = orient(a, b, p), d2 = orient(a, b, q), d3 = orient(p, q, a),
               d4 = orient(p, q, b);

            if (!d1 && !d2) {  // thang hang
                auto key = [&](int i) {
                    return X[a] != X[b] ? X[i] : Y[i];
                };

                ll lo = max(min(key(a), key(b)), min(key(p), key(q))),
                   hi = min(max(key(a), key(b)), max(key(p), key(q)));

                if (lo < hi) {
                    puts("chong len doan");
                    return 1;
                }

                continue;
            }

            if (((d1 > 0) != (d2 > 0)) && d1 && d2 && ((d3 > 0) != (d4 > 0)) && d3 && d4) {
                puts("cat");
                return 1;
            }

            for (int e : {p, q})
                if (onSeg(a, b, e) && e != a && e != b && !(X[e] == X[a] && Y[e] == Y[a]) &&
                    !(X[e] == X[b] && Y[e] == Y[b])) {
                    puts("cham dinh");
                    return 1;
                }

            if (onSeg(p, q, a) && a != p && a != q) { /* a nam tren doan: chung tai a - cho phep */
            }
        }
    }

    return 0;
}
