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
const str NAME = "QBCHANGE";

// Kiem tra noi duoc: BFS tren luoi mo rong them 1 vien ngoai, trang thai (o, huong, so lan re <=
// 2). Xoa cap chi lam them o trong -> khong bao gio hai cac cap khac. Nen ky tu con dung 2 o ma noi
// duoc thi xoa ngay (an toan). Ky tu con 3-4 o: re nhanh theo cap duoc chon. Nho trang thai (tap o
// con lai) va cat nhanh bang can tren.
int R, C;
vector<str> g;
int H, W;  // luoi mo rong (R + 2) x (C + 2)

bool connect(const vector<char> &full, int a, int b) {
    // full[id] = o dang co ky tu (khong di qua), id tren luoi mo rong
    static int dist[12 * 12][4];

    FOD(i, 0, H * W)
        FOD(d, 0, 4) dist[i][d] = 9;

    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    deque<pair<int, int>> q;
    int ar = a / W, ac = a % W;

    FOD(d, 0, 4) {
        int r = ar + dr[d], c = ac + dc[d];
        if (r < 0 || c < 0 || r >= H || c >= W) continue;
        int id = r * W + c;

        if (id == b) return true;
        if (full[id]) continue;
        dist[id][d] = 0;
        q.pb({id, d});
    }

    while (!q.empty()) {
        auto [id, d] = q.front();
        q.pop_front();
        int t = dist[id][d];
        int r = id / W, c = id % W;

        FOD(nd, 0, 4) {
            int nt = t + (nd != d);
            if (nt > 2) continue;
            int x = r + dr[nd], y = c + dc[nd];

            if (x < 0 || y < 0 || x >= H || y >= W) continue;
            int nid = x * W + y;
            if (nid == b) return true;
            if (full[nid] || dist[nid][nd] <= nt) continue;
            dist[nid][nd] = nt;

            if (nt == t)
                q.push_front({nid, nd});
            else
                q.pb({nid, nd});
        }
    }

    return false;
}

vector<vector<int>> cellsOf;  // theo ky tu: danh sach id
int best = 0;
set<vector<char>> seen;

void dfs(vector<char> full, int removed) {
    // ap dung buoc an toan
    bool ch = true;

    while (ch) {
        ch = false;
        for (auto &cs : cellsOf) {
            vector<int> live;
            for (int id : cs)
                if (full[id]) live.pb(id);

            if (live.size() == 2 && connect(full, live[0], live[1])) {
                full[live[0]] = full[live[1]] = 0;
                removed += 2;
                ch = true;
            }
        }
    }

    best = max(best, removed);
    int bound = removed;

    for (auto &cs : cellsOf) {
        int k = 0;
        for (int id : cs)
            if (full[id]) k++;

        bound += k / 2 * 2;
    }

    if (bound <= best) return;
    if (!seen.insert(full).second) return;

    for (auto &cs : cellsOf) {
        vector<int> live;
        for (int id : cs)
            if (full[id]) live.pb(id);

        if (live.size() < 3) continue;

        FOD(i, 0, (int)live.size())
            FOD(j, i + 1, (int)live.size())
                if (connect(full, live[i], live[j])) {
                    auto f2 = full;
                    f2[live[i]] = f2[live[j]] = 0;
                    dfs(f2, removed + 2);
                    if (best == bound) return;
                }
    }
}

namespace sub2 {  // mot loi giai chung
    void solve() {
        H = R + 2;
        W = C + 2;
        vector<char> full(H * W, 0);
        map<char, vector<int>> mp;

        FOD(i, 0, R)
            FOD(j, 0, C)
                if (g[i][j] != '.') {
                    int id = (i + 1) * W + (j + 1);
                    full[id] = 1;
                    mp[g[i][j]].pb(id);
                }

        for (auto &[ch, v] : mp) cellsOf.pb(v);
        dfs(full, 0);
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

    cin >> R >> C;
    g.resize(R);
    for (auto &s : g) cin >> s;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
