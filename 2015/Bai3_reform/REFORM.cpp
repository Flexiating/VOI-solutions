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
const str NAME = "REFORM";

// Dem cap (bo canh e, them canh moi f) de do thi lien thong. c = so thanh phan lien thong.
// c >= 3: 0. c = 2: chi bo canh khong phai cau, them canh noi 2 thanh phan: (so canh khong cau) *
// s1 * s2. c = 1: bo canh khong cau -> them canh moi bat ky: (so canh khong cau) * (n(n-1)/2 - m);
//        bo cau tach thanh a va n - a -> them canh noi hai phan, tru chinh cau: a(n - a) - 1.
int n, m;
vector<pii> E;
vector<vector<pii>> adj;

namespace sub3 {  // mot loi giai chung
    void solve() {
        vector<int> tin(n + 1, 0), low(n + 1, 0), sz(n + 1, 0), comp(n + 1, 0);
        vector<bool> isBridge(m, false);
        vector<int> bridgeChild(m, 0);
        int timer = 0, c = 0;
        vector<ll> compSize;

        FOR(s, 1, n) {
            if (tin[s]) continue;
            ++c;
            ll cnt = 0;
            vector<array<int, 3>> st;

            st.pb({s, -1, 0});
            tin[s] = low[s] = ++timer;
            sz[s] = 1;
            comp[s] = c;

            while (!st.empty()) {
                auto &[u, pe, it] = st.back();
                if (it < (int)adj[u].size()) {
                    auto [v, id] = adj[u][it++];
                    if (id == pe) continue;

                    if (!tin[v]) {
                        tin[v] = low[v] = ++timer;
                        sz[v] = 1;
                        comp[v] = c;
                        st.pb({v, id, 0});
                    } else
                        low[u] = min(low[u], tin[v]);
                } else {
                    int uu = u, p = pe;
                    st.pop_back();
                    cnt++;

                    if (!st.empty()) {
                        int w = st.back()[0];
                        low[w] = min(low[w], low[uu]);
                        sz[w] += sz[uu];

                        if (low[uu] > tin[w]) {
                            isBridge[p] = true;
                            bridgeChild[p] = uu;
                        }
                    }
                }
            }

            compSize.pb(cnt);
        }

        ll nonBridge = 0;
        FOD(i, 0, m)
            if (!isBridge[i]) nonBridge++;

        ll ans = 0;
        if (c == 2)
            ans = nonBridge * compSize[0] * compSize[1];
        else if (c == 1) {
            ans = nonBridge * ((ll)n * (n - 1) / 2 - m);
            FOD(i, 0, m)
                if (isBridge[i]) {
                    ll a = sz[bridgeChild[i]];
                    ans += a * (n - a) - 1;
                }
        }

        cout << ans << endl;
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
    adj.assign(n + 1, {});
    E.resize(m);

    FOD(i, 0, m) {
        cin >> E[i].fi >> E[i].se;
        adj[E[i].fi].pb({E[i].se, i});
        adj[E[i].se].pb({E[i].fi, i});
    }

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub3::solve();
    return 0;
}
