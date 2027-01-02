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
const str NAME = "METRO";
const ll INFLL = 4e18;

// F(i, j) = i * delta + j tach duoc: tra i * delta khi den mot ga bang tuyen i (neu con di tiep),
// tra j khi roi ga bang tuyen j (neu khong phai ga xuat phat). Dijkstra tren dinh: trang thai "dang
// o ga x, san sang di tiep" (da tra phan den), them trang thai xuat phat (khong tra phan di) va
// trang thai ket thuc tai v (khong tra phan den).
int n, m, U, V;
ll delta;

struct Ed {
    int to, id;
    ll t;
};

vector<vector<Ed>> adj;

namespace sub3 {  // mot loi giai cho moi sub
    void solve() {
        if (U == V) {
            cout << 0 << endl;
            return;
        }

        // dinh 0..n-1: san sang tai ga; n: xuat phat tai U; n + 1: da den V
        vector<ll> d(n + 2, INFLL);
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;

        d[n] = 0;
        pq.push({0, n});

        while (!pq.empty()) {
            auto [du, x] = pq.top();
            pq.pop();
            if (du != d[x] || x == n + 1) continue;
            int st = x == n ? U : x;
            ll leave = x == n ? 0 : 1;

            for (auto &e : adj[st]) {
                ll base = du + leave * e.id + e.t;
                if (e.to == V && base < d[n + 1]) {
                    d[n + 1] = base;
                    pq.push({base, n + 1});
                }

                ll nd = base + e.id * delta;
                int y = e.to;

                if (nd < d[y]) {
                    d[y] = nd;
                    pq.push({nd, y});
                }
            }
        }

        cout << (d[n + 1] >= INFLL ? -1 : d[n + 1]) << endl;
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

    cin >> n >> m >> U >> V >> delta;
    U--;
    V--;
    adj.assign(n, {});

    FOR(k, 1, m) {
        int a, b;
        ll t;
        cin >> a >> b >> t;
        adj[a - 1].pb({b - 1, k, t});
    }

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub3::solve();
    return 0;
}
