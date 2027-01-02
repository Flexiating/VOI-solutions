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
const str NAME = "PNUM";

// W(X) = so cap (i < j) cua day xor tien to p_0 = 0, p_1, ..., p_N co p_i = p_j (neu X hop le).
// Digit DP: tien to chat la mot day chu so cu the (biet chinh xac dem c[v] va W0);
// phan sau tu do lay tu bang T[r][l] (r chu so, chu so dung truoc la l, xor bat dau = 0) luu cac
// moment: n, A[v] = sum a_v, S = sum W, D[v][u] = sum a_v a_u, E[v] = sum a_v W, S2 = sum W^2 (a_v
// = so vi tri cua phan sau co xor tuong doi = v, W = so cap ben trong phan sau).
const ll MOD = 1e9 + 7;

typedef unsigned long long ull;
int K, TC;

struct stat {
    ll n, S, S2, A[16], E[16], D[16][16];
};

const int MAXL = 1002;

stat Tb[MAXL][10];

bool okPair(int a, int b) {
    return (a + b) % 5 != 0;
}

stat prepend(int e, const stat &s) {  // them chu so e vao dau
    stat r;
    r.n = s.n;
    FOD(v, 0, 16) r.A[v] = (s.A[v ^ e] + (v == e ? s.n : 0)) % MOD;
    r.S = (s.S + s.A[0]) % MOD;

    FOD(v, 0, 16)
        FOD(u, 0, 16) {
            ll x = s.D[v ^ e][u ^ e];
            if (v == e) x += s.A[u ^ e];
            if (u == e) x += s.A[v ^ e];
            if (v == e && u == e) x += s.n;
            r.D[v][u] = x % MOD;
        }

    FOD(v, 0, 16) r.E[v] = (s.E[v ^ e] + s.D[v ^ e][0] + (v == e ? s.S + s.A[0] : 0)) % MOD;
    r.S2 = (s.S2 + 2 * s.E[0] + s.D[0][0]) % MOD;
    return r;
}

void addTo(stat &a, const stat &b) {
    a.n = (a.n + b.n) % MOD;
    a.S = (a.S + b.S) % MOD;
    a.S2 = (a.S2 + b.S2) % MOD;

    FOD(v, 0, 16) {
        a.A[v] = (a.A[v] + b.A[v]) % MOD;
        a.E[v] = (a.E[v] + b.E[v]) % MOD;
        FOD(u, 0, 16) a.D[v][u] = (a.D[v][u] + b.D[v][u]) % MOD;
    }
}

// tong W^K cua moi so = tien to (dem c, W0, xor x) + phan sau trong bang s
ll combine(const ll c[16], ll W0, int x, const stat &s) {
    W0 %= MOD;
    ull Y = 0;

    FOD(v, 0, 16)
        if (c[v]) Y += (ull)c[v] * s.A[v ^ x];

    ll sumY = Y % MOD;
    if (K == 1) return (s.n * W0 + sumY + s.S) % MOD;
    ull YY = 0;

    FOD(v, 0, 16)
        if (c[v]) {
            ull t = 0;
            FOD(u, 0, 16)
                if (c[u]) t += (ull)c[u] * s.D[v ^ x][u ^ x];

            YY += (t % MOD) * c[v];
        }

    ull YW = 0;
    FOD(v, 0, 16)
        if (c[v]) YW += (ull)c[v] * s.E[v ^ x];

    ll res = s.n * W0 % MOD * W0 % MOD + YY % MOD + s.S2 + 2 * W0 % MOD * sumY % MOD +
             2 * W0 % MOD * s.S % MOD + 2 * (YW % MOD);

    return res % MOD;
}

ll Short[MAXL];  // Short[m] = tong cua moi so co dung m chu so

ll powK(ll w) {
    w %= MOD;
    return K == 1 ? w : w * w % MOD;
}

ll Wdirect(const str &s) {  // W cua mot so cu the
    ll cnt[16] = {0};
    cnt[0] = 1;
    ll w = 0;
    int x = 0;

    FOD(i, 0, (int)s.size()) {
        int d = s[i] - '0';
        if (i && !okPair(s[i - 1] - '0', d)) return 0;
        x ^= d;
        w += cnt[x];
        cnt[x]++;
    }

    return w;
}

ll F(const str &H) {  // tong W(X)^K voi 1 <= X <= H
    int n = H.size();
    ll res = Short[n - 1];
    ll c[16] = {0};

    c[0] = 1;
    ll W0 = 0;
    int x = 0, prev = -1;

    FOD(i, 0, n) {
        int h = H[i] - '0';
        FOD(d, (i == 0 ? 1 : 0), h) {
            if (prev != -1 && !okPair(prev, d)) continue;
            int nx = x ^ d;
            ll nc[16];

            FOD(v, 0, 16) nc[v] = c[v];
            ll nW = W0 + c[nx];
            nc[nx]++;
            res = (res + combine(nc, nW, nx, Tb[n - 1 - i][d])) % MOD;
        }

        if (prev != -1 && !okPair(prev, h)) return res;
        x ^= h;
        W0 += c[x];
        c[x]++;
        prev = h;
    }

    return (res + powK(W0)) % MOD;
}

namespace sub1 {  // H <= 10^6: tinh thang
    bool check(const str &L, const str &H) {
        return H.size() <= 7;
    }

    ll solve(const str &L, const str &H) {
        ll res = 0;
        for (ll x = stoll(L), h = stoll(H); x <= h; x++) res += powK(Wdirect(to_string(x)));
        return res % MOD;
    }
}

namespace sub7 {
    ll solve(const str &L, const str &H) {
        return ((F(H) - F(L) + powK(Wdirect(L))) % MOD + MOD) % MOD;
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

    cin >> K >> TC;
    FOD(l, 0, 10) {
        memset(&Tb[0][l], 0, sizeof(stat));
        Tb[0][l].n = 1;
    }

    FOD(r, 1, MAXL)
        FOD(l, 0, 10) {
            memset(&Tb[r][l], 0, sizeof(stat));
            FOD(e, 0, 10)
                if (okPair(l, e)) addTo(Tb[r][l], prepend(e, Tb[r - 1][e]));
        }

    Short[0] = 0;
    FOD(m, 1, MAXL) {
        Short[m] = Short[m - 1];
        FOR(d, 1, 9) {
            ll c[16] = {0};
            c[0] = 1;
            c[d]++;
            Short[m] = (Short[m] + combine(c, 0, d, Tb[m - 1][d])) % MOD;
        }
    }

    while (TC--) {
        str L, H;
        cin >> L >> H;

#ifdef FORCE
        cout << FORCE::solve(L, H) << endl;
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        if (sub1::check(L, H))
            cout << sub1::solve(L, H) << endl;
        else
            cout << sub7::solve(L, H) << endl;
    }

    return 0;
}
