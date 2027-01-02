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
const str NAME = "FOOD";

// Tap vung canh tac la mot cay con chua goc. Xep dinh theo thu tu DFS (tour[1..N]).
// dp[i][r] = chi phi nho nhat de lay them >= r tan tu cac dinh tour[i..N]:
//   bo dinh i (va ca cay con): dp[i + sz][r];  lay K = k thua (1 <= k <= Q): dp[i + 1][max(0, r - k
//   W)] + k^2 C.
// Voi moi so du r mod W, chi phi k^2 C loi -> diem toi uu don dieu -> chia de tri, O(S log S) moi
// dinh.
int n, S;
ll Qv[5005], Wv[5005], Cv[5005];
vector<int> adj[5005];
int tour[5005], szv[5005];

const ll INFLL = (ll)1e18;

vector<vector<ll>> dp;

void buildTour() {
    vector<int> par(n + 1, 0), stk = {1};
    int t = 0;

    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        tour[++t] = u;

        for (int v : adj[u])
            if (v != par[u]) {
                par[v] = u;
                stk.pb(v);
            }
    }

    REP(i, n, 1) {
        int u = tour[i];
        szv[u] = 1;

        for (int v : adj[u])
            if (v != par[u]) szv[u] += szv[v];
    }
}

namespace sub2 {  // N, S <= 500: thu moi k
    bool check() {
        return n <= 500 && S <= 500;
    }

    void solve() {
        dp.assign(n + 2, vector<ll>(S + 1, INFLL));
        dp[n + 1][0] = 0;

        REP(i, n, 1) {
            int u = tour[i];
            FOR(r, 0, S) {
                ll best = dp[i + szv[u]][r];
                for (ll k = 1; k <= Qv[u]; k++) {
                    ll nr = max(0LL, r - k * Wv[u]);
                    if (dp[i + 1][nr] < INFLL) best = min(best, dp[i + 1][nr] + k * k * Cv[u]);
                    if (nr == 0) break;
                }

                dp[i][r] = best;
            }
        }

        cout << (dp[1][S] >= INFLL ? -1 : dp[1][S]) << endl;
    }
}

namespace sub6 {
    vector<ll> G, H;
    ll Qc, Cc;

    // H[t] = min_{u in [t - Q, t - 1], u >= 0} G[u] + C (t - u)^2, voi t trong [tl, tr], toi uu
    // trong [ol, orr]
    void dc(int tl, int tr, int ol, int orr) {
        if (tl > tr) return;
        int t = (tl + tr) >> 1;
        int lo = max((ll)ol, t - Qc), hi = min(orr, t - 1);
        ll best = INFLL;
        int bu = lo;

        FOR(u, lo, hi) {
            ll v = G[u] + Cc * (ll)(t - u) * (t - u);
            if (v < best) {
                best = v;
                bu = u;
            }
        }

        H[t] = best;
        dc(tl, t - 1, ol, bu);
        dc(t + 1, tr, bu, orr);
    }

    void solve() {
        dp.assign(n + 2, vector<ll>(S + 1, INFLL));
        dp[n + 1][0] = 0;

        REP(i, n, 1) {
            int u = tour[i];
            ll w = Wv[u];
            Qc = Qv[u];
            Cc = Cv[u];
            vector<ll> &cur = dp[i], &nx = dp[i + 1], &sk = dp[i + szv[u]];

            FOR(r, 0, S) cur[r] = sk[r];

            FOD(rho, 0, min<ll>(w, S + 1)) {
                // chuoi j = rho + t w, t = 0..T; G[t] = nx[rho + t w]
                int T = (S - rho) / w;
                G.assign(T + 1, 0);
                H.assign(T + 1, INFLL);
                FOR(t, 0, T) G[t] = nx[rho + t * w];

                // G[t] co the INF: van giu tinh don dieu vi la hang so theo cot (INF du nho de
                // khong tran)
                dc(1, T, 0, T);

                FOR(t, 0, T) {
                    ll v = H[t];
                    if (t + 1 <= Qc && nx[0] < INFLL)
                        v = min(v, nx[0] + Cc * (ll)(t + 1) * (t + 1));  // lay du de r - k w <= 0

                    // r = rho + t w; neu rho = 0 va t = 0 thi khong can lay gi: van co the lay 1
                    // thua
                    if (v < cur[rho + t * w]) cur[rho + t * w] = v;
                }
            }
        }

        cout << (dp[1][S] >= INFLL ? -1 : dp[1][S]) << endl;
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

    cin >> n >> S;
    FOR(i, 1, n) cin >> Qv[i] >> Wv[i] >> Cv[i];

    FOR(i, 1, n - 1) {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    buildTour();

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub2::check())
        sub2::solve();
    else
        sub6::solve();

    return 0;
}
