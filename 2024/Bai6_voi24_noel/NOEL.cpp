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

// f(i) = so cach chia hau to bat dau tu i (trong [L, R]); thu tu tu dien nguoc = doan dau dai hon
// dung truoc. Vi C_i != C_{i+1} nen f(i) >= f(i+1) + f(i+2): f tang it nhat nhu Fibonacci, f(i) >
// 10^17 khi i < R - 100.
// => Ngoai vung 100 vi tri cuoi, ca hai day deu chon doan dai nhat (nhay nhi phan dem so buoc);
//    trong vung cuoi tinh f chinh xac bang __int128, moi buoc chat nhi phan tren tong hau to.
typedef __int128 i128;
int m, q;
int c[MAXN * 2], reach_[MAXN * 2];

const int LG = 18, W = 100;

int up[LG][MAXN * 2 + 2];

namespace sub1 {  // M <= 12: liet ke het
    bool check() {
        return m <= 12;
    }

    ll solve(int L, int R, ll X, ll Y) {
        vector<vector<int>> all_;
        vector<int> cur;
        function<void(int)> go = [&](int i) {
            if (i > R) {
                all_.pb(cur);
                return;
            }

            for (int j = min(reach_[i], R); j >= i; j--) {
                cur.pb(j - i + 1);
                go(j + 1);
                cur.pop_back();
            }
        };

        go(L);  // sinh theo dung thu tu tu dien nguoc
        auto &a = all_[X - 1], &b = all_[Y - 1];
        int k = 0;

        while (k < (int)a.size() && k < (int)b.size() && a[k] == b[k]) k++;
        return k;
    }
}

namespace sub5 {
    i128 SS[W + 5];  // SS[t - Z] = sum f(u), u = t..R+1
    int L, R, Z;

    i128 S(int t) {
        return SS[t - Z];
    }

    void build() {
        Z = max(L, R - W);
        SS[R + 2 - Z] = 0;
        SS[R + 1 - Z] = 1;

        REP(i, R, Z) {
            int nx = min(reach_[i], R) + 1;
            i128 f = S(i + 1) - S(nx + 1);
            SS[i - Z] = f + S(i + 1);
        }
    }

    pair<int, ll> step(
        int i, ll X) {  // chon doan tiep theo (vi tri bat dau j) cho day thu X cua hau to tu i
        int nx = min(reach_[i], R) + 1;
        int lo = max(i + 1, Z);

        i128 base = S(nx + 1);
        if (S(lo) - base < X) {  // cac lua chon trong vung khong du -> lay Z - 1 (f rat lon)
            return {Z - 1, (ll)(X - (S(lo) - base))};
        }

        // j lon nhat trong [lo, nx] voi S(j) - base >= X
        int l = lo, r = nx, j = lo;

        while (l <= r) {
            int mid = (l + r) >> 1;
            if (S(mid) - base >= X) {
                j = mid;
                l = mid + 1;
            } else
                r = mid - 1;
        }

        return {j, (ll)(X - (S(j + 1) - base))};
    }

    ll solve(int L_, int R_, ll X, ll Y) {
        L = L_;
        R = R_;
        build();
        int pos = L;
        ll common = 0;

        while (pos != R + 1) {
            if (pos < Z && reach_[pos] + 1 < Z) {  // nhay theo doan dai nhat
                REP(k, LG - 1, 0)
                    if (up[k][pos] < Z) {
                        pos = up[k][pos];
                        common += 1LL << k;
                    }

                if (pos < Z && reach_[pos] + 1 < Z) {
                    pos = reach_[pos] + 1;
                    common++;
                }

                continue;
            }

            auto [jx, x2] = step(pos, X);
            auto [jy, y2] = step(pos, Y);
            if (jx != jy) break;
            common++;
            pos = jx;
            X = x2;
            Y = y2;
        }

        return common;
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

    cin >> m >> q;
    FOR(i, 1, m) cin >> c[i];
    {  // reach_[i] = j lon nhat de C[i..j] doi mot khac nhau (hai con tro)
        vector<int> cnt(m + 1, 0);
        int j = 0;

        FOR(i, 1, m) {
            while (j + 1 <= m && cnt[c[j + 1]] == 0) {
                j++;
                cnt[c[j]]++;
            }

            reach_[i] = j;
            cnt[c[i]]--;
        }
    }

    FOR(i, 1, m) up[0][i] = reach_[i] + 1;
    up[0][m + 1] = m + 1;

    FOD(k, 1, LG)
        FOR(i, 1, m + 1) up[k][i] = up[k - 1][up[k - 1][i]];

    FOR(t, 1, q) {
        int L, R;
        ll X, Y;
        cin >> L >> R >> X >> Y;

#ifdef FORCE
        cout << FORCE::solve(L, R, X, Y) << endl;
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        if (sub1::check())
            cout << sub1::solve(L, R, X, Y) << endl;
        else
            cout << sub5::solve(L, R, X, Y) << endl;
    }

    return 0;
}
