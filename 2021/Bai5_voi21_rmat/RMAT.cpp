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
const str NAME = "RMAT";

// Gop hai hang khong doi tong moi cot, gop hai cot khong doi tong moi hang -> hai chieu doc lap.
// Dap so = (so hang it nhat) * (so cot it nhat); moi chieu la bai: gop hai so ke nhau bang nhau
// thanh tong. Mot doan gop duoc thanh mot so v != 0 thi moi phan tu = v / 2^t: cung dau, cung phan
// le o. nxt[k][i] = j neu doan [i, j) gop duoc thanh o_i * 2^k (o_i = phan le co dau cua a_i);
// nxt[k][i] = nxt[k-1][nxt[k-1][i]]. So 0 chi gop voi 0: ca day so 0 lien tiep gop thanh mot.
int m, n;
vector<vector<ll>> A;

int minLen1D(const vector<ll> &s) {
    int L = s.size();
    const int K = 45;
    vector<ll> odd(L);
    vector<int> ex(L);

    FOD(i, 0, L) {
        ll x = s[i];
        int e = 0;

        if (x != 0)
            while (x % 2 == 0) {
                x /= 2;
                e++;
            }

        odd[i] = x;
        ex[i] = e;
    }

    vector<vector<int>> nxt(K, vector<int>(L + 1, -1));
    FOD(i, 0, L)
        if (s[i] != 0) nxt[ex[i]][i] = i + 1;

    FOD(k, 1, K)
        FOD(i, 0, L)
            if (nxt[k][i] == -1 && nxt[k - 1][i] != -1) {
                int j = nxt[k - 1][i];
                if (j < L && odd[j] == odd[i] && nxt[k - 1][j] != -1) nxt[k][i] = nxt[k - 1][j];
            }

    vector<int> f(L + 1, INT_MAX);
    f[0] = 0;

    FOD(i, 0, L) {
        if (f[i] == INT_MAX) continue;

        if (s[i] == 0) {
            int j = i;
            while (j < L && s[j] == 0) j++;
            f[j] = min(f[j], f[i] + 1);
            continue;
        }

        FOD(k, 0, K)
            if (nxt[k][i] != -1) f[nxt[k][i]] = min(f[nxt[k][i]], f[i] + 1);
    }

    return f[L];
}

namespace sub1 {  // m = 1, n <= 10: thu moi thu tu gop (de quy co nho)
    bool check() {
        return (ll)m * n <= 10;
    }

    map<vector<ll>, int> memo;

    int best1D(vector<ll> v) {
        if (memo.count(v)) return memo[v];
        int res = v.size();

        FOD(i, 0, (int)v.size() - 1)
            if (v[i] == v[i + 1]) {
                auto w = v;
                w[i] += w[i + 1];
                w.erase(w.begin() + i + 1);
                res = min(res, best1D(w));
            }

        return memo[v] = res;
    }

    void solve() {
        vector<ll> rs(m, 0), cs(n, 0);
        FOD(i, 0, m)
            FOD(j, 0, n) {
                rs[i] += A[i][j];
                cs[j] += A[i][j];
            }

        cout << (ll)best1D(rs) * best1D(cs) << endl;
    }
}

namespace sub5 {
    void solve() {
        vector<ll> rs(m, 0), cs(n, 0);
        FOD(i, 0, m)
            FOD(j, 0, n) {
                rs[i] += A[i][j];
                cs[j] += A[i][j];
            }

        cout << (ll)minLen1D(rs) * minLen1D(cs) << endl;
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

    cin >> m >> n;
    A.assign(m, vector<ll>(n));

    FOD(i, 0, m)
        FOD(j, 0, n) cin >> A[i][j];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub5::solve();

    return 0;
}
