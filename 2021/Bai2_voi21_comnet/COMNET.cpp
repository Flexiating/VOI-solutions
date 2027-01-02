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
const str NAME = "COMNET";

// So kenh it nhat = so canh cua cay Steiner (hop cac duong di) cua k dinh.
// f[v][j][s] = so cach chon j dinh trong cay con v sao cho hop cac duong di toi v co s canh.
// Moi tap duoc dem dung mot lan tai dinh cao nhat t cua cay Steiner:
//   cnt[s] += f[t][k][s] - sum_con g[c][k][s]  (bo cac tap nam gon trong mot cay con ma t khong
//   duoc chon).
int n, k, A, B;
vector<int> adj[1005];

namespace sub1 {  // k = 2: so canh = khoang cach, BFS tu moi dinh
    bool check() {
        return k == 2;
    }

    void solve() {
        ll res = 0;
        FOR(s, 1, n) {
            vector<int> d(n + 1, -1);
            queue<int> Q;
            Q.push(s);
            d[s] = 0;

            while (!Q.empty()) {
                int u = Q.front();
                Q.pop();

                for (int v : adj[u])
                    if (d[v] < 0) {
                        d[v] = d[u] + 1;
                        Q.push(v);
                    }
            }

            FOR(t, s + 1, n)
                if (d[t] >= A && d[t] <= B) res++;
        }

        cout << res << endl;
    }
}

namespace sub5 {
    typedef vector<vector<ll>> Poly;  // [j][s]
    vector<Poly> f;
    vector<int> par, order_, szv;

    void solve() {
        par.assign(n + 1, 0);
        szv.assign(n + 1, 1);
        vector<int> st = {1};

        par[1] = -1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            order_.pb(u);

            for (int v : adj[u])
                if (v != par[u]) {
                    par[v] = u;
                    st.pb(v);
                }
        }

        f.assign(n + 1, Poly());
        vector<ll> cnt(n + 1, 0);

        REP(idx, n - 1, 0) {
            int v = order_[idx];
            Poly cur(k + 1, vector<ll>(1, 0));
            cur[0][0] = 1;
            cur[1][0] = 1;                // chua chon gi / chon v
            vector<ll> inside(n + 1, 0);  // tong g[c][k][s] qua cac con
            int curS = 0;                 // s lon nhat hien co

            for (int c : adj[v])
                if (c != par[v]) {
                    Poly &fc = f[c];
                    int cs = fc[0].size() - 1;

                    // g[c][j][s] = fc[j][s - 1] (j >= 1), g[c][0][0] = 1
                    Poly g(k + 1, vector<ll>(cs + 2, 0));
                    g[0][0] = 1;

                    FOR(j, 1, k)
                        FOR(s, 0, cs) g[j][s + 1] = fc[j][s];

                    FOR(s, 0, cs + 1) inside[s] += g[k][s];
                    int ns = curS + cs + 1;
                    Poly nx(k + 1, vector<ll>(ns + 1, 0));

                    FOR(j1, 0, k)
                        FOR(s1, 0, curS)
                            if (cur[j1][s1])
                                FOR(j2, 0, k - j1)
                                    FOR(s2, 0, cs + 1)
                                        if (g[j2][s2])
                                            nx[j1 + j2][s1 + s2] += cur[j1][s1] * g[j2][s2];

                    cur = nx;
                    curS = ns;
                    Poly().swap(fc);
                }

            // dong deu kich thuoc
            FOR(j, 0, k) cur[j].resize(curS + 1, 0);
            FOR(s, 0, curS) cnt[s] += cur[k][s] - inside[s];
            f[v] = cur;
        }

        ll res = 0;
        FOR(s, A, B)
            if (s <= n) res += cnt[s];

        cout << res << endl;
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

    cin >> n >> k >> A >> B;
    FOR(i, 1, n - 1) {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub5::solve();

    return 0;
}
