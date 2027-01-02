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
const str NAME = "WORKOUT";
const ll INFLL = 4e18;

// Canh u->v "tot" voi nguoi i neu nam tren duong ngan nhat cua ca Nam va nguoi i cung chieu u->v.
// Do lech gio cua nguoi i tai u la d1(u) - dA_i(u); hai canh tot lien tiep tren duong cua Nam co
// cung do lech, va cac canh tot cung mot do lech tren duong cua Nam lap thanh mot doan lien tiep
// (nguoi i di theo Nam ca doan). Nguoi kho tinh: do lech phai = 0 -> moi canh tot voi do lech 0 deu
// tinh, khong can trang thai. Nguoi de tinh (<= 5 nguoi): trang thai 0 = chua di cung, 1 = dang di
// cung, 2 = da tach. DP tren DAG duong ngan nhat cua Nam, 3^5 trang thai.
int n, m, k;
vector<pair<int, ll>> adj[MAXN];
int A[12], B[12], P[12];

vector<ll> dijkstra(int s) {
    vector<ll> d(n + 1, INFLL);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    d[s] = 0;
    pq.push({0, s});

    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();
        if (du != d[u]) continue;

        for (auto [v, w] : adj[u])
            if (du + w < d[v]) {
                d[v] = du + w;
                pq.push({d[v], v});
            }
    }

    return d;
}

vector<ll> dA[12], dB[12];

bool onPath(int i, int u, int v, ll w) {
    return dA[i][u] + w + dB[i][v] == dA[i][B[i]];
}

void solveDP() {  // dung chung cho moi sub
    vector<int> easy, hard;
    FOR(i, 2, k) (P[i] ? easy : hard).pb(i);
    int E = easy.size(), S = 1;

    FOR(i, 1, E) S *= 3;
    vector<int> pw(E + 1, 1);
    FOR(i, 1, E) pw[i] = pw[i - 1] * 3;
    vector<int> ord;

    FOR(v, 1, n)
        if (dA[1][v] + dB[1][v] == dA[1][B[1]]) ord.pb(v);

    sort(all(ord), [&](int a, int b) { return dA[1][a] < dA[1][b]; });
    vector<vector<ll>> dp(n + 1);
    for (int v : ord) dp[v].assign(S, -1);
    dp[A[1]][0] = 0;
    vector<int> dig(E);

    for (int u : ord) {
        for (auto [v, w] : adj[u]) {
            if (!onPath(1, u, v, w)) continue;
            bool hardCover = false;

            for (int i : hard)
                if (dA[i][u] == dA[1][u] && onPath(i, u, v, w)) hardCover = true;

            vector<bool> good(E);
            FOD(j, 0, E) good[j] = onPath(easy[j], u, v, w);

            FOD(s, 0, S) {
                if (dp[u][s] < 0) continue;
                // trang thai bat buoc + tap ban dau co the chon
                int base3 = 0, freeMask = 0;
                bool active = false;

                FOD(j, 0, E) {
                    int d = s / pw[j] % 3, nd = d;
                    if (d == 1) {
                        if (good[j])
                            active = true;
                        else
                            nd = 2;
                    } else if (d == 0 && good[j])
                        freeMask |= MASK(j);

                    base3 += nd * pw[j];
                }

                // duyet tap con cac nguoi bat dau di cung tai canh nay
                for (int sub = freeMask;; sub = (sub - 1) & freeMask) {
                    int ns = base3;
                    FOD(j, 0, E)
                        if (sub >> j & 1) ns += pw[j];

                    ll val = dp[u][s] + ((active || hardCover || sub) ? w : 0);
                    if (val > dp[v][ns]) dp[v][ns] = val;
                    if (sub == 0) break;
                }
            }
        }
    }

    cout << *max_element(all(dp[B[1]])) << endl;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    if (fopen((NAME + ".inp").c_str(), "r")) {
        freopen((NAME + ".inp").c_str(), "r", stdin);
        freopen((NAME + ".out").c_str(), "w", stdout);
    }

    cin >> n >> m >> k;
    FOR(i, 1, m) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        adj[u].pb({v, w});
        adj[v].pb({u, w});
    }

    cin >> A[1] >> B[1];
    P[1] = 0;
    FOR(i, 2, k) cin >> P[i] >> A[i] >> B[i];

    FOR(i, 1, k) {
        dA[i] = dijkstra(A[i]);
        dB[i] = dijkstra(B[i]);
    }

    solveDP();  // mot loi giai chung cho moi sub (nguoi kho tinh khong can trang thai)
    return 0;
}
