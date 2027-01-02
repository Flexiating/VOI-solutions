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
const str NAME = "TEAMUP";

// Canh (i, p_i, w_i): moi thanh phan co dung mot chu trinh. Hai phia = do thi hai phia -> bo it
// canh nhat (theo trong so) de khong con chu trinh le. Gia dinh 0: tong min canh tren cac chu trinh
// le. Them canh (u, v, t):
//  - khac thanh phan: khong doi;
//  - cung cay treo (cung goc r tren chu trinh): chu trinh moi D roi canh voi chu trinh cu -> xu ly
//  doc lap;
//  - khac goc: do thi theta voi ba duong P1 (qua canh moi), P2, P3 (hai cung cua chu trinh);
//    chi phi = 0 neu ba do dai cung tinh chan le; hoac bo canh nho nhat cua P_i neu hai duong con
//    lai tao chu trinh chan; hoac bo hai canh tren hai duong khac nhau.
const int LG = 17;

int n, m;
int P[MAXN];
ll Wt[MAXN];
int U[MAXN], Vq[MAXN];
ll Tq[MAXN];

const ll INFLL = 4e18;

namespace solver {
    int comp[MAXN], root[MAXN], dep[MAXN], cpos[MAXN];
    bool onCyc[MAXN];
    int up[LG][MAXN];
    ll mn[LG][MAXN];
    vector<vector<int>> cyc;
    vector<ll> compCost;  // chi phi chu trinh cua thanh phan
    vector<int> cycStart;
    vector<ll> arr;
    vector<vector<ll>> sp;  // bang thua cho min tren cac chu trinh (nhan doi)

    ll rangeMin(int l, int r) {
        int k = 31 - __builtin_clz(r - l + 1);
        return min(sp[k][l], sp[k][r - (1 << k) + 1]);
    }

    ll ans0 = 0;

    void build() {
        // tim chu trinh: to mau
        vector<int> state(n + 1, 0);

        FOR(s, 1, n)
            if (!state[s]) {
                vector<int> path;
                int x = s;

                while (!state[x]) {
                    state[x] = 1;
                    path.pb(x);
                    x = P[x];
                }

                if (state[x] == 1) {  // chu trinh moi
                    vector<int> c;
                    int y = x;

                    do {
                        c.pb(y);
                        y = P[y];
                    } while (y != x);

                    int id = cyc.size();
                    cyc.pb(c);

                    FOD(j, 0, (int)c.size()) {
                        onCyc[c[j]] = true;
                        cpos[c[j]] = j;
                        comp[c[j]] = id;
                        root[c[j]] = c[j];
                        dep[c[j]] = 0;
                    }
                }

                for (int y : path) state[y] = 2;
            }

        // cay treo: BFS nguoc tu cac dinh tren chu trinh
        vector<vector<int>> ch(n + 1);

        FOR(i, 1, n)
            if (!onCyc[i]) ch[P[i]].pb(i);

        vector<int> qu;
        FOR(i, 1, n)
            if (onCyc[i]) qu.pb(i);

        FOR(i, 1, n)
            if (onCyc[i]) {
                up[0][i] = i;
                mn[0][i] = INFLL;
            }

        for (int h = 0; h < (int)qu.size(); h++) {
            int x = qu[h];
            for (int y : ch[x]) {
                comp[y] = comp[x];
                root[y] = root[x];
                dep[y] = dep[x] + 1;
                up[0][y] = x;
                mn[0][y] = Wt[y];
                qu.pb(y);
            }
        }

        FOD(k, 1, LG)
            FOR(i, 1, n) {
                up[k][i] = up[k - 1][up[k - 1][i]];
                mn[k][i] = min(mn[k - 1][i], mn[k - 1][up[k - 1][i]]);
            }

        // chu trinh: canh tu c[j] toi c[j+1] co trong so Wt[c[j]]; mang nhan doi
        for (auto &c : cyc) {
            cycStart.pb(arr.size());
            FOD(rep, 0, 2)
                for (int x : c) arr.pb(Wt[x]);

            ll mnC = INFLL;
            for (int x : c) mnC = min(mnC, Wt[x]);
            compCost.pb(c.size() % 2 ? mnC : 0);
            ans0 += compCost.back();
        }

        int A = arr.size();
        int K = 1;
        while ((1 << K) <= A) K++;
        sp.assign(K, vector<ll>(A));
        sp[0] = arr;

        FOD(k, 1, K)
            FOD(i, 0, A - (1 << k) + 1) sp[k][i] = min(sp[k - 1][i], sp[k - 1][i + (1 << (k - 1))]);
    }

    ll minUp(int x, int steps) {
        ll r = INFLL;
        FOD(k, 0, LG)
            if (steps >> k & 1) {
                r = min(r, mn[k][x]);
                x = up[k][x];
            }

        return r;
    }

    int lift(int x, int steps) {
        FOD(k, 0, LG)
            if (steps >> k & 1) x = up[k][x];

        return x;
    }

    int lca(int a, int b) {
        if (dep[a] < dep[b]) swap(a, b);
        a = lift(a, dep[a] - dep[b]);
        if (a == b) return a;

        REP(k, LG - 1, 0)
            if (up[k][a] != up[k][b]) {
                a = up[k][a];
                b = up[k][b];
            }

        return up[0][a];
    }

    ll query(int u, int v, ll t) {
        if (comp[u] != comp[v]) return ans0;
        int id = comp[u];
        ll base = ans0 - compCost[id];

        if (root[u] == root[v]) {
            int w = lca(u, v);
            ll len = dep[u] + dep[v] - 2 * dep[w] + 1;
            ll mD = min({t, minUp(u, dep[u] - dep[w]), minUp(v, dep[v] - dep[w])});

            return base + compCost[id] + (len % 2 ? mD : 0);
        }

        int a = root[u], b = root[v], Lc = cyc[id].size();
        ll l[3], mm[3];
        l[0] = dep[u] + dep[v] + 1;
        mm[0] = min({t, minUp(u, dep[u]), minUp(v, dep[v])});
        int pa = cpos[a], pb_ = cpos[b];
        int d1 = (pb_ - pa + Lc) % Lc;  // cung a -> b theo chieu p

        l[1] = d1;
        mm[1] = rangeMin(cycStart[id] + pa, cycStart[id] + pa + d1 - 1);
        l[2] = Lc - d1;
        mm[2] = rangeMin(cycStart[id] + pb_, cycStart[id] + pb_ + (Lc - d1) - 1);
        ll best = INFLL;

        if (l[0] % 2 == l[1] % 2 && l[1] % 2 == l[2] % 2) best = 0;

        FOD(i, 0, 3) {
            int j = (i + 1) % 3, k = (i + 2) % 3;
            if ((l[j] + l[k]) % 2 == 0) best = min(best, mm[i]);
        }

        vector<ll> s(mm, mm + 3);
        sort(all(s));
        best = min(best, s[0] + s[1]);

        return base + best;
    }
}

namespace sub12 {  // m = 0
    bool check() {
        return m == 0;
    }

    void solve() {
        solver::build();
        cout << solver::ans0 << endl;
    }
}

namespace sub5 {
    void solve() {
        solver::build();
        cout << solver::ans0 << endl;
        FOR(k, 1, m) cout << solver::query(U[k], Vq[k], Tq[k]) << endl;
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

    cin >> n;
    FOR(i, 1, n) cin >> P[i] >> Wt[i];
    cin >> m;
    FOR(k, 1, m) cin >> U[k] >> Vq[k] >> Tq[k];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub12::check())
        sub12::solve();
    else
        sub5::solve();

    return 0;
}
