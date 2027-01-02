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
const str NAME = "MINROAD";

// Sap cay theo vi tri, hai con tro: voi moi dau phai r, day dau trai l xa nhat ma doan [l, r] van
// du a tung, b truc.
int n, a, b;
vector<pii> t;

namespace sub2 {  // n <= 3000: thu moi dau trai
    bool check() {
        return n <= 3000;
    }

    void solve() {
        ll best = -1;
        FOD(l, 0, n) {
            int c1 = 0, c2 = 0;
            FOD(r, l, n) {
                (t[r].se == 1 ? c1 : c2)++;
                if (c1 >= a && c2 >= b) {
                    ll len = t[r].fi - t[l].fi;
                    if (best < 0 || len < best) best = len;
                    break;
                }
            }
        }

        cout << best << endl;
    }
}

namespace sub3 {
    void solve() {
        ll best = -1;
        int c[3] = {0, 0, 0}, l = 0;

        FOD(r, 0, n) {
            c[t[r].se]++;
            while (c[t[l].se] - 1 >= (t[l].se == 1 ? a : b) && l < r) {
                c[t[l].se]--;
                l++;
            }

            if (c[1] >= a && c[2] >= b) {
                ll len = t[r].fi - t[l].fi;
                if (best < 0 || len < best) best = len;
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

    cin >> n >> a >> b;
    t.resize(n);
    for (auto &[d, k] : t) cin >> d >> k;
    sort(all(t));

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub2::check())
        sub2::solve();
    else
        sub3::solve();

    return 0;
}
