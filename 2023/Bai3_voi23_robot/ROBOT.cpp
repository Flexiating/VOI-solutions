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
const str NAME = "ROBOT";

// Khong co vat can nen khoang cach la Manhattan. Chi xet cac "cot co tram".
// gL_p[r] = khoang cach tu (r, p) toi tram gan nhat o cot <= p: gL_p = min(own_p, gL_truoc + khoang
// cach cot). own_p[r] <= W - 1 nen cot cach p tu W tro len khong anh huong gL_p -> moi lan doi chi
// tinh lai cac cot trong [c - W, c + W]. Giua hai cot co tram lien tiep p < q (D = q - p): o hang
// r, max_t min(x + t, y + D - t), x = gL_p[r], y = gR_q[r].
int W, n, q;
ll Lc;

int own(int mask, int r) {
    int best = 100;
    FOD(i, 0, W)
        if (mask >> i & 1) best = min(best, abs(i - r));

    return best;
}

ll pairBest(ll x, ll y, ll D) {
    if (y - x >= D) return x + D;
    if (x - y >= D) return y + D;
    return (x + y + D) / 2;
}

vector<pii> st0, qs;

namespace sub3 {  // L, N, Q <= 200: BFS nhieu nguon tren luoi moi lan
    bool check() {
        return Lc <= 200;
    }

    void solve() {
        set<pii> S(all(st0));
        auto calc = [&]() {
            vector<vector<int>> d(W, vector<int>(Lc, -1));
            queue<pii> Q;

            for (auto [r, c] : S) {
                d[r][c] = 0;
                Q.push({r, c});
            }

            int best = 0;
            while (!Q.empty()) {
                auto [r, c] = Q.front();
                Q.pop();
                best = max(best, d[r][c]);
                int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};

                FOD(k, 0, 4) {
                    int nr = r + dr[k], nc = c + dc[k];
                    if (nr >= 0 && nr < W && nc >= 0 && nc < Lc && d[nr][nc] == -1) {
                        d[nr][nc] = d[r][c] + 1;
                        Q.push({nr, nc});
                    }
                }
            }

            return best;
        };

        cout << calc() << endl;
        for (auto p : qs) {
            if (S.count(p))
                S.erase(p);
            else
                S.insert(p);

            cout << calc() << endl;
        }
    }
}

namespace sub6 {
    struct Col {
        int mask = 0;
        array<int, 15> gl{}, gr{};
        ll h = -1;
    };

    map<ll, Col> cols;
    multiset<ll> hs;

    void calcL(map<ll, Col>::iterator it) {
        Col &c = it->se;
        bool hasPrev = it != cols.begin();
        auto pv = it;

        if (hasPrev) --pv;

        FOD(r, 0, W) {
            ll v = own(c.mask, r);
            if (hasPrev) v = min(v, (ll)pv->se.gl[r] + (it->fi - pv->fi));
            c.gl[r] = v;
        }
    }

    void calcR(map<ll, Col>::iterator it) {
        Col &c = it->se;
        auto nx = next(it);
        bool hasNext = nx != cols.end();

        FOD(r, 0, W) {
            ll v = own(c.mask, r);
            if (hasNext) v = min(v, (ll)nx->se.gr[r] + (nx->fi - it->fi));
            c.gr[r] = v;
        }
    }

    void setH(map<ll, Col>::iterator it) {
        Col &c = it->se;
        if (c.h >= 0) {
            hs.erase(hs.find(c.h));
            c.h = -1;
        }

        auto nx = next(it);
        if (nx == cols.end()) return;
        ll best = 0;

        FOD(r, 0, W) best = max(best, pairBest(c.gl[r], nx->se.gr[r], nx->fi - it->fi));
        c.h = best;
        hs.insert(best);
    }

    ll answer() {
        ll best = hs.empty() ? 0 : *hs.rbegin();
        auto f = cols.begin();
        auto l = prev(cols.end());

        FOD(r, 0, W) {
            best = max(best, f->se.gr[r] + f->fi);
            best = max(best, l->se.gl[r] + Lc - 1 - l->fi);
        }  // cot danh so tu 0

        return best;
    }

    void toggle(int r, ll c) {
        auto it = cols.find(c);
        if (it == cols.end()) it = cols.insert({c, Col()}).fi;
        it->se.mask ^= 1 << r;

        if (it->se.mask == 0) {
            if (it->se.h >= 0) hs.erase(hs.find(it->se.h));
            cols.erase(it);
        }

        // gL tang dan trong [c, c + W], gR giam dan trong [c - W, c]
        for (auto j = cols.lower_bound(c); j != cols.end() && j->fi <= c + W; ++j) calcL(j);
        auto j = cols.upper_bound(c);

        while (j != cols.begin()) {
            --j;
            if (j->fi < c - W) break;
            calcR(j);
        }

        // h cua cac cot tu truoc (c - W) toi c + W
        auto s = cols.lower_bound(c - W);
        if (s != cols.begin()) --s;
        for (; s != cols.end() && s->fi <= c + W; ++s) setH(s);
    }

    void solve() {
        for (auto [r, c] : st0) cols[c].mask |= 1 << r;
        for (auto it = cols.begin(); it != cols.end(); ++it) calcL(it);

        for (auto it = cols.end(); it != cols.begin();) {
            --it;
            calcR(it);
        }

        for (auto it = cols.begin(); it != cols.end(); ++it) setH(it);
        cout << answer() << endl;

        for (auto [r, c] : qs) {
            toggle(r, c);
            cout << answer() << endl;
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

    cin >> W >> Lc >> n >> q;
    st0.resize(n);

    for (auto &[r, c] : st0) {
        cin >> r >> c;
        r--;
        c--;
    }

    qs.resize(q);
    for (auto &[r, c] : qs) {
        cin >> r >> c;
        r--;
        c--;
    }

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub3::check())
        sub3::solve();
    else
        sub6::solve();

    return 0;
}
