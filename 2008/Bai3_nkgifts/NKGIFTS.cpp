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
const str NAME = "NKGIFTS";

// Theo doi mot o qua tung lan gap: (hang r, cot c, tang l tinh tu tren, chieu cao chong h, canh S).
// Cat ngang: o nua tren giu nguyen, tang + h; o nua duoi bi lat len tren: tang h - 1 - l, hang S -
// 1 - r. Cat doc: o nua trai lat len tren: tang H - 1 - l, cot S - 1 - c - S/2; o nua phai: tang +
// H, cot - S/2. So tang toi 4^40 = 2^80 -> __int128.
typedef __int128 i128;

str toS(i128 x) {
    if (x == 0) return "0";
    str s;

    while (x > 0) {
        s += char('0' + (int)(x % 10));
        x /= 10;
    }

    reverse(all(s));
    return s;
}

int K;

i128 track(ll r, ll c) {
    ll S = 1LL << K;
    i128 h = 1, l = 0;

    FOR(t, 1, K) {
        ll half = S / 2;
        if (r < half)
            l += h;
        else {
            l = h - 1 - l;
            r = S - 1 - r;
        }

        h *= 2;
        if (c < half) {
            l = h - 1 - l;
            c = S - 1 - c - half;
        } else {
            l += h;
            c -= half;
        }

        h *= 2;
        S = half;
    }

    return l + 1;
}

namespace sub2 {  // mot loi giai chung
    void solve() {
        ll p, q, u, v;
        cin >> p >> q >> u >> v;
        cout << toS(track(p, q)) << " " << toS(track(u, v)) << endl;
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

    cin >> K;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
