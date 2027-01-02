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
const str NAME = "RBULL";

// Hai coc ke nhau p, q nam trong hinh thoi tam c ban kinh r <=> khoang cach L1 tu c toi trung diem
// pq <= r - 0.5. Tren luoi nhan doi: BFS da nguon tu moi trung diem cap coc ke nhau -> dist; ban
// kinh xung dot R = (dist + 1) / 2, ban kinh toi da R - 1. Ket hop gioi han bien; dem coc trong
// hinh thoi bang tong tien to tren toa do xoay (u = x + y, v = x - y).
int m, n;
vector<str> g;
vector<vector<int>> rot;  // tong tien to tren (u, v)
int offV;

int rotSum(int u1, int v1, int u2, int v2) {  // u, v da cong offset, 1-index
    u1 = max(u1, 1);
    v1 = max(v1, 1);
    u2 = min(u2, m + n);
    v2 = min(v2, m + n);
    if (u1 > u2 || v1 > v2) return 0;

    return rot[u2][v2] - rot[u1 - 1][v2] - rot[u2][v1 - 1] + rot[u1 - 1][v1 - 1];
}

int diamond(int x, int y, int r) {
    int u = x + y, v = x - y + offV;
    return rotSum(u - r, v - r, u + r, v + r);
}

bool star(int x, int y) {
    return g[x - 1][y - 1] == '*';
}

namespace sub1 {  // m, n <= 100: thu tung ban kinh tang dan
    bool check() {
        return m <= 100 && n <= 100;
    }

    void solve() {
        int bs = -1, bx = 0, by = 0, br = 0;
        FOR(x, 1, m)
            FOR(y, 1, n) {
                int lim = min({x - 1, m - x, y - 1, n - y});
                FOR(r, 0, lim) {
                    bool bad = false;
                    int cnt = 0;

                    FOR(i, x - r, x + r)
                        FOR(j, y - (r - abs(i - x)), y + (r - abs(i - x))) {
                            if (star(i, j)) {
                                cnt++;
                                if (abs(i + 1 - x) + abs(j - y) <= r && star(i + 1, j)) bad = true;
                                if (abs(i - x) + abs(j + 1 - y) <= r && star(i, j + 1)) bad = true;
                            }
                        }

                    if (bad) break;

                    if (cnt > bs) {
                        bs = cnt;
                        bx = x;
                        by = y;
                        br = r;
                    }
                }
            }

        cout << bs << " " << bx << " " << by << " " << br << endl;
    }
}

namespace sub3 {
    void solve() {
        int H = 2 * m + 1, W = 2 * n + 1;
        vector<int> dist((ll)H * W, -1);
        vector<int> q;

        q.reserve((ll)H * W);
        FOR(x, 1, m)
            FOR(y, 1, n)
                if (star(x, y)) {
                    if (x < m && star(x + 1, y)) {
                        int id = (2 * x + 1) * W + 2 * y;
                        if (dist[id] < 0) {
                            dist[id] = 0;
                            q.pb(id);
                        }
                    }

                    if (y < n && star(x, y + 1)) {
                        int id = (2 * x) * W + 2 * y + 1;
                        if (dist[id] < 0) {
                            dist[id] = 0;
                            q.pb(id);
                        }
                    }
                }

        for (size_t h = 0; h < q.size(); h++) {
            int id = q[h], a = id / W, b = id % W;
            int na[4] = {a + 1, a - 1, a, a}, nb[4] = {b, b, b + 1, b - 1};

            FOD(d, 0, 4)
                if (na[d] >= 0 && na[d] < H && nb[d] >= 0 && nb[d] < W) {
                    int j = na[d] * W + nb[d];
                    if (dist[j] < 0) {
                        dist[j] = dist[id] + 1;
                        q.pb(j);
                    }
                }
        }

        int bs = -1, bx = 0, by = 0, br = 0;
        FOR(x, 1, m)
            FOR(y, 1, n) {
                int r = min({x - 1, m - x, y - 1, n - y});
                int dd = dist[(2 * x) * W + 2 * y];
                if (dd >= 0) r = min(r, (dd + 1) / 2 - 1);
                int c = diamond(x, y, r);

                if (c > bs) {
                    bs = c;
                    bx = x;
                    by = y;
                    br = r;
                }
            }

        cout << bs << " " << bx << " " << by << " " << br << endl;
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
    g.resize(m);
    FOD(i, 0, m) cin >> g[i];
    offV = n;
    rot.assign(
        m + n + 1,
        vector<int>(m + n + 1, 0));  // u = x + y in [2, m + n], v = x - y + n in [1, m + n - 1]

    FOR(x, 1, m)
        FOR(y, 1, n)
            if (star(x, y)) rot[x + y][x - y + offV]++;

    FOR(u, 1, m + n)
        FOR(v, 1, m + n) rot[u][v] += rot[u - 1][v] + rot[u][v - 1] - rot[u - 1][v - 1];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub3::solve();

    return 0;
}
