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
const str NAME = "LINEGAME";

// fp = diem lon nhat khi so o da chon le (o cuoi mang dau +), fm = khi so o chan (o cuoi mang dau
// -). O(n).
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
        const ll NEG = -(ll)4e18;
        ll fp = NEG, fm = NEG;

        FOR(i, 1, n) {
            ll a = rd();
            ll np = max({fp, a, fm == NEG ? NEG : fm + a});
            ll nm = max(fm, fp == NEG ? NEG : fp - a);

            fp = np;
            fm = nm;
        }

        cout << max(fp, fm) << endl;
    }
}

int main() {
    if (fopen((NAME + ".inp").c_str(), "r")) {
        freopen((NAME + ".inp").c_str(), "r", stdin);
        freopen((NAME + ".out").c_str(), "w", stdout);
    }

    n = rd();

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
