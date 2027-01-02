#include <bits/stdc++.h>
#define ll long long
#define str string
#define FOR(i, a, b) for (int i = (a), _b = (b); i <= _b; i++)
#define FOD(i, a, b) for (int i = (a), _b = (b); i < _b; i++)
#define REP(i, a, b) for (int i = (a), _b = (b); i >= _b; i--)
#define RED(i, a, b) for (int i = (a), _b = (b); i > _b; i--)
#define pb push_back
#define pii pair<int, int>
#define fi first
#define se second
#define all(x) (x).begin(), (x).end()
#define MASK(x) (1LL << (x))
#define endl '\n'
#define CL(a, x) memset(a, x, sizeof(a))

using namespace std;

const int N = 1e6 + 5;
const int MOD1 = 1e9 + 7, MOD2 = 1e9 + 696969;
const int INF = 1e9 + 7;
const int LOG = 30;
const int ALPHABET_SIZE = 26;
const int base = 256;
const int MAXN = 1e5 + 5;
const int M = 1e3 + 7;
const str NAME = "MESSAGE1";

// Voi moi do lech (dx, dy) cua B so voi A: o (i, j) "khop" neu A[i][j] == B[i + dx][j + dy].
// Hinh chu nhat chung lon nhat = hinh chu nhat toan o khop lon nhat (histogram + ngan xep) tren
// phan giao. O((2M)(2N) * MN) ~ 1.6e9 phep don gian voi R1 = N = 100 thi nang; ta cat tia: bo qua
// do lech co phan giao <= dap an.
int R1, Nn;

namespace sub3 {  // mot loi giai chung
    void solve() {
        vector<str> A(R1), B(R1);
        for (auto &s : A) cin >> s;
        for (auto &s : B) cin >> s;
        int best = 0;
        vector<int> h(Nn + 1), st(Nn + 2);

        // sap do lech theo dien tich phan giao giam dan de cat tia som
        vector<array<int, 3>> sh;

        FOR(dx, -(R1 - 1), R1 - 1)
            FOR(dy, -(Nn - 1), Nn - 1) sh.pb({(R1 - abs(dx)) * (Nn - abs(dy)), dx, dy});

        sort(all(sh), greater<array<int, 3>>());
        for (auto [area, dx, dy] : sh) {
            if (area <= best) break;
            int i0 = max(0, -dx), i1 = min(R1, R1 - dx), j0 = max(0, -dy), j1 = min(Nn, Nn - dy),
                W = j1 - j0;

            fill(h.begin(), h.begin() + W + 1, 0);
            FOD(i, i0, i1) {
                const str &a = A[i], &b = B[i + dx];
                FOD(j, 0, W) h[j] = a[j0 + j] == b[j0 + j + dy] ? h[j] + 1 : 0;
                h[W] = 0;
                int top = 0;

                FOR(j, 0, W) {
                    while (top && h[st[top - 1]] >= h[j]) {
                        int H = h[st[--top]];
                        int L = top ? st[top - 1] + 1 : 0;
                        best = max(best, H * (j - L));
                    }

                    st[top++] = j;
                }
            }
        }

        cout << best << endl;
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    if (fopen((NAME + ".inp").c_str(), "r")) {
        freopen((NAME + ".inp").c_str(), "r", stdin);
        freopen((NAME + ".out").c_str(), "w", stdout);
    }

    int T;
    cin >> T;

    while (T--) {
        cin >> R1 >> Nn;

#ifdef FORCE
        FORCE::solve();
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        sub3::solve();
    }

    return 0;
}
