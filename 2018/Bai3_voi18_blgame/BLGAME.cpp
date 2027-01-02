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
const str NAME = "BLGAME";

// BFS tren trang thai (o goc trai tren, kich thuoc theo hang R, theo cot C, chieu cao H) - toi da 6
// cach dat * m * n. Day: tinh tien 1 o. Lat xuong: (R, C, H) -> (H, C, R), hang dau moi = i + R;
// lat len: hang dau = i - H; tuong tu trai/phai voi C. Hop le: nam trong luoi va khong de o do
// (kiem tra bang mang cong don). So o xanh = so o thuoc hop cac mat day da toi duoc (cong hinh chu
// nhat bang mang hieu 2 chieu).
int A, B, C, m, n, k;
vector<vector<int>> red;

int redSum(int r1, int c1, int r2, int c2) {
    return red[r2][c2] - red[r1 - 1][c2] - red[r2][c1 - 1] + red[r1 - 1][c1 - 1];
}

bool ok(int i, int j, int R, int Cc) {
    return i >= 1 && j >= 1 && i + R - 1 <= m && j + Cc - 1 <= n &&
           redSum(i, j, i + R - 1, j + Cc - 1) == 0;
}

namespace sub1 {  // a = b = c = 1: BFS tren o
    bool check() {
        return A == 1 && B == 1 && C == 1;
    }

    void solve() {
        vector<vector<bool>> vis(m + 1, vector<bool>(n + 1, false));
        queue<pii> q;
        q.push({1, 1});
        vis[1][1] = true;
        int cnt = 0;
        int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};

        while (!q.empty()) {
            auto [i, j] = q.front();
            q.pop();
            cnt++;

            FOD(d, 0, 4) {
                int x = i + dx[d], y = j + dy[d];
                if (ok(x, y, 1, 1) && !vis[x][y]) {
                    vis[x][y] = true;
                    q.push({x, y});
                }
            }
        }

        cout << cnt << endl;
    }
}

namespace sub4 {
    void solve() {
        // 6 cach sap (R, C, H)
        vector<array<int, 3>> ori;
        int d3[3] = {A, B, C};
        int pm[3] = {0, 1, 2};

        do {
            ori.pb({d3[pm[0]], d3[pm[1]], d3[pm[2]]});
        } while (next_permutation(pm, pm + 3));

        auto oid = [&](int R, int Cc, int H) {
            FOD(o, 0, 6)
                if (ori[o][0] == R && ori[o][1] == Cc && ori[o][2] == H) return o;

            return -1;
        };

        vector<array<int, 4>> trans(6);  // lat xuong/len, phai/trai -> cach sap moi
        FOD(o, 0, 6) {
            auto [R, Cc, H] = ori[o];
            trans[o][0] = oid(H, Cc, R);
            trans[o][1] = oid(R, H, Cc);
        }

        auto enc = [&](int o, int i, int j) {
            return ((ll)o * (m + 1) + i) * (n + 1) + j;
        };

        vector<bool> vis((ll)6 * (m + 1) * (n + 1), false);
        vector<vector<int>> diff(m + 2, vector<int>(n + 2, 0));
        vector<ll> q;
        int o0 = oid(A, B, C);

        if (!ok(1, 1, A, B)) {
            cout << 0 << endl;
            return;
        }

        vis[enc(o0, 1, 1)] = true;
        q.pb(enc(o0, 1, 1));

        for (size_t h = 0; h < q.size(); h++) {
            ll e = q[h];
            int j = e % (n + 1);
            e /= (n + 1);
            int i = e % (m + 1);
            int o = e / (m + 1);

            auto [R, Cc, H] = ori[o];
            diff[i][j]++;
            diff[i + R][j]--;
            diff[i][j + Cc]--;
            diff[i + R][j + Cc]++;
            auto tryState = [&](int no, int ni, int nj) {
                auto [r2, c2, h2] = ori[no];
                if (!ok(ni, nj, r2, c2)) return;
                ll id = enc(no, ni, nj);

                if (!vis[id]) {
                    vis[id] = true;
                    q.pb(id);
                }
            };

            tryState(o, i + 1, j);
            tryState(o, i - 1, j);
            tryState(o, i, j + 1);
            tryState(o, i, j - 1);
            tryState(trans[o][0], i + R, j);
            tryState(trans[o][0], i - H, j);
            tryState(trans[o][1], i, j + Cc);
            tryState(trans[o][1], i, j - H);
        }

        int cnt = 0;
        FOR(i, 1, m)
            FOR(j, 1, n) {
                diff[i][j] += diff[i - 1][j] + diff[i][j - 1] - diff[i - 1][j - 1];
                cnt += diff[i][j] > 0;
            }

        cout << cnt << endl;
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

    cin >> A >> B >> C >> m >> n >> k;
    red.assign(m + 1, vector<int>(n + 1, 0));

    FOR(s, 1, k) {
        int x, y;
        cin >> x >> y;
        red[x][y] = 1;
    }

    FOR(i, 1, m)
        FOR(j, 1, n) red[i][j] += red[i - 1][j] + red[i][j - 1] - red[i - 1][j - 1];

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
