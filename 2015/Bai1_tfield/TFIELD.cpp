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
const str NAME = "TFIELD";

// Sap cac da giac (long nhau) theo dien tich tang dan -> khoang i = vanh giua da giac i va i - 1.
// Vung cung mau = mot day khoang lien tiep. Voi moi mau c: hai con tro, cua so co toi da k khoang
// khac mau c, tong dien tich lon nhat. Dien tich nhan doi tinh bang __int128 (toa do 1e9, 1000
// dinh); in X / 2 voi mot chu so thap phan.
typedef __int128 i128;
int m, k;
vector<pair<i128, int>> poly;  // (2 * dien tich, mau)

void printHalf(i128 x) {
    str s;
    i128 q = x / 2;
    if (q == 0) s = "0";

    while (q > 0) {
        s += char('0' + (int)(q % 10));
        q /= 10;
    }

    reverse(all(s));
    cout << s << (x % 2 ? ".5" : ".0") << endl;
}

namespace sub3 {  // mot loi giai chung (sub1, sub2 la truong hop rieng)
    void solve() {
        sort(all(poly));
        vector<i128> pre(m + 1, 0);  // pre[i] = 2 * dien tich da giac thu i (tinh tu 1)
        FOR(i, 1, m) pre[i] = poly[i - 1].fi;
        i128 best = 0;

        FOR(c, 1, m) {
            int l = 1, bad = 0;
            FOR(r, 1, m) {
                bad += poly[r - 1].se != c;
                while (bad > k) {
                    bad -= poly[l - 1].se != c;
                    l++;
                }

                best = max(best, pre[r] - pre[l - 1]);
            }
        }

        printHalf(best);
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

    cin >> m >> k;
    FOR(i, 1, m) {
        int cnt, c;
        cin >> cnt >> c;
        vector<ll> x(cnt), y(cnt);

        FOD(j, 0, cnt) cin >> x[j] >> y[j];
        i128 a = 0;

        FOD(j, 0, cnt) {
            int nx = (j + 1) % cnt;
            a += (i128)x[j] * y[nx] - (i128)x[nx] * y[j];
        }

        if (a < 0) a = -a;
        poly.pb({a, c});
    }

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub3::solve();
    return 0;
}
