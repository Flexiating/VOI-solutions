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
const str NAME = "HAM12";

// Nhan doi xau vong G thanh G + G; voi moi gen mau va moi diem bat dau s, dem so vi tri khac nhau.
// O(k * n * m) <= 1e8 phep so sanh don gian, cat ngay khi so loi vuot dap an hien tai.
int n, m, k;

namespace sub2 {  // mot loi giai chung
    void solve() {
        str g;
        cin >> g;
        g += g;
        int best = m;

        FOR(t, 1, k) {
            str p;
            cin >> p;

            FOD(s, 0, n) {
                int d = 0;
                const char *a = g.data() + s;

                FOD(j, 0, m) {
                    d += a[j] != p[j];
                    if (d >= best) break;
                }

                best = min(best, d);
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

    cin >> n >> m >> k;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
