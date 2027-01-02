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
const str NAME = "COLOREC";

// Toa do trong [-200, 200] -> luoi 401 x 401, col[x][y] = mau (0 neu trong). Voi moi cap cot x1 <
// x2, quet cac hang y: neu ca hai co diem va khac mau (a, b) thi ghep voi cac hang truoc co cap mau
// (c, d) la hai mau con lai (ca hai thu tu). O(401^3 / 2) ~ 3.2e7.
int n;

namespace sub2 {  // mot loi giai chung
    void solve() {
        static int col[401][401];
        FOR(i, 1, n) {
            int x, y, c;
            cin >> x >> y >> c;
            col[x + 200][y + 200] = c;
        }

        vector<int> xs;
        FOD(x, 0, 401) {
            bool any = false;
            FOD(y, 0, 401)
                if (col[x][y]) any = true;

            if (any) xs.pb(x);
        }

        ll ans = 0;
        FOD(i, 0, (int)xs.size())
            FOD(j, i + 1, (int)xs.size()) {
                int *A = col[xs[i]], *B = col[xs[j]];
                ll cnt[5][5] = {};

                FOD(y, 0, 401) {
                    int a = A[y], b = B[y];
                    if (!a || !b || a == b) continue;
                    int o[2], t = 0;

                    FOR(c, 1, 4)
                        if (c != a && c != b) o[t++] = c;

                    ans += cnt[o[0]][o[1]] + cnt[o[1]][o[0]];
                    cnt[a][b]++;
                }
            }

        cout << ans << endl;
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

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
