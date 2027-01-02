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
const str NAME = "TRIP";

// h = khoang cach xa nhat tu s. L <= h: di thang, tham L + 1 noi. Sau do moi 2 dong them duoc 1
// noi.
int n, q;
vector<int> g[MAXN * 2];

vector<int> bfs(int s) {  // d[0]: dinh xa nhat
    vector<int> d(n + 1, -1), o{s};
    d[s] = 0;

    for (size_t i = 0; i < o.size(); i++)
        for (int v : g[o[i]])
            if (d[v] < 0) d[v] = d[o[i]] + 1, o.pb(v);

    d[0] = o.back();
    return d;
}

int calc(int h, int L) {
    return L <= h ? L + 1 : min(n, h + 1 + (L - h) / 2);
}

namespace sub13 {  // N, Q <= 1000: BFS tu s trong tung ke hoach
    bool check() {
        return n <= 1000 && q <= 1000;
    }

    void solve() {
        while (q--) {
            int s, L;
            cin >> s >> L;
            vector<int> d = bfs(s);

            cout << calc(d[d[0]], L) << endl;
        }
    }
}

namespace sub4 {  // Dinh xa nhat luon la mot dau duong kinh
    void solve() {
        vector<int> a = bfs(bfs(1)[0]), b = bfs(a[0]);
        while (q--) {
            int s, L;
            cin >> s >> L;
            cout << calc(max(a[s], b[s]), L) << endl;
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

    cin >> n >> q;
    FOD(i, 1, n) {
        int u, v;
        cin >> u >> v;
        g[u].pb(v);
        g[v].pb(u);
    }

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub13::check())
        sub13::solve();
    else
        sub4::solve();

    return 0;
}
