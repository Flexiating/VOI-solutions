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
const str NAME = "ROBOT";

// DP "cam" (plug DP) tung o tren luoi 3 hang. Bien gom 4 canh: 3 canh ngang (moi hang) + 1 canh doc
// phia tren o dang xet. Moi canh: 0 = trong; 1..4 = dau mo cua mot doan da noi voi S/T (S0, S1, T0,
// T1: loai dau mut + so o '*' da dung); 5..8 = mot dau cua doan chua co dau mut (2 dau mo cung tren
// bien): 5 + 2 * so_sao + chi_so_cap (0/1). Gia tri DP = so duong da hoan thanh lon nhat.
int n;
str g[3];

const int NS = 9 * 9 * 9 * 9;

inline bool single(int x) {
    return x >= 1 && x <= 4;
}

inline bool pairp(int x) {
    return x >= 5;
}

inline int stOf(int x) {
    return single(x) ? (x - 1) & 1 : ((x - 5) >> 1);
}

inline int tyOf(int x) {
    return (x - 1) >> 1;
}  // 0 = S, 1 = T (chi cho single)

inline int mkSingle(int ty, int st) {
    return 1 + ty * 2 + st;
}

inline int mkPair(int st, int id) {
    return 5 + st * 2 + id;
}

int enc(array<int, 4> a) {  // chuan hoa chi so cap
    int mp[2] = {-1, -1}, nx = 0;
    FOD(i, 0, 4)
        if (pairp(a[i])) {
            int id = (a[i] - 5) & 1;
            if (mp[id] < 0) mp[id] = nx++;
            a[i] = mkPair(stOf(a[i]), mp[id]);
        }

    return ((a[0] * 9 + a[1]) * 9 + a[2]) * 9 + a[3];
}

array<int, 4> dec(int c) {
    array<int, 4> a;
    REP(i, 3, 0) {
        a[i] = c % 9;
        c /= 9;
    }

    return a;
}

namespace sub1 {  // chi hang 1, khong co o '*': ghep tham lam cac cap S/T ke nhau trong moi doan
                  // khong co '#'

    bool check() {
        FOD(r, 1, 3)
            FOD(c, 0, n)
                if (g[r][c] != '#') return false;

        FOD(c, 0, n)
            if (g[0][c] == '*') return false;

        return true;
    }

    void solve() {
        int ans = 0;
        char last = 0;

        FOD(c, 0, n) {
            char ch = g[0][c];
            if (ch == '#') {
                last = 0;
                continue;
            }

            if (ch == 'S' || ch == 'T') {
                if (last && last != ch) {
                    ans++;
                    last = 0;
                } else
                    last = ch;
            }
        }

        cout << ans << endl;
    }
}

namespace sub4 {
    int dp[NS], nd[NS];

    void solve() {
        fill(dp, dp + NS, -1);
        dp[0] = 0;
        vector<int> cur = {0}, nxt;

        FOD(c, 0, n)
            FOD(r, 0, 3) {
                char ch = g[r][c];
                nxt.clear();
                auto push = [&](array<int, 4> a, int val) {
                    if (c == n - 1 && a[r]) return;  // khong ra ngoai bien phai
                    if (r == 2 && a[3]) return;      // khong ra ngoai bien duoi
                    int e = enc(a);

                    if (nd[e] < 0) nxt.pb(e);
                    nd[e] = max(nd[e], val);
                };

                for (int s : cur) {
                    int val = dp[s];
                    auto a = dec(s);
                    int L = a[r], U = a[3];
                    auto out = [&](int Rv, int Dv, array<int, 4> b, int v) {
                        b[r] = Rv;
                        b[3] = Dv;
                        push(b, v);
                    };

                    if (ch == '#') {
                        if (!L && !U) out(0, 0, a, val);
                        continue;
                    }

                    if (!L && !U) out(0, 0, a, val);  // o khong dung

                    if (ch == 'S' || ch == 'T') {
                        int ty = ch == 'T';
                        if (!L && !U) {
                            out(mkSingle(ty, 0), 0, a, val);
                            out(0, mkSingle(ty, 0), a, val);
                            continue;
                        }

                        if (L && U) continue;
                        int in = L ? L : U;
                        auto b = a;

                        b[r] = 0;
                        b[3] = 0;

                        if (single(in)) {
                            if (tyOf(in) != ty) out(0, 0, b, val + 1);
                        } else {
                            int j = -1;
                            FOD(i, 0, 4)
                                if (b[i] == in) j = i;  // dau kia cua cap

                            if (j >= 0) {
                                b[j] = mkSingle(ty, stOf(in));
                                out(0, 0, b, val);
                            }
                        }

                        continue;
                    }

                    int star = ch == '*';
                    auto addStar =
                        [&](array<int, 4> &b,
                            int x) -> int {  // cong sao vao thanh phan cua x, tra ve ma moi hoac -1
                        if (!star) return x;
                        if (stOf(x) + 1 > 1) return -1;
                        if (single(x)) return x + 1;
                        int y = x + 2;

                        FOD(i, 0, 4)
                            if (b[i] == x) b[i] = y;

                        return y;
                    };

                    if (!L && !U) {
                        int used = 0;
                        FOD(i, 0, 4)
                            if (pairp(a[i])) used |= MASK((a[i] - 5) & 1);

                        int id = (used & 1) ? 1 : 0;
                        out(mkPair(star, id), mkPair(star, id), a, val);
                        continue;
                    }  // mo doan moi voi chi so cap chua dung

                    if (L && U) {
                        auto b = a;
                        b[r] = 0;
                        b[3] = 0;
                        if (pairp(L) && L == U) continue;  // tao chu trinh
                        int st = stOf(L) + stOf(U) + star;

                        if (st > 1) continue;

                        if (single(L) && single(U)) {
                            if (tyOf(L) != tyOf(U)) out(0, 0, b, val + 1);
                            continue;
                        }

                        if (single(L) || single(U)) {
                            int sg = single(L) ? L : U, pr = single(L) ? U : L;
                            FOD(i, 0, 4)
                                if (b[i] == pr) b[i] = mkSingle(tyOf(sg), st);

                            out(0, 0, b, val);
                            continue;
                        }

                        // hai cap khac nhau -> hai dau con lai thanh mot cap
                        FOD(i, 0, 4)
                            if (b[i] == L || b[i] == U) b[i] = mkPair(st, (L - 5) & 1);

                        out(0, 0, b, val);
                        continue;
                    }

                    int in = L ? L : U;
                    auto b = a;
                    b[r] = 0;
                    b[3] = 0;

                    // dat lai dau vao vao bien de cong sao cho ca cap
                    b[r] = in;
                    int x = addStar(b, in);

                    if (x < 0) continue;
                    b[r] = 0;
                    out(x, 0, b, val);
                    out(0, x, b, val);
                }

                for (int s : cur) dp[s] = -1;

                for (int s : nxt) {
                    dp[s] = nd[s];
                    nd[s] = -1;
                }

                swap(cur, nxt);
            }

        cout << max(0, dp[0]) << endl;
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

    cin >> n >> g[0] >> g[1] >> g[2];
    fill(sub4::nd, sub4::nd + NS, -1);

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
