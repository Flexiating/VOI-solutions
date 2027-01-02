// Trau: thu moi cap (a, b), kiem tra voi moi doan; in cap dau tien hop le hoac 0.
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

int main() {
    int T;
    cin >> T;

    while (T--) {
        X.clear();
        Y.clear();
        vector<pair<int, int>> E;
        int na = 0;

        for (int c = 0; c < 2; c++) {
            int n, m;
            cin >> n >> m;
            int base = X.size();

            if (c == 0) na = n;

            for (int i = 0; i < n; i++) {
                ll x, y;
                cin >> x >> y;
                X.push_back(x);
                Y.push_back(y);
            }

            for (int i = 0; i < m; i++) {
                int p, q;
                cin >> p >> q;
                E.push_back({p - 1 + base, q - 1 + base});
            }
        }

        int V = X.size();
        bool done = false;

        for (int a = 0; a < na && !done; a++)
            for (int b = na; b < V && !done; b++) {
                bool ok = true;
                for (auto [p, q] : E) {
                    ll d1 = orient(a, b, p), d2 = orient(a, b, q), d3 = orient(p, q, a),
                       d4 = orient(p, q, b);

                    if (!d1 && !d2) {
                        auto key = [&](int i) {
                            return X[a] != X[b] ? X[i] : Y[i];
                        };

                        ll lo = max(min(key(a), key(b)), min(key(p), key(q))),
                           hi = min(max(key(a), key(b)), max(key(p), key(q)));

                        if (lo < hi) ok = false;
                        continue;
                    }

                    if (d1 && d2 && d3 && d4 && ((d1 > 0) != (d2 > 0)) && ((d3 > 0) != (d4 > 0)))
                        ok = false;

                    for (int e : {p, q})
                        if (e != a && e != b && onSeg(a, b, e)) ok = false;
                }

                if (ok) {
                    cout << a + 1 << ' ' << b - na + 1 << '\n';
                    done = true;
                }
            }

        if (!done) cout << 0 << '\n';
    }
}
