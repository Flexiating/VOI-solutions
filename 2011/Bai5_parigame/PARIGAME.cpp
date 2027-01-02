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
const str NAME = "PARIGAME";

// Trang thai = bang con r dong dau, c cot dau. Nuoc di: (r-1, c) neu dong r (tren c cot) co tong
// chan; (r, c-1) neu cot c chan. Nguoi khong con nuoc di (hoac bang da rong) la nguoi thua.
// win[r][c] = co nuoc toi trang thai thua. O(n^2) bang chan le tien to.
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

int n;

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<vector<char>> rp(n + 1, vector<char>(n + 1, 0)), cp(n + 1, vector<char>(n + 1, 0)),
            win(n + 1, vector<char>(n + 1, 0));

        FOR(i, 1, n)
            FOR(j, 1, n) {
                int a = rd() & 1;
                rp[i][j] = rp[i][j - 1] ^ a;
                cp[i][j] = cp[i - 1][j] ^ a;
            }

        FOR(r, 1, n)
            FOR(c, 1, n) {
                bool w = false;
                if (!rp[r][c] && !win[r - 1][c])
                    w = true;  // xoa dong r (r - 1 = 0 la bang rong: doi thu thua)

                if (!cp[r][c] && !win[r][c - 1]) w = true;
                win[r][c] = w;
            }

        cout << (win[n][n] ? "YES" : "NO") << endl;
    }
}

int main() {
    if (fopen((NAME + ".inp").c_str(), "r")) {
        freopen((NAME + ".inp").c_str(), "r", stdin);
        freopen((NAME + ".out").c_str(), "w", stdout);
    }

    int k = rd();
    while (k--) {
        n = rd();

#ifdef FORCE
        FORCE::solve();
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        sub2::solve();
    }

    return 0;
}
