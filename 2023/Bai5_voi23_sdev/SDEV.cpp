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
const str NAME = "SDEV";

// Chat nhi phan dap so D: dem so diem nguyen thuoc hop cac hinh chu nhat co x + y <= D.
// Quet theo x; trong mot dai [x1, x2] tap y duoc phu co dinh, f(t) = so y duoc phu <= t.
// Tong f(D - x) tren dai = sum_{y phu, y <= b} (b - max(y, a) + 1) voi [a, b] = [D - x2, D - x1].
// Cay phan doan "dem phu" (khong day xuong) luu so diem phu va tong y cua diem phu.
int n;
ll K;
ll Lx[MAXN], By[MAXN], Rx[MAXN], Ty[MAXN];

ll sumRange(ll l, ll r) {
    return (l + r) * (r - l + 1) / 2;
}

namespace sub1 {  // toa do <= 1000: danh dau tung o
    bool check() {
        FOR(i, 1, n)
            if (Rx[i] > 1000 || Ty[i] > 1000) return false;

        return true;
    }

    void solve() {
        vector<vector<int>> d(1003, vector<int>(1003, 0));
        FOR(i, 1, n) {
            d[Lx[i]][By[i]]++;
            d[Rx[i] + 1][By[i]]--;
            d[Lx[i]][Ty[i] + 1]--;
            d[Rx[i] + 1][Ty[i] + 1]++;
        }

        vector<ll> cnt(2005, 0);
        FOR(x, 1, 1001)
            FOR(y, 1, 1001) {
                d[x][y] += d[x - 1][y] + d[x][y - 1] - d[x - 1][y - 1];
                if (d[x][y] > 0) cnt[x + y]++;
            }

        ll acc = 0;
        FOR(s, 2, 2004) {
            acc += cnt[s];
            if (acc >= K) {
                cout << s << endl;
                return;
            }
        }
    }
}

namespace sub6 {
    vector<ll> ys;
    int m;

    struct Node {
        int cov;
        ll cnt, sum;
    };

    vector<Node> tr;

    void pull(int id, int l, int r) {
        Node &x = tr[id];
        if (x.cov > 0) {
            x.cnt = ys[r + 1] - ys[l];
            x.sum = sumRange(ys[l], ys[r + 1] - 1);
        } else if (l == r) {
            x.cnt = x.sum = 0;
        } else {
            x.cnt = tr[2 * id].cnt + tr[2 * id + 1].cnt;
            x.sum = tr[2 * id].sum + tr[2 * id + 1].sum;
        }
    }

    void upd(int id, int l, int r, int u, int v, int val) {
        if (u <= l && r <= v) {
            tr[id].cov += val;
            pull(id, l, r);
            return;
        }

        int mid = (l + r) >> 1;
        if (u <= mid) upd(2 * id, l, mid, u, v, val);
        if (v > mid) upd(2 * id + 1, mid + 1, r, u, v, val);
        pull(id, l, r);
    }

    // cong vao (c, sm) so diem phu va tong y voi y <= t
    void query(int id, int l, int r, ll t, ll &c, ll &sm) {
        if (ys[l] > t) return;

        if (ys[r + 1] - 1 <= t) {
            c += tr[id].cnt;
            sm += tr[id].sum;
            return;
        }

        if (tr[id].cov > 0) {
            c += t - ys[l] + 1;
            sm += sumRange(ys[l], t);
            return;
        }

        if (l == r) return;
        int mid = (l + r) >> 1;
        query(2 * id, l, mid, t, c, sm);
        query(2 * id + 1, mid + 1, r, t, c, sm);
    }

    struct Ev {
        ll x;
        int u, v, val;
    };

    vector<Ev> ev;

    ll countPts(ll Dv) {  // so diem phu co x + y <= Dv (dung som khi >= K)
        fill(all(tr), Node{0, 0, 0});
        ll tot = 0;

        for (int i = 0; i < (int)ev.size();) {
            ll x = ev[i].x;
            if (x >= Dv) break;  // diem co y >= 1 nen x <= Dv - 1

            while (i < (int)ev.size() && ev[i].x == x) {
                upd(1, 0, m - 1, ev[i].u, ev[i].v, ev[i].val);
                i++;
            }

            if (i == (int)ev.size()) break;
            ll x1 = x, x2 = min(ev[i].x - 1, Dv - 1);
            if (x1 > x2) continue;
            ll a = Dv - x2, b = Dv - x1;
            ll ca = 0, sa = 0, cb = 0, sb = 0;

            query(1, 0, m - 1, b, cb, sb);
            query(1, 0, m - 1, a - 1, ca, sa);
            tot += ca * (b - a + 1) + (cb - ca) * (b + 1) - (sb - sa);
            if (tot >= K) return tot;
        }

        return tot;
    }

    void solve() {
        FOR(i, 1, n) {
            ys.pb(By[i]);
            ys.pb(Ty[i] + 1);
        }

        sort(all(ys));
        ys.erase(unique(all(ys)), ys.end());
        m = ys.size() - 1;
        tr.assign(4 * m + 4, Node{0, 0, 0});

        FOR(i, 1, n) {
            int u = lower_bound(all(ys), By[i]) - ys.begin(),
                v = lower_bound(all(ys), Ty[i] + 1) - ys.begin() - 1;

            ev.pb({Lx[i], u, v, 1});
            ev.pb({Rx[i] + 1, u, v, -1});
        }

        sort(all(ev), [](const Ev &p, const Ev &q) { return p.x < q.x; });
        ll lo = LLONG_MAX, hi = 0;

        FOR(i, 1, n) {
            lo = min(lo, Lx[i] + By[i]);
            hi = max(hi, Rx[i] + Ty[i]);
        }

        while (lo < hi) {
            ll mid = (lo + hi) / 2;
            if (countPts(mid) >= K)
                hi = mid;
            else
                lo = mid + 1;
        }

        cout << lo << endl;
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

    cin >> n >> K;
    FOR(i, 1, n) cin >> Lx[i] >> By[i] >> Rx[i] >> Ty[i];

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
