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
const str NAME = "STARS";

// Quay d lan goc r quanh ngoi sao 1 = quay (r * d) mod 360 do. Da giac canh song song truc dung moi
// dinh la duy nhat: tren moi duong x = const, sap cac dinh theo y va ghep (1-2), (3-4), ... thanh
// canh doc; tuong tu cho canh ngang. Dien tich hop: quet theo x, moi canh doc cong +1/-1 (theo
// chieu da giac nguoc kim dong ho) vao doan y; cay phan doan (cong doan, min va so luong min) cho
// do dai duoc phu.
int n;
ll dd;
vector<vector<pair<ll, ll>>> polys;

vector<pair<ll, ll>> rotatePts(vector<pair<ll, ll>> p, int ang) {
    ll cx = p[0].fi, cy = p[0].se;
    for (auto &[x, y] : p) {
        ll dx = x - cx, dy = y - cy;
        FOD(t, 0, ang / 90) {
            ll ndx = dy, ndy = -dx;
            dx = ndx;
            dy = ndy;
        }  // quay 90 do theo chieu kim dong ho

        x = cx + dx;
        y = cy + dy;
    }

    return p;
}

// tra ve cac canh doc co huong (x, y_from, y_to) theo chieu nguoc kim dong ho
vector<array<ll, 3>> verticalEdges(const vector<pair<ll, ll>> &p) {
    int g = p.size();
    vector<int> vnb(g), hnb(g);
    vector<int> id(g);

    iota(all(id), 0);
    sort(all(id), [&](int a, int b) { return p[a] < p[b]; });  // theo x roi y

    for (int i = 0; i < g; i += 2) {
        vnb[id[i]] = id[i + 1];
        vnb[id[i + 1]] = id[i];
    }

    sort(all(id),
         [&](int a, int b) { return make_pair(p[a].se, p[a].fi) < make_pair(p[b].se, p[b].fi); });

    for (int i = 0; i < g; i += 2) {
        hnb[id[i]] = id[i + 1];
        hnb[id[i + 1]] = id[i];
    }

    // di vong: ngang, doc, ngang, ...
    vector<int> cyc;
    int cur = 0;
    bool horiz = true;

    FOD(t, 0, g) {
        cyc.pb(cur);
        cur = horiz ? hnb[cur] : vnb[cur];
        horiz = !horiz;
    }

    ll area2 = 0;
    FOD(i, 0, g) {
        auto [x1, y1] = p[cyc[i]];
        auto [x2, y2] = p[cyc[(i + 1) % g]];
        area2 += x1 * y2 - x2 * y1;
    }

    if (area2 < 0) reverse(all(cyc));
    vector<array<ll, 3>> res;

    FOD(i, 0, g) {
        auto [x1, y1] = p[cyc[i]];
        auto [x2, y2] = p[cyc[(i + 1) % g]];
        if (x1 == x2) res.pb({x1, y1, y2});
    }

    return res;
}

namespace sub12 {  // moi chom 4 sao: hop cac hinh chu nhat (cay "dem phu" kinh dien)
    bool check() {
        for (auto &p : polys)
            if (p.size() != 4) return false;

        return true;
    }

    vector<ll> ys;
    vector<int> cov;
    vector<ll> len;

    void upd(int id, int l, int r, int u, int v, int val) {
        if (v < l || r < u) return;

        if (u <= l && r <= v)
            cov[id] += val;
        else {
            int mid = (l + r) >> 1;
            upd(2 * id, l, mid, u, v, val);
            upd(2 * id + 1, mid + 1, r, u, v, val);
        }

        len[id] = cov[id] > 0 ? ys[r + 1] - ys[l] : (l == r ? 0 : len[2 * id] + len[2 * id + 1]);
    }

    void solve() {
        vector<array<ll, 4>> ev;  // x, y1, y2, +-1
        for (auto &p : polys) {
            ll x1 = LLONG_MAX, x2 = LLONG_MIN, y1 = LLONG_MAX, y2 = LLONG_MIN;
            for (auto [x, y] : p) {
                x1 = min(x1, x);
                x2 = max(x2, x);
                y1 = min(y1, y);
                y2 = max(y2, y);
            }

            ev.pb({x1, y1, y2, 1});
            ev.pb({x2, y1, y2, -1});
            ys.pb(y1);
            ys.pb(y2);
        }

        sort(all(ys));
        ys.erase(unique(all(ys)), ys.end());
        int k = ys.size() - 1;

        cov.assign(4 * k + 4, 0);
        len.assign(4 * k + 4, 0);
        sort(all(ev));
        ll area = 0;

        FOD(i, 0, (int)ev.size()) {
            if (i) area += len[1] * (ev[i][0] - ev[i - 1][0]);
            int u = lower_bound(all(ys), ev[i][1]) - ys.begin(),
                v = lower_bound(all(ys), ev[i][2]) - ys.begin() - 1;

            upd(1, 0, k - 1, u, v, ev[i][3]);
        }

        cout << area << endl;
    }
}

namespace sub4 {
    vector<ll> ys;
    vector<ll> mn, lz;
    vector<ll> cntMin;

    void build(int id, int l, int r) {
        mn[id] = 0;
        lz[id] = 0;

        if (l == r) {
            cntMin[id] = ys[l + 1] - ys[l];
            return;
        }

        int mid = (l + r) >> 1;
        build(2 * id, l, mid);
        build(2 * id + 1, mid + 1, r);
        cntMin[id] = cntMin[2 * id] + cntMin[2 * id + 1];
    }

    void upd(int id, int l, int r, int u, int v, int val) {
        if (v < l || r < u) return;

        if (u <= l && r <= v) {
            mn[id] += val;
            lz[id] += val;
            return;
        }

        int mid = (l + r) >> 1;
        upd(2 * id, l, mid, u, v, val);
        upd(2 * id + 1, mid + 1, r, u, v, val);
        ll a = mn[2 * id], b = mn[2 * id + 1];

        mn[id] = min(a, b) + lz[id];
        cntMin[id] =
            (a == min(a, b) ? cntMin[2 * id] : 0) + (b == min(a, b) ? cntMin[2 * id + 1] : 0);
    }

    void solve() {
        vector<array<ll, 4>> ev;  // x, ylo, yhi, gia tri
        for (auto &p : polys)
            for (auto [x, y1, y2] : verticalEdges(p)) {
                // nguoc kim dong ho: canh di xuong la bien trai (+1), canh di len la bien phai (-1)
                ev.pb({x, min(y1, y2), max(y1, y2), y2 < y1 ? 1 : -1});
                ys.pb(y1);
                ys.pb(y2);
            }

        sort(all(ys));
        ys.erase(unique(all(ys)), ys.end());
        int k = ys.size() - 1;

        mn.assign(4 * k + 4, 0);
        lz.assign(4 * k + 4, 0);
        cntMin.assign(4 * k + 4, 0);
        build(1, 0, k - 1);
        ll total = ys.back() - ys[0];

        sort(all(ev));
        ll area = 0, covered = 0;

        for (int i = 0; i < (int)ev.size();) {
            int j = i;
            while (j < (int)ev.size() && ev[j][0] == ev[i][0]) {
                int u = lower_bound(all(ys), ev[j][1]) - ys.begin(),
                    v = lower_bound(all(ys), ev[j][2]) - ys.begin() - 1;

                upd(1, 0, k - 1, u, v, ev[j][3]);
                j++;
            }

            covered = total - (mn[1] == 0 ? cntMin[1] : 0);
            if (j < (int)ev.size()) area += covered * (ev[j][0] - ev[i][0]);
            i = j;
        }

        cout << area << endl;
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

    cin >> n >> dd;
    polys.resize(n);

    FOD(s, 0, n) {
        int g, r;
        cin >> g >> r;
        vector<pair<ll, ll>> p(g);

        for (auto &[x, y] : p) cin >> x >> y;
        polys[s] = rotatePts(p, (int)((ll)r * (dd % 4) % 360));
    }

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub12::check())
        sub12::solve();
    else
        sub4::solve();

    return 0;
}
