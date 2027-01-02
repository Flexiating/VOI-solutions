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
const str NAME = "QBFIREWK";

// Ma hoa = phep quay nho nhat cua mot day vong do dai L = 2n (mau ke nhau lech 1, mau 1..m) co dung
// k canh mau C. p = so quy dao (Burnside): (1/L) * tong_{d | L} phi(L/d) * Fix(d), Fix(d) = so day
// u do dai d (vong) voi u^(L/d) hop le. So thu tu cua s = p - (so quy dao ma MOI phep quay >= s)
// + 1. Dieu kien "moi phep quay >= s" kiem tra bang automaton KMP tren s: dang theo doi cac cua so
// dang bang tien to cua s; gap ky tu nho hon -> loai. Chay vong: doan trang thai dau (trang thai
// dung = trang thai cuoi, duy nhat vi he thong on dinh). So lon -> __int128.
typedef __int128 i128;
int n, m, K, Cc, L;
vector<int> s;
vector<int> pi;
vector<vector<int>> delta;  // delta[l][c] = trang thai moi, -1 = loai

str toS(i128 x) {
    if (x == 0) return "0";
    bool neg = x < 0;
    if (neg) x = -x;
    str r;

    while (x > 0) {
        r += char('0' + (int)(x % 10));
        x /= 10;
    }

    if (neg) r += '-';
    reverse(all(r));
    return r;
}

bool adj(int a, int b) {
    return abs(a - b) == 1;
}

i128 countFix(int d, bool useAuto) {
    int q = L / d;
    int needC;
    if (K % q) return 0;
    needC = K / q;  // so canh mau C trong u
    i128 total = 0;

    // trang thai: (l, mau cuoi, so mau C da dung). Khi l > 0 mau cuoi = s[l-1].
    vector<pair<int, int>> guesses;  // (l0, lc0)

    if (useAuto) {
        FOD(l, 1, L) guesses.pb({l, s[l - 1]});
    }

    FOR(c, 1, m) guesses.pb({0, c});

    for (auto [l0, lc0] : guesses) {
        map<array<int, 3>, i128> cur;
        cur[{l0, lc0, 0}] = 1;

        FOR(step, 1, d) {
            map<array<int, 3>, i128> nx;
            for (auto &[st, ways] : cur) {
                int l = st[0], lc = st[1], cc = st[2];
                for (int c : {lc - 1, lc + 1}) {
                    if (c < 1 || c > m) continue;
                    int ncc = cc + (c == Cc);
                    if (ncc > needC) continue;
                    int nl = 0;

                    if (useAuto) {
                        nl = delta[l][c];
                        if (nl < 0) continue;
                    }

                    nx[{nl, c, ncc}] += ways;
                }
            }

            cur.swap(nx);
        }

        auto it = cur.find({l0, lc0, needC});
        if (it != cur.end()) total += it->se;
    }

    return total;
}

namespace sub2 {  // mot loi giai chung
    void solve() {
        L = 2 * n;
        s.resize(L);
        for (auto &x : s) cin >> x;
        pi.assign(L + 1, 0);

        FOR(i, 1, L - 1) {
            int j = pi[i];
            while (j > 0 && s[i] != s[j]) j = pi[j];
            if (s[i] == s[j]) j++;
            pi[i + 1] = j;
        }

        delta.assign(L + 1, vector<int>(m + 2, -1));
        FOD(l, 0, L)
            FOR(c, 1, m) {
                bool rej = false;
                int best = 0;

                for (int b = l;; b = pi[b]) {
                    if (c < s[b]) rej = true;
                    if (c == s[b]) best = max(best, b + 1);
                    if (b == 0) break;
                }

                if (rej) continue;
                if (best == L) best = pi[L];
                delta[l][c] = best;
            }

        auto phi = [](int x) {
            int r = x;
            for (int p = 2; p * p <= x; p++)
                if (x % p == 0) {
                    while (x % p == 0) x /= p;
                    r -= r / p;
                }

            if (x > 1) r -= r / x;
            return r;
        };

        i128 A = 0, B = 0;
        FOR(d, 1, L)
            if (L % d == 0) {
                A += (i128)phi(L / d) * countFix(d, false);
                B += (i128)phi(L / d) * countFix(d, true);
            }

        A /= L;
        B /= L;
        cout << toS(A) << endl << toS(A - B + 1) << endl;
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

    cin >> n >> m >> K >> Cc;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
