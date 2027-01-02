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
const str NAME = "STEEL";

// Nhat cat theo canh e cat duong thang qua e trong manh hien tai. Vi duong thang cua hai canh khong
// ke nhau khong cat nhau trong tam thep, doan cat = canh e + phan keo dai o moi dau mut: phan keo
// dai qua dinh v (chung voi canh ke f) bang 0 neu f da cat, nguoc lai keo toi bien tam thep. Vay
// tai moi dinh v, canh nao (trong hai canh qua v) cat truoc thi tra phan keo dai cua no qua v. Chi
// phi = chu vi khuon + tong tai moi dinh min(a_v, b_v), tru khi moi dinh deu chon cung mot chieu
// quanh vong (khong co thu tu nao nhu vay) -> doi mot dinh voi chenh lech nho nhat. O(N * M).
typedef long double ld;
int nS, nM;

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<ld> sx(nS), sy(nS);
        FOD(i, 0, nS) cin >> sx[i] >> sy[i];
        cin >> nM;
        vector<ld> mx(nM), my(nM);

        FOD(i, 0, nM) cin >> mx[i] >> my[i];
        // tia tu (px, py) theo huong (dx, dy) (don vi): do dai toi bien tam thep (loi) = min t > 0
        // cat canh.
        auto exitLen = [&](ld px, ld py, ld dx, ld dy) {
            ld best = 1e18;
            FOD(i, 0, nS) {
                int j = (i + 1) % nS;
                ld ex = sx[j] - sx[i], ey = sy[j] - sy[i];
                ld den = dx * ey - dy * ex;

                if (fabsl(den) < 1e-15) continue;
                ld t = ((sx[i] - px) * ey - (sy[i] - py) * ex) / den;
                ld u = ((sx[i] - px) * dy - (sy[i] - py) * dx) / den;

                if (t > -1e-9 && u > -1e-9 && u < 1 + 1e-9) best = min(best, max((ld)0, t));
            }

            return best >= 1e17 ? (ld)0 : best;
        };

        ld per = 0, sum = 0, fix = 1e18;
        int dirA = 0, dirB = 0;

        FOD(i, 0, nM) {
            int j = (i + 1) % nM;
            per
                += hypotl(mx[j] - mx[i], my[j] - my[i]);
        }

        FOD(v, 0, nM) {
            int p = (v + nM - 1) % nM, q = (v + 1) % nM;  // canh e = (p -> v), canh f = (v -> q)
            ld ex = mx[v] - mx[p], ey = my[v] - my[p], el = hypotl(ex, ey);
            ld a = exitLen(mx[v], my[v], ex / el, ey / el);
            ld fx = mx[v] - mx[q], fy = my[v] - my[q], fl = hypotl(fx, fy);
            ld b = exitLen(mx[v], my[v], fx / fl, fy / fl);

            sum += min(a, b);
            fix = min(fix, fabsl(a - b));

            if (a < b)
                dirA++;
            else if (b < a)
                dirB++;
        }

        if (dirA == nM || dirB == nM) sum += fix;
        cout << fixed << setprecision(4) << (double)(per + sum) << endl;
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

    cin >> nS;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
