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
const str NAME = "NETW";

// Cay Kruskal (them canh theo w giam dan). Khi canh (a, b, w) gop thanh phan A (chua a) va B (chua
// b): moi cap (r in A, x in B) co Cmin = w, d(r, x) = d(r, a) + 1 + d(b, x).
// => moi r in A duoc cong w * [cB (d+1)^2 + 2 (d+1) S1B + S2B], d = d(r, a): mot da thuc bac 2 theo
// d(r, a). Duyet cay Kruskal, "bat" su kien (tam a, he so) khi vao nhanh A va "tat" khi ra; o la r
// hoi tong sum alpha * d(r, a)^2 + beta * d(r, a) bang centroid decomposition. S1B = sum_{x in B}
// d(b, x), S2B = sum d(b, x)^2: la cua mot nut cay Kruskal la mot doan lien tiep -> quet offline.
const ll MOD = 998244353;

int n;
vector<pair<int, int>> adj[MAXN];
int eu[MAXN], ev[MAXN];
ll ew[MAXN];

namespace sub1 {  // N <= 5000: BFS tu moi dinh
    bool check() {
        return n <= 5000;
    }

    void solve() {
        FOR(r, 1, n) {
            vector<ll> mn(n + 1, -1), d(n + 1, 0);
            vector<int> qu = {r};
            mn[r] = LLONG_MAX;
            ll res = 0;

            for (int h = 0; h < (int)qu.size(); h++) {
                int u = qu[h];
                for (auto [v, id] : adj[u])
                    if (mn[v] == -1) {
                        mn[v] = min(mn[u], ew[id]);
                        d[v] = d[u] + 1;
                        qu.pb(v);
                        res = (res + mn[v] % MOD * (d[v] * d[v] % MOD)) % MOD;
                    }
            }

            cout << res << endl;
        }
    }
}

namespace sub6 {
    // ---- centroid decomposition ----
    bool removed[MAXN];
    int csz[MAXN];
    vector<int> cAnc[MAXN],
        cDist[MAXN];  // cac centroid to tien cua u (tu tren xuong) va khoang cach

    int calcSz(int root) {  // tra ve centroid cua thanh phan chua root (khong de quy)
        vector<int> order = {root};
        vector<int> parv = {0};
        static int pr[MAXN];

        pr[root] = 0;
        for (int h = 0; h < (int)order.size(); h++) {
            int u = order[h];
            for (auto [v, id] : adj[u])
                if (!removed[v] && v != pr[u]) {
                    pr[v] = u;
                    order.pb(v);
                }
        }

        REP(i, (int)order.size() - 1, 0) {
            int u = order[i];
            csz[u] = 1;

            for (auto [v, id] : adj[u])
                if (!removed[v] && v != pr[u]) csz[u] += csz[v];
        }

        int tot = order.size();
        for (int u : order) {
            int mx = tot - csz[u];
            for (auto [v, id] : adj[u])
                if (!removed[v] && v != pr[u]) mx = max(mx, csz[v]);

            if (mx * 2 <= tot) return u;
        }

        return root;
    }

    void decompose() {
        vector<int> st = {1};
        while (!st.empty()) {
            int r = st.back();
            st.pop_back();
            int c = calcSz(r);

            // khoang cach tu c toi moi dinh trong thanh phan
            vector<int> qu = {c};
            static int dd[MAXN], pr[MAXN];

            dd[c] = 0;
            pr[c] = 0;

            for (int h = 0; h < (int)qu.size(); h++) {
                int u = qu[h];
                cAnc[u].pb(c);
                cDist[u].pb(dd[u]);

                for (auto [v, id] : adj[u])
                    if (!removed[v] && v != pr[u]) {
                        pr[v] = u;
                        dd[v] = dd[u] + 1;
                        qu.pb(v);
                    }
            }

            removed[c] = true;
            for (auto [v, id] : adj[c])
                if (!removed[v]) st.pb(v);
        }
    }

    // cau truc diem co trong so: W0 = sum a, W1 = sum a d, W2 = sum a d^2, B0 = sum b, B1 = sum b d
    // (mod)
    struct acc {
        ll v[5];
    };

    acc own[MAXN], toPar[MAXN];

    void addPoint(int a, ll al, ll be, int sgn) {
        int k = cAnc[a].size();
        FOD(i, 0, k) {
            int c = cAnc[a][i];
            ll d = cDist[a][i];
            ll add[5] = {al, al * d % MOD, al * (d * d % MOD) % MOD, be, be * d % MOD};

            FOD(t, 0, 5) own[c].v[t] = (own[c].v[t] + sgn * add[t] + MOD) % MOD;

            if (i > 0) {  // ghi vao con centroid cap duoi theo khoang cach toi centroid cha
                int ch = cAnc[a][i];
                ll dp = cDist[a][i - 1];
                ll addp[5] = {al, al * dp % MOD, al * (dp * dp % MOD) % MOD, be, be * dp % MOD};

                FOD(t, 0, 5) toPar[ch].v[t] = (toPar[ch].v[t] + sgn * addp[t] + MOD) % MOD;
            }
        }
    }

    ll eval(const acc &x, ll D) {
        D %= MOD;
        return (x.v[0] * (D * D % MOD) + 2 * D % MOD * x.v[1] + x.v[2] + x.v[3] * D + x.v[4]) % MOD;
    }

    ll queryPoint(int r) {
        int k = cAnc[r].size();
        ll res = 0;

        FOD(i, 0, k) {
            int c = cAnc[r][i];
            ll D = cDist[r][i];
            res = (res + eval(own[c], D)) % MOD;

            if (i + 1 < k) {
                int ch = cAnc[r][i + 1];
                res = (res - eval(toPar[ch], D) + MOD) % MOD;
            }
        }

        return res;
    }

    // cau truc dem (khong mod, so nho): cnt, sum d, sum d^2
    ll oc[MAXN][3], pc[MAXN][3];

    void addCnt(int a) {
        int k = cAnc[a].size();
        FOD(i, 0, k) {
            int c = cAnc[a][i];
            ll d = cDist[a][i];
            oc[c][0]++;
            oc[c][1] += d;
            oc[c][2] += d * d;

            if (i > 0) {
                ll dp = cDist[a][i - 1];
                pc[c][0]++;
                pc[c][1] += dp;
                pc[c][2] += dp * dp;
            }
        }
    }

    array<ll, 3> queryCnt(int r) {  // (so diem, tong d, tong d^2) tu r
        int k = cAnc[r].size();
        ll c0 = 0, c1 = 0, c2 = 0;

        FOD(i, 0, k) {
            int c = cAnc[r][i];
            ll D = cDist[r][i];
            c0 += oc[c][0];
            c1 += oc[c][1] + D * oc[c][0];
            c2 += oc[c][2] + 2 * D * oc[c][1] + D * D * oc[c][0];

            if (i + 1 < k) {
                int ch = cAnc[r][i + 1];
                c0 -= pc[ch][0];
                c1 -= pc[ch][1] + D * pc[ch][0];
                c2 -= pc[ch][2] + 2 * D * pc[ch][1] + D * D * pc[ch][0];
            }
        }

        return {c0, c1, c2};
    }

    // ---- cay Kruskal ----
    int dsu[2 * MAXN], ch[2 * MAXN][2], cen[2 * MAXN][2];
    ll kw[2 * MAXN];

    int Find(int u) {
        return dsu[u] == u ? u : dsu[u] = Find(dsu[u]);
    }

    void solve() {
        decompose();
        FOR(i, 1, 2 * n) dsu[i] = i;
        vector<int> ord(n - 1);

        iota(all(ord), 1);
        sort(all(ord), [&](int x, int y) { return ew[x] > ew[y]; });
        int cur = n;

        for (int id : ord) {
            int a = eu[id], b = ev[id], ra = Find(a), rb = Find(b);
            ++cur;
            ch[cur][0] = ra;
            ch[cur][1] = rb;
            cen[cur][0] = a;
            cen[cur][1] = b;
            kw[cur] = ew[id];
            dsu[ra] = dsu[rb] = cur;
        }

        int root = cur;
        // thu tu la va doan [lo, hi] cua moi nut
        vector<int> lo(2 * n + 1), hi(2 * n + 1), leafAt(n + 1);
        int t = 0;
        vector<pair<int, int>> st = {{root, 0}};

        while (!st.empty()) {
            auto [v, s] = st.back();
            st.pop_back();

            if (v <= n) {
                lo[v] = hi[v] = ++t;
                leafAt[t] = v;
                continue;
            }

            if (s == 0) {
                lo[v] = t + 1;
                st.pb({v, 1});
                st.pb({ch[v][1], 0});
                st.pb({ch[v][0], 0});
            } else
                hi[v] = t;
        }

        // truy van offline: S(child, center) = pre(hi) - pre(lo - 1)
        vector<array<ll, 3>> S(2 * (2 * n + 1));
        vector<vector<pair<int, int>>> at(n + 1);  // at[p] = (chi so truy van, dau)
        vector<array<ll, 3>> got(4 * (2 * n + 1));

        FOR(v, n + 1, root)
            FOD(s, 0, 2) {
                int c = ch[v][s], qid = 2 * v + s;
                at[hi[c]].pb({2 * qid, 1});
                if (lo[c] > 1) at[lo[c] - 1].pb({2 * qid + 1, 1});
            }

        FOR(p, 1, n) {
            addCnt(leafAt[p]);
            for (auto [x, sg] : at[p]) {
                int qid = x / 2, v = qid / 2, s = qid % 2;
                got[x] = queryCnt(cen[v][s]);
            }
        }

        auto Sof = [&](int v,
                       int s) {  // (cnt, S1, S2) cua thanh phan con s cua v tinh tu cen[v][s]
            int qid = 2 * v + s, c = ch[v][s];
            array<ll, 3> r = got[2 * qid];

            if (lo[c] > 1)
                FOD(i, 0, 3) r[i] -= got[2 * qid + 1][i];

            return r;
        };

        // DFS cay Kruskal: vao con s cua v -> bat su kien tam cen[v][s] voi thong tin cua con con
        // lai
        vector<ll> ans(n + 1, 0);
        vector<array<ll, 3>> evt(2 * (2 * n + 1));  // (alpha, beta, gamma)

        FOR(v, n + 1, root)
            FOD(s, 0, 2) {
                auto o = Sof(v, 1 - s);
                ll w = kw[v] % MOD;
                ll cB = o[0] % MOD, S1 = o[1] % MOD, S2 = o[2] % MOD;

                evt[2 * v + s] = {w * cB % MOD, 2 * w % MOD * ((cB + S1) % MOD) % MOD,
                                  w * ((cB + 2 * S1 + S2) % MOD) % MOD};
            }

        // ngan xep (nut, trang thai, tong gamma): trang thai 0 -> bat su kien con 0, vao con 0;
        // 1 -> tat su kien con 0, bat su kien con 1, vao con 1; 2 -> tat su kien con 1.
        struct fr {
            int v, s;
            ll gam;
        };

        vector<fr> stk = {{root, 0, 0}};
        while (!stk.empty()) {
            fr f = stk.back();
            stk.pop_back();
            int v = f.v;

            if (v <= n) {
                ans[v] = (queryPoint(v) + f.gam) % MOD;
                continue;
            }

            if (f.s == 2) {
                auto e = evt[2 * v + 1];
                addPoint(cen[v][1], e[0], e[1], -1);
                continue;
            }

            int s = f.s;
            if (s == 1) {
                auto e = evt[2 * v];
                addPoint(cen[v][0], e[0], e[1], -1);
            }

            auto e = evt[2 * v + s];
            addPoint(cen[v][s], e[0], e[1], 1);
            stk.pb({v, s + 1, f.gam});
            stk.pb({ch[v][s], 0, (f.gam + e[2]) % MOD});
        }

        FOR(r, 1, n) cout << ans[r] << endl;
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
    FOR(i, 1, n - 1) {
        cin >> eu[i] >> ev[i] >> ew[i];
        adj[eu[i]].pb({ev[i], i});
        adj[ev[i]].pb({eu[i], i});
    }

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub6::solve();

    return 0;
}
