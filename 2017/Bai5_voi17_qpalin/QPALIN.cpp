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
const str NAME = "QPALIN";

// Xau doi xung cap 0 <=> toi da mot ki tu xuat hien so le lan. Trang thai: mat na chan le (|Omega|
// <= 5 -> 32) va so vi tri tot i trong (1, n) da gap (cat o k). f[r][mask][c] = so cach viet r ki
// tu con lai de xau hop le. So luong toi da 5^50 < 2^127 -> __int128. Dung xau thu t: thu tung ki
// tu theo thu tu tu dien, tru dan.
typedef __int128 i128;
int n, k;
str om;
i128 t;

i128 readBig() {
    str s;
    cin >> s;
    i128 r = 0;
    for (char ch : s) r = r * 10 + (ch - '0');

    return r;
}

int A;
i128 f[52][32][52];

bool okMask(int mask) {
    return __builtin_popcount(mask) <= 1;
}

namespace sub5 {
    void solve() {
        // vi tri sau khi dat xong co do dai len = n - r; them ki tu thu (n - r + 1)
        FOD(mask, 0, MASK(A))
            FOR(c, 0, k) f[0][mask][c] = (okMask(mask) && c >= k);

        FOR(r, 1, n)
            FOD(mask, 0, MASK(A))
                FOR(c, 0, k) {
                    int len = n - r + 1;
                    i128 s = 0;

                    FOD(ch, 0, A) {
                        int nm = mask ^ MASK(ch);
                        int nc = c + (len >= 2 && len <= n - 1 && okMask(nm));
                        s += f[r - 1][nm][min(nc, k)];
                    }

                    f[r][mask][c] = s;
                }

        str res;
        int mask = 0, c = 0;

        FOR(pos, 1, n) {
            int r = n - pos;
            FOD(ch, 0, A) {
                int nm = mask ^ MASK(ch);
                int nc = min(k, c + (pos >= 2 && pos <= n - 1 && okMask(nm)));
                i128 w = f[r][nm][nc];

                if (t <= w) {
                    res += om[ch];
                    mask = nm;
                    c = nc;
                    break;
                }

                t -= w;
            }
        }

        cout << res << endl;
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

    cin >> n >> k >> om;
    sort(all(om));
    om.erase(unique(all(om)), om.end());
    A = om.size();
    t = readBig();

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub5::solve();  // mot loi giai chung cho moi sub
    return 0;
}
