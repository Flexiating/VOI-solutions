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
const str NAME = "BONUS13";

// Theo dinh nghia de bai, quan co khong chan nhau (khong che "tat ca" o cung hang/cot/cheo).
// Mat na 64 bit o bi khong che cho tung (quan, o). Thu moi 4 o trong khac nhau; tong gia tri cua
// hop mat na tinh bang 4 bang tra cuu 16 bit -> ~1.7e7 lan thu.
typedef unsigned long long ull;
int K;
ll val[64];
bool bonus[64];
ull att[4][64];  // 0 Hau, 1 Xe, 2 Tuong, 3 Ma

void build() {
    FOD(c, 0, 64) {
        int r = c / 8, q = c % 8;
        FOD(d, 0, 64) {
            if (d == c) continue;
            int r2 = d / 8, q2 = d % 8;
            int dr = abs(r - r2), dq = abs(q - q2);
            bool line = r == r2 || q == q2, diag = dr == dq,
                 knight = (dr == 1 && dq == 2) || (dr == 2 && dq == 1);

            if (line || diag) att[0][c] |= MASK(d);
            if (line) att[1][c] |= MASK(d);
            if (diag) att[2][c] |= MASK(d);
            if (knight) att[3][c] |= MASK(d);
        }
    }
}

namespace sub1 {  // mot loi giai chung
    vector<ll> tb[4];

    inline ll sumOf(ull x) {
        return tb[0][x & 65535] + tb[1][x >> 16 & 65535] + tb[2][x >> 32 & 65535] + tb[3][x >> 48];
    }

    void solve() {
        FOD(t, 0, 4) {
            tb[t].assign(65536, 0);
            FOD(x, 1, 65536) {
                int b = __builtin_ctz(x);
                tb[t][x] = tb[t][x & (x - 1)] + val[16 * t + b];
            }
        }

        vector<int> fr;
        FOD(c, 0, 64)
            if (!bonus[c]) fr.pb(c);

        ll best = 0;
        for (int a : fr)
            for (int b : fr)
                if (b != a) {
                    ull ab = att[0][a] | att[1][b];
                    for (int c : fr)
                        if (c != a && c != b) {
                            ull abc = ab | att[2][c];
                            for (int d : fr)
                                if (d != a && d != b && d != c) {
                                    ll s = sumOf(abc | att[3][d]);
                                    if (s > best) best = s;
                                }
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

    cin >> K;
    FOR(i, 1, K) {
        int u, v;
        ll c;
        cin >> u >> v >> c;
        int id = (u - 1) * 8 + (v - 1);

        val[id] += c;
        bonus[id] = true;
    }

    build();

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub1::solve();
    return 0;
}
