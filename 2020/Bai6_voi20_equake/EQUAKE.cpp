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
const str NAME = "EQUAKE";

// Chenh lech nho nhat: moi thanh pho co bas = P / n nguoi, dung r = P % n thanh pho co them 1
// nguoi. Voi cach chon da biet, luong qua canh (v, cha) la |tong p trong cay con - bas * sz - e_v|
// (e_v = so "them 1" trong cay con) va chi phi canh = ceil(luong / c) * d. dp[v][e] = chi phi nho
// nhat trong cay con v khi co e "them 1": cai tui tren cay O(n^2). Ke hoach: moi canh co luong khac
// 0 van chuyen dung mot lan, theo thu tu to-po cua cac canh co huong (nhan het roi moi gui).
int n;
ll cap;
ll p[3005];
vector<pair<int, ll>> adj[3005];

const ll INFLL = 4e18;

int par[3005], sz[3005];
ll pd[3005], sumP[3005];
vector<int> order_;
ll bas;
int r;
vector<vector<ll>> dp;
vector<vector<int>> choice;  // de truy vet: luu dp cua tung con theo thu tu tron

ll edgeCost(int v, int e) {
    ll f = llabs(sumP[v] - bas * sz[v] - e);
    return (f + cap - 1) / cap * pd[v];
}

void buildTree() {
    vector<int> st = {1};
    par[1] = 0;

    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order_.pb(u);

        for (auto [v, w] : adj[u])
            if (v != par[u]) {
                par[v] = u;
                pd[v] = w;
                st.pb(v);
            }
    }

    REP(i, n - 1, 0) {
        int u = order_[i];
        sz[u] = 1;
        sumP[u] = p[u];

        for (auto [v, w] : adj[u])
            if (v != par[u]) {
                sz[u] += sz[v];
                sumP[u] += sumP[v];
            }
    }
}

// sau khi co e_v cho moi dinh: in ke hoach
void printPlan(const vector<int> &ev, ll total) {
    vector<array<ll, 3>> ship;  // (tu, toi, so nguoi)
    vector<vector<int>> out(n + 1);
    vector<int> indeg(n + 1, 0);

    FOR(v, 2, n) {
        ll f = sumP[v] - bas * sz[v] - ev[v];
        if (f > 0) {
            ship.pb({v, par[v], f});
        } else if (f < 0) {
            ship.pb({par[v], v, -f});
        }
    }

    FOD(i, 0, (int)ship.size()) {
        out[ship[i][0]].pb(i);
        indeg[ship[i][1]]++;
    }

    vector<int> qu;
    FOR(v, 1, n)
        if (!indeg[v]) qu.pb(v);

    vector<int> ord;
    for (int h = 0; h < (int)qu.size(); h++) {
        int u = qu[h];
        for (int i : out[u]) {
            ord.pb(i);
            if (--indeg[ship[i][1]] == 0) qu.pb(ship[i][1]);
        }
    }

    cout << total << endl << ord.size() << endl;
    for (int i : ord) cout << ship[i][0] << " " << ship[i][1] << " " << ship[i][2] << endl;
}

namespace sub3 {
    void solve() {
        dp.assign(n + 1, {});
        REP(i, n - 1, 0) {
            int v = order_[i];
            vector<ll> cur = {0, 0};  // e = 0 hoac 1 tai chinh v (chua tinh canh len cha)

            for (auto [c, w] : adj[v])
                if (c != par[v]) {
                    vector<ll> nx(cur.size() + dp[c].size() - 1, INFLL);
                    FOD(a, 0, (int)cur.size())
                        if (cur[a] < INFLL)
                            FOD(b, 0, (int)dp[c].size())
                                if (dp[c][b] < INFLL) nx[a + b] = min(nx[a + b], cur[a] + dp[c][b]);

                    cur = nx;
                }

            if (v != 1)
                FOD(e, 0, (int)cur.size())
                    if (cur[e] < INFLL) cur[e] += edgeCost(v, e);

            dp[v] = cur;
        }

        // truy vet: lam lai tron theo thu tu, phan bo e tu tren xuong
        vector<int> ev(n + 1, 0);
        ev[1] = r;

        for (int v : order_) {
            int need = ev[v];
            // tron lai cac con, luu cac buoc
            vector<int> kids;

            for (auto [c, w] : adj[v])
                if (c != par[v]) kids.pb(c);

            vector<vector<ll>> pref;
            pref.pb({0, 0});

            for (int c : kids) {
                auto &cur = pref.back();
                vector<ll> nx(cur.size() + dp[c].size() - 1, INFLL);

                FOD(a, 0, (int)cur.size())
                    if (cur[a] < INFLL)
                        FOD(b, 0, (int)dp[c].size())
                            if (dp[c][b] < INFLL) nx[a + b] = min(nx[a + b], cur[a] + dp[c][b]);

                pref.pb(nx);
            }

            REP(t, (int)kids.size() - 1, 0) {
                int c = kids[t];
                auto &prev = pref[t];

                FOD(b, 0, (int)dp[c].size()) {
                    int a = need - b;
                    if (a < 0 || a >= (int)prev.size()) continue;

                    if (prev[a] < INFLL && dp[c][b] < INFLL &&
                        prev[a] + dp[c][b] == pref[t + 1][need]) {
                        ev[c] = b;
                        need = a;
                        break;
                    }
                }
            }
        }

        printPlan(ev, dp[1][r]);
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

    cin >> n >> cap;
    ll P = 0;

    FOR(i, 1, n) {
        cin >> p[i];
        P += p[i];
    }

    FOR(i, 1, n - 1) {
        int u, v;
        ll d;
        cin >> u >> v >> d;
        adj[u].pb({v, d});
        adj[v].pb({u, d});
    }

    bas = P / n;
    r = P % n;
    buildTree();

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub3::solve();  // mot loi giai chung cho moi sub
    return 0;
}
