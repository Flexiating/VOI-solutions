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
const str NAME = "BALLGMVN";

// Voi moi bi p, chuan hoa huong toi cac bi khac (chia gcd, doi dau ve mot nua mat phang) -> cac bi
// cung huong thang hang voi p. Trong mot nhom co >= 2 bi, neu co bi khac mau p thi ba bi (p, bi do,
// bi bat ky khac) khong cung mau. O(N^2 log N), N = 2n.
int n;
vector<ll> X, Y;

namespace sub3 {  // mot loi giai chung
    void solve() {
        int N = 2 * n;
        FOR(p, 1, N) {
            vector<tuple<ll, ll, int>> d;
            d.reserve(N);

            FOR(q, 1, N) {
                if (q == p) continue;
                ll dx = X[q] - X[p], dy = Y[q] - Y[p], g = __gcd(llabs(dx), llabs(dy));
                dx /= g;
                dy /= g;

                if (dx < 0 || (dx == 0 && dy < 0)) {
                    dx = -dx;
                    dy = -dy;
                }

                d.pb({dx, dy, q});
            }

            sort(all(d));
            for (int i = 0, j; i < (int)d.size(); i = j) {
                j = i;
                while (j < (int)d.size() && get<0>(d[j]) == get<0>(d[i]) &&
                       get<1>(d[j]) == get<1>(d[i]))

                    j++;

                if (j - i < 2) continue;

                FOD(t, i, j) {
                    int q = get<2>(d[t]);
                    if ((q > n) != (p > n)) {
                        int r = get<2>(d[t == i ? i + 1 : i]);
                        cout << p << " " << q << " " << r << endl;
                        return;
                    }
                }
            }
        }

        cout << -1 << endl;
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

    cin >> n;
    X.resize(2 * n + 1);
    Y.resize(2 * n + 1);
    FOR(i, 1, 2 * n) cin >> X[i] >> Y[i];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub3::solve();
    return 0;
}
