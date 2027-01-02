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
const str NAME = "BUILDING";

// Hai toa nha lien ke <=> canh phai cua mot cai trung canh trai cai kia (cung x) va doan y giao
// nhau (ke ca mot diem), hoac canh tren trung canh duoi (cung y) va doan x giao nhau. Tren moi
// duong, cac doan cung loai roi nhau -> hai con tro. Lo di doc dao = cau. Voi cau (cha u, con v)
// trong cay DFS: d_v = sz[v], d_u = (kich thuoc thanh phan) - sz[v].
int n;
ll X1[MAXN], Y1[MAXN], X2[MAXN], Y2[MAXN];  // [X1, X2] x [Y1, Y2]
vector<pii> edges;

void addPairs(map<ll, vector<int>> &lowSide, map<ll, vector<int>> &highSide, bool vertical) {
    // lowSide[c]: cac hinh co canh "duoi/trai" tai c; highSide[c]: canh "tren/phai" tai c
    for (auto &[c, A] : highSide) {
        auto it = lowSide.find(c);
        if (it == lowSide.end()) continue;
        auto &B = it->se;
        auto lo = [&](int i) {
            return vertical ? Y1[i] : X1[i];
        };

        auto hi = [&](int i) {
            return vertical ? Y2[i] : X2[i];
        };

        sort(all(A), [&](int a, int b) { return lo(a) < lo(b); });
        sort(all(B), [&](int a, int b) { return lo(a) < lo(b); });

        // cac doan trong B roi nhau (chi co the cham dau mut) nen hi cung tang theo lo
        for (int a : A) {
            int j = lower_bound(all(B), a, [&](int b, int x) { return hi(b) < lo(x); }) - B.begin();
            for (; j < (int)B.size() && lo(B[j]) <= hi(a); j++)
                edges.pb({min(a, B[j]), max(a, B[j])});
        }
    }
}

ll answerFromGraph() {
    sort(all(edges));
    edges.erase(unique(all(edges)), edges.end());
    vector<vector<pii>> adj(n + 1);

    FOD(e, 0, (int)edges.size()) {
        adj[edges[e].fi].pb({edges[e].se, e});
        adj[edges[e].se].pb({edges[e].fi, e});
    }

    vector<int> tin(n + 1, 0), low(n + 1, 0), sz(n + 1, 1), comp(n + 1, 0), pe(n + 1, -1),
        par(n + 1, 0);

    int timer = 0;
    vector<int> compSize;
    vector<pii> bridgesV;  // (cha, con)

    FOR(s, 1, n)
        if (!tin[s]) {
            int cid = compSize.size();
            compSize.pb(0);
            vector<pair<int, size_t>> st = {{s, 0}};

            tin[s] = low[s] = ++timer;
            vector<int> order;

            while (!st.empty()) {
                auto &[u, idx] = st.back();
                if (idx == 0) {
                    comp[u] = cid;
                    compSize[cid]++;
                    order.pb(u);
                }

                if (idx < adj[u].size()) {
                    auto [v, e] = adj[u][idx];
                    idx++;
                    if (e == pe[u]) continue;

                    if (tin[v])
                        low[u] = min(low[u], tin[v]);
                    else {
                        tin[v] = low[v] = ++timer;
                        pe[v] = e;
                        par[v] = u;
                        st.pb({v, 0});
                    }
                } else {
                    int uu = u;
                    st.pop_back();

                    if (!st.empty()) {
                        int p = st.back().fi;
                        low[p] = min(low[p], low[uu]);
                        sz[p] += sz[uu];
                        if (low[uu] > tin[p]) bridgesV.pb({p, uu});
                    }
                }
            }
        }

    ll best = -1;
    for (auto [u, v] : bridgesV) {
        ll dv = sz[v], du = compSize[comp[u]] - sz[v];
        ll diff = llabs(du - dv);
        if (best < 0 || diff < best) best = diff;
    }

    return best;
}

namespace sub1 {  // n <= 1000: xet moi cap
    bool check() {
        return n <= 1000;
    }

    void solve() {
        FOR(i, 1, n)
            FOR(j, i + 1, n) {
                bool touchX =
                    (X2[i] == X1[j] || X2[j] == X1[i]) && max(Y1[i], Y1[j]) <= min(Y2[i], Y2[j]);

                bool touchY =
                    (Y2[i] == Y1[j] || Y2[j] == Y1[i]) && max(X1[i], X1[j]) <= min(X2[i], X2[j]);

                if (touchX || touchY) edges.pb({i, j});
            }

        cout << answerFromGraph() << endl;
    }
}

namespace sub3 {
    void solve() {
        map<ll, vector<int>> L, Rr, Bt, Tp;
        FOR(i, 1, n) {
            L[X1[i]].pb(i);
            Rr[X2[i]].pb(i);
            Bt[Y1[i]].pb(i);
            Tp[Y2[i]].pb(i);
        }

        addPairs(L, Rr, true);    // canh phai cua a trung canh trai cua b
        addPairs(Bt, Tp, false);  // canh tren cua a trung canh duoi cua b
        cout << answerFromGraph() << endl;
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
    FOR(i, 1, n) {
        ll x, y, p, q;
        cin >> x >> y >> p >> q;
        X1[i] = x;
        X2[i] = p;
        Y1[i] = q;
        Y2[i] = y;
    }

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
