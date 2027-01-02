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
const str NAME = "BGAME";

// Canh e nam tren mot chu trinh trong do thi cac canh co trong so >= x <=> co duong di Euler dong
// chua e voi min >= x. Dap an = max_e (w(e) + best(e)), best(e) = x lon nhat nhu tren. Dung rung
// khung LON nhat: voi canh ngoai cay f, duong di tren cay giua hai dau cua f gom cac canh >= w(f)
// -> chu trinh co min = w(f). Dap an = max tren canh ngoai cay f cua w(f) + (canh lon nhat tren
// duong di cay giua hai dau f). Khong co canh ngoai cay -> 0.
int n, m;

struct Edge {
    int u, v;
    ll w;
};

vector<Edge> E;
vector<int> dsu;

int findp(int x) {
    while (dsu[x] != x) {
        dsu[x] = dsu[dsu[x]];
        x = dsu[x];
    }

    return x;
}

vector<vector<pair<int, ll>>> tr;
vector<int> nonTree;

void buildForest() {
    vector<int> ord(m);
    iota(all(ord), 0);
    sort(all(ord), [&](int a, int b) { return E[a].w > E[b].w; });
    dsu.resize(n + 1);
    iota(all(dsu), 0);
    tr.assign(n + 1, {});

    for (int i : ord) {
        int a = findp(E[i].u), b = findp(E[i].v);
        if (a == b)
            nonTree.pb(i);
        else {
            dsu[a] = b;
            tr[E[i].u].pb({E[i].v, E[i].w});
            tr[E[i].v].pb({E[i].u, E[i].w});
        }
    }
}

namespace sub2 {  // n, m <= 5000: di duong tren cay truc tiep
    bool check() {
        return n <= 5000 && m <= 5000;
    }

    void solve() {
        ll best = 0;
        for (int f : nonTree) {
            // BFS tu u tim duong den v, lay max
            vector<ll> mx(n + 1, -1);
            vector<bool> vis(n + 1, false);
            queue<int> q;

            q.push(E[f].u);
            vis[E[f].u] = true;
            mx[E[f].u] = 0;

            while (!q.empty()) {
                int x = q.front();
                q.pop();

                for (auto [y, w] : tr[x])
                    if (!vis[y]) {
                        vis[y] = true;
                        mx[y] = max(mx[x], w);
                        q.push(y);
                    }
            }

            best = max(best, E[f].w + mx[E[f].v]);
        }

        cout << best << endl;
    }
}

namespace sub3 {
    void solve() {
        vector<array<int, 18>> up(n + 1);
        vector<array<ll, 18>> mx(n + 1);
        vector<int> dep(n + 1, -1);

        FOR(s, 1, n)
            if (dep[s] < 0) {
                dep[s] = 0;
                up[s].fill(s);
                mx[s].fill(0);
                vector<int> st = {s};

                while (!st.empty()) {
                    int x = st.back();
                    st.pop_back();

                    for (auto [y, w] : tr[x])
                        if (dep[y] < 0) {
                            dep[y] = dep[x] + 1;
                            up[y][0] = x;
                            mx[y][0] = w;

                            FOD(j, 1, 18) {
                                up[y][j] = up[up[y][j - 1]][j - 1];
                                mx[y][j] = max(mx[y][j - 1], mx[up[y][j - 1]][j - 1]);
                            }

                            st.pb(y);
                        }
                }
            }

        auto pathMax = [&](int a, int b) {
            ll r = 0;
            if (dep[a] < dep[b]) swap(a, b);

            REP(j, 17, 0)
                if (dep[a] - (1 << j) >= dep[b]) {
                    r = max(r, mx[a][j]);
                    a = up[a][j];
                }

            if (a == b) return r;

            REP(j, 17, 0)
                if (up[a][j] != up[b][j]) {
                    r = max({r, mx[a][j], mx[b][j]});
                    a = up[a][j];
                    b = up[b][j];
                }

            return max({r, mx[a][0], mx[b][0]});
        };

        ll best = 0;
        for (int f : nonTree) best = max(best, E[f].w + pathMax(E[f].u, E[f].v));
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

    cin >> n >> m;
    E.resize(m);
    FOD(i, 0, m) cin >> E[i].u >> E[i].v >> E[i].w;
    buildForest();

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub2::check())
        sub2::solve();
    else
        sub3::solve();

    return 0;
}
