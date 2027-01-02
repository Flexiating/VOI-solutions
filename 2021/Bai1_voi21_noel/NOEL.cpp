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
const str NAME = "NOEL";

// Co dinh diem cat p (i_m <= p < i_{m+1}): can day con chung dai nhat giua c[1..p] va c[p+1..2n],
// hai phan tu "khop" khi |a - b| <= d. Hoan vi nen moi gia tri chi khop <= 2d + 1 vi tri.
// LCS thua: duyet phan dau theo thu tu, voi moi vi tri khop o phan sau (giam dan) cap nhat mang
// kieu LIS.
int n, d, N2;
int c[2005], pos[2005];

int lcsSplit(int p) {
    // tails[len] = vi tri nho nhat o phan sau ket thuc mot day chung do dai len
    vector<int> tails;

    FOR(i, 1, p) {
        int v = c[i];
        // cac vi tri khop o phan sau, xet giam dan de moi i chi dung mot lan
        int cand[11], k = 0;

        FOR(w, max(1, v - d), min(N2, v + d))
            if (pos[w] > p) cand[k++] = pos[w];

        sort(cand, cand + k, greater<int>());
        FOD(t, 0, k) {
            int j = cand[t];
            int idx = lower_bound(all(tails), j) - tails.begin();

            if (idx == (int)tails.size())
                tails.pb(j);
            else
                tails[idx] = j;
        }
    }

    return tails.size();
}

namespace sub2 {  // n <= 100: LCS O(n^2) cho moi diem cat
    bool check() {
        return n <= 100;
    }

    void solve() {
        int best = 0;
        FOR(p, 1, N2 - 1) {
            vector<vector<int>> f(p + 1, vector<int>(N2 - p + 1, 0));
            FOR(i, 1, p)
                FOR(j, 1, N2 - p) {
                    f[i][j] = max(f[i - 1][j], f[i][j - 1]);
                    if (abs(c[i] - c[p + j]) <= d) f[i][j] = max(f[i][j], f[i - 1][j - 1] + 1);
                }

            best = max(best, f[p][N2 - p]);
        }

        cout << best << endl;
    }
}

namespace sub3 {
    void solve() {
        int best = 0;
        FOR(p, 1, N2 - 1) best = max(best, lcsSplit(p));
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

    cin >> n >> d;
    N2 = 2 * n;

    FOR(i, 1, N2) {
        cin >> c[i];
        pos[c[i]] = i;
    }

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
