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
const str NAME = "MINCUT";

// Tong tien to 2 chieu. Cat ngang sau dong r: tong phan tren T(r) tang theo r -> chat nhi phan tim
// r gan S/2 nhat. Tuong tu cat doc. Moi truy van O(log). Doc nhanh vi du lieu toi ~5e6 so.
int m, n, q;
vector<vector<ll>> P;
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
    while (c != '-' && (c < '0' || c > '9')) c = gc();
    bool neg = c == '-';

    if (neg) c = gc();
    ll x = 0;

    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }

    return neg ? -x : x;
}

inline ll rect(int x, int y, int u, int v) {
    return P[u][v] - P[x - 1][v] - P[u][y - 1] + P[x - 1][y - 1];
}

namespace sub2 {  // m, n <= 100: thu moi duong cat
    bool check() {
        return m <= 100 && n <= 100;
    }

    ll query(int x, int y, int u, int v) {
        ll S = rect(x, y, u, v), best = LLONG_MAX;
        FOD(r, x, u) best = min(best, llabs(S - 2 * rect(x, y, r, v)));
        FOD(c, y, v) best = min(best, llabs(S - 2 * rect(x, y, u, c)));

        return best;
    }
}

namespace sub3 {  // chat nhi phan
    ll query(int x, int y, int u, int v) {
        ll S = rect(x, y, u, v), best = LLONG_MAX;
        if (x < u) {
            int lo = x, hi = u - 1;
            while (lo < hi) {
                int mid = (lo + hi) / 2;
                if (2 * rect(x, y, mid, v) >= S)
                    hi = mid;
                else
                    lo = mid + 1;
            }

            for (int r : {lo - 1, lo})
                if (r >= x && r < u) best = min(best, llabs(S - 2 * rect(x, y, r, v)));
        }

        if (y < v) {
            int lo = y, hi = v - 1;
            while (lo < hi) {
                int mid = (lo + hi) / 2;
                if (2 * rect(x, y, u, mid) >= S)
                    hi = mid;
                else
                    lo = mid + 1;
            }

            for (int c : {lo - 1, lo})
                if (c >= y && c < v) best = min(best, llabs(S - 2 * rect(x, y, u, c)));
        }

        return best;
    }
}

int main() {
    if (fopen((NAME + ".inp").c_str(), "r")) {
        freopen((NAME + ".inp").c_str(), "r", stdin);
        freopen((NAME + ".out").c_str(), "w", stdout);
    }

    m = rd();
    n = rd();
    q = rd();
    P.assign(m + 1, vector<ll>(n + 1, 0));

    FOR(i, 1, m)
        FOR(j, 1, n) P[i][j] = rd() + P[i - 1][j] + P[i][j - 1] - P[i - 1][j - 1];

    str out;
    out.reserve(q * 8);

    FOR(t, 1, q) {
        int x = rd(), y = rd(), u = rd(), v = rd();
        ll a;

#ifdef FORCE
        a = FORCE::query(x, y, u, v);
#else
        a = sub2::check() ? sub2::query(x, y, u, v) : sub3::query(x, y, u, v);
#endif

        out += to_string(a);
        out += '\n';
    }

    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
