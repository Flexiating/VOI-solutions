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

// Canh k = (u, v, w) thuoc it nhat mot cay khung nho nhat <=> u, v KHONG lien thong bang cac canh
// co trong so < w. Canh khong thuoc cay khung nho nhat nao thi cung khong la cau. Nen: YES <=> u, v
// lien thong qua canh co trong so < w_k (trong so moi; moi gia dinh doc lap, xong thi tra lai). DSU
// O(M) moi truy van.
static char buf[1 << 25];
int bufLen = 0, bufPos = 0;

inline int gc() {
    if (bufPos == bufLen) {
        bufLen = fread(buf, 1, sizeof(buf), stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }

    return buf[bufPos++];
}

inline ll rd() {
    int c = gc();
    while (c < '0' || c > '9') c = gc();
    ll x = 0;

    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }

    return x;
}

int n, m, q;
vector<int> eu, ev;
vector<ll> ew;
vector<int> par;

int f(int x) {
    while (par[x] != x) x = par[x] = par[par[x]];
    return x;
}

namespace sub3 {  // mot loi giai chung
    void solve() {
        FOR(t, 1, q) {
            int k = rd(), s = rd();
            vector<pair<int, ll>> old;

            FOR(i, 1, s) {
                int id = rd();
                ll c = rd();
                old.pb({id, ew[id]});
                ew[id] = c;
            }

            FOR(i, 1, n) par[i] = i;
            ll W = ew[k];

            FOR(i, 1, m)
                if (i != k && ew[i] < W) {
                    int a = f(eu[i]), b = f(ev[i]);
                    if (a != b) par[a] = b;
                }

            cout << (f(eu[k]) == f(ev[k]) ? "YES" : "NO") << endl;
            REP(i, (int)old.size() - 1, 0) ew[old[i].fi] = old[i].se;
        }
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

    int T = rd();
    while (T--) {
        n = rd();
        m = rd();
        q = rd();
        eu.assign(m + 1, 0);
        ev.assign(m + 1, 0);
        ew.assign(m + 1, 0);
        par.assign(n + 1, 0);

        FOR(i, 1, m) {
            eu[i] = rd();
            ev[i] = rd();
            ew[i] = rd();
        }

#ifdef FORCE
        FORCE::solve();
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        sub3::solve();
    }

    return 0;
}
