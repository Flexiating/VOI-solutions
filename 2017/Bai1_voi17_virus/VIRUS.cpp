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
const str NAME = "VIRUS";

// Doan [p, p + L - 1] so voi [p + L, p + 2L - 1]: so vi tri khac = so j trong cua so do dai L co
// T[j] != T[j + L]. Voi moi do lech L: cong don mang khac nhau, lay cua so do dai L co tong nho
// nhat -> mn[L]. Truy van k: L lon nhat co mn[L] <= k. O(m^2).
str t;
int m, q;
vector<int> ks;

namespace sub1 {  // m <= 300: thu moi doan
    bool check() {
        return m <= 300;
    }

    void solve() {
        for (int k : ks) {
            int best = 0;
            FOR(L, 1, m / 2)
                FOD(p, 0, m - 2 * L + 1) {
                    int c = 0;
                    FOD(j, 0, L) c += t[p + j] != t[p + L + j];
                    if (c <= k) best = max(best, L);
                }

            cout << best << endl;
        }
    }
}

namespace sub3 {
    void solve() {
        vector<int> mn(m / 2 + 1, INF), pre(m + 1);
        FOR(L, 1, m / 2) {
            pre[0] = 0;
            FOD(j, 0, m - L) pre[j + 1] = pre[j] + (t[j] != t[j + L]);
            FOD(p, 0, m - 2 * L + 1) mn[L] = min(mn[L], pre[p + L] - pre[p]);
        }

        for (int k : ks) {
            int best = 0;
            FOR(L, 1, m / 2)
                if (mn[L] <= k) best = L;

            cout << best << endl;
        }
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

    cin >> q >> t;
    m = t.size();
    ks.resize(q);
    FOD(i, 0, q) cin >> ks[i];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub3::solve();

    return 0;
}
