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
const str NAME = "ORGAN";

// So cach xep k ong (do cao khac nhau) co <= w vi tri giam = f(k) = tong so Euler A(k, d), d <= w.
// A(k, d) = (d + 1) A(k-1, d) + (k - d) A(k-1, d-1). So rat lon (toi ~200!) -> so lon co so 1e9.
// dp[j][i] = tong lon nhat khi chia i ong dau thanh j lo (moi lo co trong luong trong [bmin,
// bmax]). So sanh nhanh bang log10 xap xi, chi so sanh chinh xac cac ung vien sat nhau.
typedef vector<ll> Big;

const ll BS = 1e9;

Big add(const Big &a, const Big &b) {
    Big c(max(a.size(), b.size()) + 1, 0);
    FOD(i, 0, (int)c.size()) {
        ll s = c[i] + (i < (int)a.size() ? a[i] : 0) + (i < (int)b.size() ? b[i] : 0);
        c[i] = s % BS;
        if (i + 1 < (int)c.size()) c[i + 1] += s / BS;
    }

    while (c.size() > 1 && c.back() == 0) c.pop_back();
    return c;
}

Big mulS(const Big &a, ll k) {
    Big c;
    ll carry = 0;

    for (ll x : a) {
        ll s = x * k + carry;
        c.pb(s % BS);
        carry = s / BS;
    }

    while (carry) {
        c.pb(carry % BS);
        carry /= BS;
    }

    while (c.size() > 1 && c.back() == 0) c.pop_back();
    return c;
}

int cmp(const Big &a, const Big &b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;

    REP(i, (int)a.size() - 1, 0)
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;

    return 0;
}

long double lg(const Big &a) {
    long double v = 0;
    int k = a.size();
    REP(i, k - 1, max(0, k - 3)) v = v * BS + a[i];

    return log10l(max(v, (long double)1e-30)) + 9.0L * max(0, k - 3);
}

str toStr(const Big &a) {
    str s = to_string(a.back());
    REP(i, (int)a.size() - 2, 0) {
        str t = to_string(a[i]);
        s += str(9 - t.size(), '0') + t;
    }

    return s;
}

int n, s, w;
ll mw, bmin, bmax;

namespace sub3 {  // mot loi giai chung
    void solve() {
        vector<ll> h(n + 1), pre(n + 1, 0);
        FOR(i, 1, n) {
            cin >> h[i];
            pre[i] = pre[i - 1] + h[i] * mw;
        }

        // f[k]
        vector<Big> prev = {Big{1}}, f(n + 1, Big{0});  // A(0,0) = 1

        FOR(k, 1, n) {
            vector<Big> cur(k, Big{0});
            FOD(d, 0, k) {
                Big a = d < (int)prev.size() ? mulS(prev[d], d + 1) : Big{0};
                Big b = d >= 1 && d - 1 < (int)prev.size() ? mulS(prev[d - 1], k - d) : Big{0};
                cur[d] = add(a, b);
            }

            prev = cur;
            Big t{0};
            FOD(d, 0, min(k, w + 1)) t = add(t, cur[d]);
            f[k] = t;
        }

        vector<long double> lf(n + 1);
        FOR(k, 1, n) lf[k] = lg(f[k]);
        vector<vector<char>> ok(s + 1, vector<char>(n + 1, 0));
        vector<vector<Big>> dp(s + 1, vector<Big>(n + 1));
        vector<vector<long double>> ld(s + 1, vector<long double>(n + 1, -1));

        ok[0][0] = 1;
        dp[0][0] = Big{0};
        ld[0][0] = 0;

        FOR(j, 1, s)
            FOR(i, 1, n) {
                vector<int> cand;
                long double bestL = -1e300;
                vector<long double> vals;

                REP(p, i - 1, 0) {
                    ll wsum = pre[i] - pre[p];
                    if (wsum > bmax) break;
                    if (wsum < bmin || !ok[j - 1][p]) continue;

                    // log10(x + y) tu log cua x, y
                    long double a = ld[j - 1][p], b = lf[i - p];
                    long double hi = max(a, b), lo2 = min(a, b);
                    long double v = (j == 1) ? b : hi + log10l(1 + powl(10, lo2 - hi));
                    cand.pb(p);
                    vals.pb(v);
                    bestL = max(bestL, v);
                }

                if (cand.empty()) continue;
                ok[j][i] = 1;
                Big best;
                bool has = false;

                FOD(t, 0, (int)cand.size())
                    if (vals[t] >= bestL - 1e-9L) {
                        Big c = j == 1 ? f[i - cand[t]] : add(dp[j - 1][cand[t]], f[i - cand[t]]);
                        if (!has || cmp(c, best) > 0) {
                            best = c;
                            has = true;
                        }
                    }

                dp[j][i] = best;
                ld[j][i] = lg(best);
            }

        cout << (ok[s][n] ? toStr(dp[s][n]) : "0") << endl;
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

    int T;
    cin >> T;

    while (T--) {
        cin >> n >> s >> w >> mw >> bmin >> bmax;

#ifdef FORCE
        FORCE::solve();
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        sub3::solve();
    }

    return 0;
}
