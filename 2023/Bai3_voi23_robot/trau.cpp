// Trau: voi moi o tinh min khoang cach Manhattan toi moi tram, lay max.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int W, L, n, q;
    cin >> W >> L >> n >> q;
    set<pair<int, int>> S;

    for (int i = 0; i < n; i++) {
        int r, c;
        cin >> r >> c;
        S.insert({r, c});
    }

    auto calc = [&]() {
        int best = 0;
        for (int r = 1; r <= W; r++)
            for (int c = 1; c <= L; c++) {
                int d = INT_MAX;
                for (auto [a, b] : S) d = min(d, abs(a - r) + abs(b - c));
                best = max(best, d);
            }

        return best;
    };

    cout << calc() << '\n';
    while (q--) {
        int r, c;
        cin >> r >> c;

        if (S.count({r, c}))
            S.erase({r, c});
        else
            S.insert({r, c});

        cout << calc() << '\n';
    }
}
