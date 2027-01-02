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
const str NAME = "THREE";

// Nhan xet: tang tram t (hang r, cot c) them D: cau hinh nao phu t thi tang D, con lai giu nguyen.
// => dap an moi = max(dap an cu, X + D), X = cau hinh tot nhat chua hang r hoac cot c.
// Can bestWithRow[r] cho moi hang (va bestWithCol bang cach doi vai hang/cot).
int tc;
ll n;
int m, q;
ll Rr[MAXN], Cc[MAXN], Wt[MAXN];
int TQ[MAXN];
ll DQ[MAXN];

struct cand {
    ll val;
    int id;
};

// tinh best[r] = cau hinh tot nhat chua hang r. Dong (row) va cot (col) da nen chi so, co them
// hang/cot ao rong.
vector<ll> bestWithLine(int R, int C, vector<vector<pair<int, ll>>> &rowSt,
                        vector<vector<pair<int, ll>>> &colSt) {
    vector<ll> rowSum(R, 0), colSum(C, 0);
    FOD(r, 0, R)
        for (auto [c, w] : rowSt[r]) rowSum[r] += w, colSum[c] += w;

    auto getW = [&](int r, int c) -> ll {  // trong so tai o (r, c), 0 neu khong co
        auto it = lower_bound(all(rowSt[r]), make_pair(c, LLONG_MIN));
        return (it != rowSt[r].end() && it->fi == c) ? it->se : 0;
    };

    vector<int> sr(R), sc(C);
    iota(all(sr), 0);
    iota(all(sc), 0);
    sort(all(sr), [&](int a, int b) { return rowSum[a] > rowSum[b]; });
    sort(all(sc), [&](int a, int b) { return colSum[a] > colSum[b]; });

    // top3 hang theo rowSum - w(r, c) cho moi cot c; top2 cot theo colSum - w(r, c) cho moi hang r
    auto topK = [&](vector<int> &sorted, vector<ll> &sum, int k, function<ll(int)> pen) {
        vector<cand> res;
        int clean = 0;

        for (int x : sorted) {
            ll p = pen(x);
            res.pb({sum[x] - p, x});
            if (p == 0 && ++clean >= k) break;
        }

        sort(all(res), [&](const cand &a, const cand &b) { return a.val > b.val; });
        if ((int)res.size() > k) res.resize(k);
        return res;
    };

    vector<vector<cand>> colTop(C), rowTop(R);
    FOD(c, 0, C) {
        unordered_map<int, ll> pen;
        for (auto [r, w] : colSt[c]) pen[r] = w;
        colTop[c] = topK(sr, rowSum, 3, [&](int r) {
            auto it = pen.find(r);
            return it == pen.end() ? 0LL : it->se;
        });
    }

    FOD(r, 0, R) rowTop[r] = topK(sc, colSum, 2, [&](int c) { return getW(r, c); });
    // V1(c) = colSum + top1, V2(c) = colSum + top2, top1row(c)
    vector<ll> V1(C), V2(C);
    vector<int> t1(C);

    FOD(c, 0, C) {
        V1[c] = colSum[c] + colTop[c][0].val;
        t1[c] = colTop[c][0].id;
        V2[c] = colTop[c].size() > 1 ? colSum[c] + colTop[c][1].val : LLONG_MIN / 4;
    }

    vector<int> byV1(C);
    iota(all(byV1), 0);
    sort(all(byV1), [&](int a, int b) { return V1[a] > V1[b]; });
    vector<int> nxt(C + 1, C);  // nxt[i] = chi so dau tien > i co top1row khac byV1[i]

    REP(i, C - 2, 0) nxt[i] = (t1[byV1[i + 1]] != t1[byV1[i]]) ? i + 1 : nxt[i + 1];
    vector<vector<int>> listByTop(R);  // cac cot co top1row = r, sap theo V2 giam
    FOD(c, 0, C) listByTop[t1[c]].pb(c);
    FOD(r, 0, R) sort(all(listByTop[r]), [&](int a, int b) { return V2[a] > V2[b]; });
    vector<ll> best(R, LLONG_MIN);

    FOD(r, 0, R) {
        auto inRow = [&](int c) {
            auto it = lower_bound(all(rowSt[r]), make_pair(c, LLONG_MIN));
            return it != rowSt[r].end() && it->fi == c;
        };

        ll res = LLONG_MIN;
        // (a) 3 hang
        {
            ll s = rowSum[r];
            int k = 0;

            for (int i = 0; i < R && k < 2; i++)
                if (sr[i] != r) {
                    s += rowSum[sr[i]];
                    k++;
                }

            if (k == 2) res = max(res, s);
        }

        // (c) hang r + 2 cot
        if (rowTop[r].size() >= 2) res = max(res, rowSum[r] + rowTop[r][0].val + rowTop[r][1].val);

        // (b) hang r + hang r' + cot c'
        ll b = LLONG_MIN;

        for (auto [c, w] : rowSt[r])
            for (auto &x : colTop[c])
                if (x.id != r) {
                    b = max(b, colSum[c] - w + x.val);
                    break;
                }

        for (int i = 0; i < C;) {  // cot ngoai hang r, top1row != r: lay V1
            int c = byV1[i];
            if (inRow(c)) {
                i++;
                continue;
            }

            if (t1[c] == r) {
                i = nxt[i];
                continue;
            }

            b = max(b, V1[c]);
            break;
        }

        for (int c : listByTop[r])
            if (!inRow(c)) {
                b = max(b, V2[c]);
                break;
            }  // cot ngoai hang r, top1row = r: lay V2

        if (b > LLONG_MIN / 2) res = max(res, rowSum[r] + b);
        best[r] = res;
    }

    return best;
}

namespace sub1 {  // N <= 40: thu moi bo 3 duong (moi phuong an)
    bool check() {
        return n <= 40;
    }

    void solve() {
        map<pair<int, int>, ll> cell;
        FOR(i, 1, m) cell[{Rr[i], Cc[i]}] = Wt[i];
        auto bestAll = [&]() {
            vector<ll> rs(n + 1, 0), cs(n + 1, 0);
            for (auto [rc, w] : cell) {
                rs[rc.fi] += w;
                cs[rc.se] += w;
            }

            auto val = [&](int x) {
                return x <= n ? rs[x] : cs[x - n];
            };  // 1..n hang, n+1..2n cot

            auto inter = [&](int a, int b) -> ll {
                if ((a <= n) == (b <= n)) return 0;
                if (a > n) swap(a, b);
                auto it = cell.find({a, b - n});

                return it == cell.end() ? 0 : it->se;
            };

            ll res = 0;
            FOR(a, 1, 2 * n)
                FOR(b, a + 1, 2 * n)
                    FOR(c, b + 1, 2 * n) {
                        ll v = val(a) + val(b) + val(c) - inter(a, b) - inter(a, c) - inter(b, c);
                        res = max(res, v);
                    }

            return res;
        };

        cout << bestAll() << endl;
        FOR(j, 1, q) {
            auto key = make_pair((int)Rr[TQ[j]], (int)Cc[TQ[j]]);
            cell[key] += DQ[j];
            cout << bestAll() << endl;
            cell[key] -= DQ[j];
        }
    }
}

namespace sub6 {
    void solve() {
        vector<ll> rv, cv;
        FOR(i, 1, m) {
            rv.pb(Rr[i]);
            cv.pb(Cc[i]);
        }

        sort(all(rv));
        rv.erase(unique(all(rv)), rv.end());
        sort(all(cv));
        cv.erase(unique(all(cv)), cv.end());
        int R = rv.size() + min<ll>(3, n - (ll)rv.size()),
            C = cv.size() + min<ll>(3, n - (ll)cv.size());

        vector<vector<pair<int, ll>>> rowSt(R), colSt(C);
        vector<int> ri(m + 1), ci(m + 1);

        FOR(i, 1, m) {
            ri[i] = lower_bound(all(rv), Rr[i]) - rv.begin();
            ci[i] = lower_bound(all(cv), Cc[i]) - cv.begin();
            rowSt[ri[i]].pb({ci[i], Wt[i]});
            colSt[ci[i]].pb({ri[i], Wt[i]});
        }

        FOD(r, 0, R) sort(all(rowSt[r]));
        FOD(c, 0, C) sort(all(colSt[c]));
        auto bR = bestWithLine(R, C, rowSt, colSt);
        auto bC = bestWithLine(C, R, colSt, rowSt);
        ll ans = max(*max_element(all(bR)), *max_element(all(bC)));

        cout << ans << endl;
        FOR(j, 1, q) {
            int t = TQ[j];
            cout << max(ans, max(bR[ri[t]], bC[ci[t]]) + DQ[j]) << endl;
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

    cin >> tc;
    while (tc--) {
        cin >> n >> m >> q;
        FOR(i, 1, m) cin >> Rr[i] >> Cc[i] >> Wt[i];
        FOR(j, 1, q) cin >> TQ[j] >> DQ[j];

#ifdef FORCE
        FORCE::solve();
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        if (sub1::check())
            sub1::solve();
        else
            sub6::solve();
    }

    return 0;
}
