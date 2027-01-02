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
const str NAME = "AZNET";

// Cay khung co k canh A ton tai voi moi k trong [kmin, kmax] (tinh chat matroid). kmin: uu tien
// canh B truoc; kmax: uu tien A truoc. Chon k toi uu a_k + b_(n-1-k) (a_0 = b_0 = 0). Dung cay: lay
// cac canh A bat buoc (A trong cay uu tien B), them canh A khac den du k, roi lap day bang canh B.
struct DSU {
    vector<int> p;

    DSU(int n) {
        p.resize(n + 1);
        iota(all(p), 0);
    }

    int f(int x) {
        while (p[x] != x) x = p[x] = p[p[x]];
        return x;
    }

    bool u(int a, int b) {
        a = f(a);
        b = f(b);
        if (a == b) return false;
        p[a] = b;

        return true;
    }
};

int n, m;

namespace sub3 {  // mot loi giai chung
    void solve() {
        vector<ll> a(n, 0), b(n, 0);
        FOR(i, 1, n - 1) cin >> a[i];
        FOR(i, 1, n - 1) cin >> b[i];
        vector<array<int, 3>> e(m);

        for (auto &x : e) cin >> x[0] >> x[1] >> x[2];
        vector<int> must;
        int kmin = 0, kmax = 0;

        {
            DSU d(n);
            FOD(i, 0, m)
                if (e[i][2] == 2) d.u(e[i][0], e[i][1]);

            FOD(i, 0, m)
                if (e[i][2] == 1 && d.u(e[i][0], e[i][1])) {
                    must.pb(i);
                    kmin++;
                }
        }

        {
            DSU d(n);
            FOD(i, 0, m)
                if (e[i][2] == 1 && d.u(e[i][0], e[i][1])) kmax++;
        }

        int bestK = kmin;
        FOR(k, kmin, kmax)
            if (a[k] + b[n - 1 - k] < a[bestK] + b[n - 1 - bestK]) bestK = k;

        DSU d(n);
        vector<int> keep;

        for (int i : must) {
            d.u(e[i][0], e[i][1]);
            keep.pb(i);
        }

        int cnt = kmin;
        FOD(i, 0, m)
            if (cnt < bestK && e[i][2] == 1 && d.u(e[i][0], e[i][1])) {
                keep.pb(i);
                cnt++;
            }

        FOD(i, 0, m)
            if (e[i][2] == 2 && d.u(e[i][0], e[i][1])) keep.pb(i);

        sort(all(keep));
        FOD(i, 0, (int)keep.size()) cout << keep[i] + 1 << (i + 1 < (int)keep.size() ? " " : "");
        cout << endl;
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

    int T;
    cin >> T;

    while (T--) {
        cin >> n >> m;

#ifdef FORCE
        FORCE::solve();
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        sub3::solve();
    }

    return 0;
}
