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
const str NAME = "BONUS";

// Tong tren hop p <= 5 hinh vuong: bao ham - loai tru tren 2^p - 1 tap con; giao cac hinh chu nhat
// van la hinh chu nhat, tinh tong bang mang cong don 2 chieu. O(k * 2^p).
int n, k, r, p;
vector<vector<ll>> pre;

ll rect(int x1, int y1, int x2, int y2) {
    if (x1 > x2 || y1 > y2) return 0;
    return pre[x2][y2] - pre[x1 - 1][y2] - pre[x2][y1 - 1] + pre[x1 - 1][y1 - 1];
}

vector<vector<int>> a;

namespace sub1 {  // n, k <= 50: danh dau tung o
    bool check() {
        return n <= 50 && k <= 50;
    }

    void solve() {
        ll best = 0;
        FOR(s, 1, k) {
            vector<vector<bool>> mk(n + 1, vector<bool>(n + 1, false));
            ll sum = 0;

            FOR(h, 1, p) {
                int x, y;
                cin >> x >> y;

                FOD(i, x, x + r)
                    FOD(j, y, y + r)
                        if (!mk[i][j]) {
                            mk[i][j] = true;
                            sum += a[i][j];
                        }
            }

            best = max(best, sum);
        }

        cout << best << endl;
    }
}

namespace sub4 {
    void solve() {
        ll best = 0;
        vector<int> X(p), Y(p);

        FOR(s, 1, k) {
            FOD(h, 0, p) cin >> X[h] >> Y[h];
            ll sum = 0;

            FOD(mask, 1, (int)MASK(p)) {
                int x1 = 1, y1 = 1, x2 = n, y2 = n;
                FOD(h, 0, p)
                    if (mask >> h & 1) {
                        x1 = max(x1, X[h]);
                        y1 = max(y1, Y[h]);
                        x2 = min(x2, X[h] + r - 1);
                        y2 = min(y2, Y[h] + r - 1);
                    }

                ll v = rect(x1, y1, x2, y2);
                sum += (__builtin_popcount(mask) & 1) ? v : -v;
            }

            best = max(best, sum);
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

    cin >> n >> k >> r >> p;
    a.assign(n + 1, vector<int>(n + 1, 0));
    pre.assign(n + 1, vector<ll>(n + 1, 0));

    FOR(i, 1, n)
        FOR(j, 1, n) {
            cin >> a[i][j];
            pre[i][j] = a[i][j] + pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1];
        }

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub4::solve();

    return 0;
}
