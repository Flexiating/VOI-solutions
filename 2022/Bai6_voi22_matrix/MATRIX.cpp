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
const str NAME = "MATRIX";

// To mau tham lam tung o la toi uu theo tu dien (luon co the hoan thanh). Ket qua: A[i][j] = (g(i)
// xor g(j)) + 1, g(1) = 0, g(i) = k neu uoc nguyen to nho nhat cua i la so nguyen to thu k. S = m *
// n + sum_bit 2^bit * (A1 * B0 + A0 * B1), A1 = so i <= m co bit do cua g(i) bang 1. cnt(p) = so i
// <= N co uoc nguyen to nho nhat p: p > sqrt(N) thi bang 1; con lai lay tu DP Lucy (dem so "tho").
const ll MOD = 1e9 + 7;

ll m, n;

namespace sub1 {  // m * n <= 10^4: to tham lam truc tiep
    bool check() {
        return m * n <= 10000;
    }

    void solve() {
        vector<vector<int>> A(m + 1, vector<int>(n + 1, 0));
        ll S = 0;

        FOR(i, 1, m)
            FOR(j, 1, n) {
                set<int> ban;
                FOR(jj, 1, j - 1)
                    if (__gcd(jj, j) == 1) ban.insert(A[i][jj]);

                FOR(ii, 1, i - 1)
                    if (__gcd(ii, i) == 1) ban.insert(A[ii][j]);

                int v = 1;
                while (ban.count(v)) v++;
                A[i][j] = v;
                S += v;
            }

        cout << S % MOD << endl;
    }
}

namespace sub4 {
    // so lan bit b bang 1 trong cac so nguyen [l, r]
    ll bitCount(ll r, int b) {
        if (r < 0) return 0;
        ll per = 1LL << (b + 1), half = 1LL << b;
        return (r + 1) / per * half + max(0LL, (r + 1) % per - half);
    }

    // tra ve so i <= N co bit b cua g(i) bang 1, voi moi b < 30
    array<ll, 30> classBits(ll N) {
        array<ll, 30> res{};  // g(1) = 0 khong gop bit nao
        if (N < 2) return res;
        ll sq = sqrtl(N);

        while (sq * sq > N) sq--;
        while ((sq + 1) * (sq + 1) <= N) sq++;
        vector<ll> vals;

        for (ll i = 1; i <= N; i = N / (N / i) + 1) vals.pb(N / i);
        int V = vals.size();
        auto idx = [&](ll v) {
            return v <= sq ? V - (int)v : (int)(N / v) - 1;
        };  // vals giam dan

        vector<ll> g(V);
        FOD(i, 0, V) g[i] = vals[i] - 1;
        ll k = 0, piPrev = 0;  // k = chi so nguyen to hien tai

        FOR(p, 2, sq) {
            if (g[idx(p)] == g[idx(p - 1)]) continue;  // p khong nguyen to
            k++;
            ll c = 1 + g[idx(N / p)] - piPrev;  // so i <= N co spf = p (N / p >= p)

            FOD(b, 0, 30)
                if (k >> b & 1) res[b] += c;

            ll p2 = p * p;
            FOD(i, 0, V) {
                if (vals[i] < p2) break;
                g[i] -= g[idx(vals[i] / p)] - piPrev;
            }

            piPrev++;
        }

        ll piN = g[0];  // pi(N)
        // cac so nguyen to lon: chi so k + 1 .. piN, moi lop dung 1 so
        FOD(b, 0, 30) res[b] += bitCount(piN, b) - bitCount(k, b);

        return res;
    }

    void solve() {
        auto A = classBits(m), B = classBits(n);
        ll S = (m % MOD) * (n % MOD) % MOD;

        FOD(b, 0, 30) {
            ll a1 = A[b] % MOD, a0 = (m - A[b]) % MOD, b1 = B[b] % MOD, b0 = (n - B[b]) % MOD;
            S = (S + (1LL << b) % MOD * ((a1 * b0 + a0 * b1) % MOD)) % MOD;
        }

        cout << S << endl;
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

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub4::solve();

    return 0;
}
