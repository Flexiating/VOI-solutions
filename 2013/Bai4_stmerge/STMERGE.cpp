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
const str NAME = "STMERGE";

// dp[i][j][s]: da dung i ky tu cua X, j ky tu cua Y, ky tu cuoi lay tu X (s = 0) hay Y (s = 1).
// Chuyen sang xau kia o cap (x_i, y_j) ton c[i][j]. O(mn) moi bo, mang cuon.
static char buf[1 << 25];
int bufLen = 0, bufPos = 0;

inline int gc() {
    if (bufPos == bufLen) {
        bufLen = fread(buf, 1, sizeof(buf), stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }

    return buf[bufPos++];
}

inline ll rd() {
    int c = gc();
    while (c < '0' || c > '9') c = gc();
    ll x = 0;

    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }

    return x;
}

const ll INFLL = 4e18;

int m, n;

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<vector<ll>> c(m + 1, vector<ll>(n + 1));
        FOR(i, 1, m)
            FOR(j, 1, n) c[i][j] = rd();

        vector<ll> px(n + 1, INFLL), py(n + 1, INFLL), cx(n + 1), cy(n + 1);
        // hang i = 0: chi dung Y
        FOR(j, 1, n) py[j] = 0;

        FOR(i, 1, m) {
            cx[0] = 0;
            cy[0] = INFLL;

            FOR(j, 1, n) {
                cx[j] = min(px[j], py[j] == INFLL ? INFLL : py[j] + c[i][j]);
                cy[j] = min(cy[j - 1], cx[j - 1] == INFLL ? INFLL : cx[j - 1] + c[i][j]);
            }

            swap(px, cx);
            swap(py, cy);
        }

        cout << min(px[n], py[n]) << endl;
    }
}

int main() {
    if (fopen((NAME + ".inp").c_str(), "r")) {
        freopen((NAME + ".inp").c_str(), "r", stdin);
        freopen((NAME + ".out").c_str(), "w", stdout);
    }

    int Q = rd();
    while (Q--) {
        m = rd();
        n = rd();

#ifdef FORCE
        FORCE::solve();
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        sub2::solve();
    }

    return 0;
}
