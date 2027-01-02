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
const str NAME = "LIGHT";

int n, q, X, Y;
int a[N];
int L[MAXN], R[MAXN];

// Moi thao tac: chon X den xoay +1, Y den khac xoay -1 (mod 3).
// Cac den cung trang thai la nhu nhau -> trang thai = (so den 0, so den 1, so den 2).
vector<array<int, 3>> plusWays, minusWays;  // cac cach chia X (hoac Y) den vao 3 lop

void genWays(int k, vector<array<int, 3>> &w) {
    FOR(i, 0, k)
        FOR(j, 0, k - i) w.pb({i, j, k - i - j});
}

namespace sub1 {  // X = Y = 1, N <= 10, Q = 1: BFS tren toan bo 3^len trang thai
    bool check() {
        return X == 1 && Y == 1 && n <= 10 && q == 1;
    }

    int solve1(int l, int r) {
        int len = r - l + 1, tot = 1, start = 0;
        FOR(i, 1, len) tot *= 3;
        vector<int> pw(len + 1, 1);

        FOR(i, 1, len) pw[i] = pw[i - 1] * 3;
        FOR(i, 0, len - 1) start += a[l + i] * pw[i];
        vector<int> dist(tot, -1);
        queue<int> qu;

        qu.push(start);
        dist[start] = 0;

        while (!qu.empty()) {
            int u = qu.front();
            qu.pop();
            if (u == 0) return dist[u];

            FOR(i, 0, len - 1)
                FOR(j, 0, len - 1)
                    if (i != j) {
                        int di = u / pw[i] % 3, dj = u / pw[j] % 3;
                        int v = u - di * pw[i] - dj * pw[j] + (di + 1) % 3 * pw[i] +
                                (dj + 2) % 3 * pw[j];

                        if (dist[v] == -1) {
                            dist[v] = dist[u] + 1;
                            qu.push(v);
                        }
                    }
        }

        return -1;
    }

    void solve() {
        FOR(i, 1, q) cout << solve1(L[i], R[i]) << endl;
    }
}

// BFS tren bo ba (n0, n1, n2); n0 = len - n1 - n2. id = n1 * (len + 1) + n2.
// Moi buoc chuyen: can req[k] den lop k, lam n1 += d1, n2 += d2. Gop cac buoc trung nhau.
struct moveT {
    int r0, r1, r2, d1, d2;
};

vector<moveT> mvF, mvB;  // buoc thuan va buoc nguoc (doi vai X, Y)

void genMoves(vector<array<int, 3>> &P, vector<array<int, 3>> &Mi, vector<moveT> &mv) {
    set<array<int, 5>> seen;
    for (auto &p : P)
        for (auto &m : Mi) {
            int r[3], nc[3] = {0, 0, 0};
            FOD(k, 0, 3) {
                r[k] = p[k] + m[k];
                nc[k] -= r[k];
                nc[(k + 1) % 3] += p[k];
                nc[(k + 2) % 3] += m[k];
            }

            seen.insert({r[0], r[1], r[2], nc[1], nc[2]});
        }

    for (auto &x : seen) {  // bo buoc bi troi: cung (d1, d2) ma can nhieu den hon o moi lop
        bool bad = false;
        for (auto &y : seen)
            if (y != x && y[3] == x[3] && y[4] == x[4] && y[0] <= x[0] && y[1] <= x[1] &&
                y[2] <= x[2]) {
                bad = true;
                break;
            }

        if (!bad) mv.pb({x[0], x[1], x[2], x[3], x[4]});
    }
}

void bfs(int len, int s1, int s2, bool reverse, vector<short> &dist, int stop1 = -1,
         int stop2 = -1) {
    int W = len + 1;
    dist.assign(W * W, -1);
    vector<int> qu;

    qu.reserve(W * W);
    dist[s1 * W + s2] = 0;
    qu.pb(s1 * W + s2);
    auto &mv = reverse ? mvB : mvF;

    for (int h = 0; h < (int)qu.size(); h++) {
        int u = qu[h], c1 = u / W, c2 = u % W, c0 = len - c1 - c2;
        if (c1 == stop1 && c2 == stop2) return;

        for (auto &m : mv) {
            if (m.r0 > c0 || m.r1 > c1 || m.r2 > c2) continue;
            int v = (c1 + m.d1) * W + c2 + m.d2;

            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                qu.pb(v);
            }
        }
    }
}

int pre[3][N];

namespace sub23 {  // Q <= 5: BFS tu trang thai ban dau cua tung yeu cau
    bool check() {
        return q <= 5;
    }

    void solve() {
        vector<short> dist;
        FOR(i, 1, q) {
            int l = L[i], r = R[i], len = r - l + 1;
            int c1 = pre[1][r] - pre[1][l - 1], c2 = pre[2][r] - pre[2][l - 1];
            bfs(len, c1, c2, false, dist, 0, 0);
            cout << dist[0] << endl;
        }
    }
}

namespace sub4 {  // Mot BFS chung cho moi do dai: trang thai (z, n1, n2), z = min(so den tat, CAP).
    // Nhan xet (kiem bang may voi len <= 90): khi so den tat >= 7 thi them den tat khong doi dap
    // an, nen chi can nho z toi da CAP = 20. Do thi thuan: u -> (min(CAP, z + d0), n1 + d1, n2 +
    // d2). BFS nguoc tu moi (z, 0, 0) theo canh nguoc cua do thi thuan nay.
    const int CAP = 20, LIM = 666;
    vector<short> dist;

    inline int ID(int z, int c1, int c2) {
        return (z * (LIM + 1) + c1) * (LIM + 1) + c2;
    }

    void solve() {
        dist.assign((CAP + 1) * (LIM + 1) * (LIM + 1), -1);
        vector<int> qu;
        qu.reserve(dist.size());

        FOR(z, 0, CAP) {
            dist[ID(z, 0, 0)] = 0;
            qu.pb(ID(z, 0, 0));
        }

        for (int h = 0; h < (int)qu.size(); h++) {
            int v = qu[h], c2 = v % (LIM + 1), c1 = v / (LIM + 1) % (LIM + 1),
                z = v / (LIM + 1) / (LIM + 1);

            for (auto &m : mvF) {
                int p1 = c1 - m.d1, p2 = c2 - m.d2, d0 = -m.d1 - m.d2;
                if (p1 < m.r1 || p2 < m.r2 || p1 + p2 > LIM) continue;
                int lo, hi;  // cac z truoc khi di: min(CAP, pz + d0) = z

                if (z < CAP)
                    lo = hi = z - d0;
                else
                    lo = max(0, CAP - d0), hi = CAP;

                lo = max(lo, m.r0);
                hi = min(hi, CAP);

                FOR(pz, lo, hi) {
                    int u = ID(pz, p1, p2);
                    if (dist[u] == -1) {
                        dist[u] = dist[v] + 1;
                        qu.pb(u);
                    }
                }
            }
        }

        FOR(i, 1, q) {
            int l = L[i], r = R[i], len = r - l + 1;
            int c1 = pre[1][r] - pre[1][l - 1], c2 = pre[2][r] - pre[2][l - 1];
            cout << dist[ID(min(CAP, len - c1 - c2), c1, c2)] << endl;
        }
    }
}

namespace sub4cu {  // cach cu de doi chieu: BFS nguoc rieng cho moi do dai doan
    map<int, vector<short>> memo;

    void solve() {
        FOR(i, 1, q) {
            int l = L[i], r = R[i], len = r - l + 1;
            if (!memo.count(len)) bfs(len, 0, 0, true, memo[len]);
            int c1 = pre[1][r] - pre[1][l - 1], c2 = pre[2][r] - pre[2][l - 1];

            cout << memo[len][c1 * (len + 1) + c2] << endl;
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

    cin >> n >> q >> X >> Y;
    FOR(i, 1, n) {
        cin >> a[i];
        FOD(k, 0, 3) pre[k][i] = pre[k][i - 1] + (a[i] == k);
    }

    FOR(i, 1, q) cin >> L[i] >> R[i];
    genWays(X, plusWays);
    genWays(Y, minusWays);
    genMoves(plusWays, minusWays, mvF);
    genMoves(minusWays, plusWays, mvB);

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else if (sub23::check())
        sub23::solve();
    else
        sub4::solve();

    return 0;
}
