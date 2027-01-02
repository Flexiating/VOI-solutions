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
const str NAME = "LKCANDY";

// Luon co >= K ban may man <=> co nguong u: (so hop vuong >= u) + (so hop tron >= S - u) >= N + K.
// Voi moi u: hop nao nang toi nguong duoc thi co gia max(0, nguong - so keo); lay N + K gia nho
// nhat.
int n;
ll S, K;
ll x[MAXN * 2], a[MAXN * 2], y[MAXN * 2], b[MAXN * 2];

vector<ll>
candidates() {  // giua hai moc lien tiep chi phi la ham lom theo u, nen chi can thu cac moc
    vector<ll> t{0, S};
    FOR(i, 1, n)
        for (ll z : {x[i], a[i], a[i] + 1, S - y[i], S - b[i], S - b[i] - 1})
            if (0 <= z && z <= S) t.pb(z);

    sort(all(t));
    t.erase(unique(all(t)), t.end());
    return t;
}

namespace sub12 {  // N nho: voi moi moc, sap xep lai cac gia
    bool check() {
        return n <= 500;
    }

    void solve() {
        ll best = -1;
        for (ll u : candidates()) {
            vector<ll> c;
            FOR(i, 1, n) {
                if (a[i] >= u) c.pb(max(0LL, u - x[i]));
                if (b[i] >= S - u) c.pb(max(0LL, S - u - y[i]));
            }

            if ((ll)c.size() < n + K) continue;
            nth_element(c.begin(), c.begin() + (n + K - 1), c.end());
            ll sum = accumulate(c.begin(), c.begin() + (n + K), 0LL);

            if (best < 0 || sum < best) best = sum;
        }

        cout << best << endl;
    }
}

namespace sub6 {  // Quet u tang dan, giu N + K hop dang chon; moi hop vao ra heap it lan nen tong
                  // O(N log N)

    typedef priority_queue<pair<ll, int>> MaxHeap;
    typedef priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> MinHeap;

    struct Side {  // mot loai hop: v[i] keo, can nang toi nguong lim
        vector<ll> v;
        vector<char> st, low;  // st: 0 chua chon, 1 dang chon, 2 khong dung duoc; low: v[i] < lim
        MaxHeap rest;
        MinHeap used;
        ll cnt, cntLow, sumLow, lim;

        void init(ll *from, char state) {
            v.assign(from + 1, from + n + 1);
            st.assign(n, state);
            low.assign(n, 0);
            rest = MaxHeap();
            used = MinHeap();
            cnt = cntLow = sumLow = lim = 0;
        }

        void sum(int i, int d) {
            cntLow += d;
            sumLow += d * v[i];
        }

        void setLow(int i, char x) {
            if (st[i] == 1 && low[i] != x) sum(i, x ? 1 : -1);
            low[i] = x;
        }

        void setState(int i, char x) {
            int d = (x == 1) - (st[i] == 1);
            cnt += d;
            if (low[i]) sum(i, d);
            st[i] = x;
            if (x == 0) rest.push({v[i], i});
            if (x == 1) used.push({v[i], i});
        }

        ll cheapest() {
            while (!rest.empty() && st[rest.top().se] != 0) rest.pop();
            return rest.empty() ? LLONG_MAX : lim - rest.top().fi;
        }

        ll dearest() {
            while (!used.empty() && st[used.top().se] != 1) used.pop();
            return used.empty() ? LLONG_MIN : lim - used.top().fi;
        }

        void take() {
            int i = rest.top().se;
            rest.pop();
            setState(i, 1);
        }

        void drop() {
            int i = used.top().se;
            used.pop();
            setState(i, 0);
        }

        ll cost() {
            return cntLow * lim - sumLow;
        }
    } P, Q;

    vector<int> order(ll *v, bool up) {
        vector<pair<ll, int>> t(n);
        FOD(i, 0, n) t[i] = {up ? v[i + 1] : -v[i + 1], i};
        sort(all(t));
        vector<int> o(n);

        FOD(i, 0, n) o[i] = t[i].se;
        return o;
    }

    void solve() {
        P.init(x, 2);
        Q.init(y, 2);
        FOD(i, 0, n) P.setState(i, 0), Q.low[i] = 1;
        vector<int> ox = order(x, true), oa = order(a, true), oy = order(y, false),
                    ob = order(b, false);

        int ix = 0, ia = 0, iy = 0, ib = 0, kx = 0,
            ka = 0;  // kx, ka: moc da thu; ix, ia: hop da xu ly (< u)

        ll best = -1;
        while (true) {
            ll u = LLONG_MAX;  // chi phi cua mot cach chon la ham loi theo u, be nhat tai x, a, S -
                               // y hoac S - b

            if (kx < n) u = min(u, x[ox[kx] + 1]);
            if (ka < n) u = min(u, a[oa[ka] + 1]);
            if (iy < n) u = min(u, S - y[oy[iy] + 1]);
            if (ib < n) u = min(u, S - b[ob[ib] + 1]);
            if (u == LLONG_MAX) break;
            P.lim = u;
            Q.lim = S - u;
            while (kx < n && x[ox[kx] + 1] <= u) kx++;
            while (ka < n && a[oa[ka] + 1] <= u) ka++;
            while (ix < n && x[ox[ix] + 1] < u) P.setLow(ox[ix++], 1);
            while (iy < n && y[oy[iy] + 1] >= S - u) Q.setLow(oy[iy++], 0);
            while (ia < n && a[oa[ia] + 1] < u) P.setState(oa[ia++], 2);
            while (ib < n && b[ob[ib] + 1] >= S - u) Q.setState(ob[ib++], 0);

            while (true) {
                ll cp = P.cheapest(), cq = Q.cheapest();
                if (min(cp, cq) == LLONG_MAX) break;

                if (P.cnt + Q.cnt == n + K) {
                    ll dp = P.dearest(), dq = Q.dearest();
                    if (max(dp, dq) <= min(cp, cq)) break;

                    if (dp >= dq)
                        P.drop();
                    else
                        Q.drop();
                }

                if (cp <= cq)
                    P.take();
                else
                    Q.take();
            }

            if (P.cnt + Q.cnt < n + K) continue;
            ll sum = P.cost() + Q.cost();
            if (best < 0 || sum < best) best = sum;
        }

        cout << best << endl;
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
        cin >> n >> S >> K;
        FOR(i, 1, n) cin >> x[i] >> a[i] >> y[i] >> b[i];

#ifdef FORCE
        FORCE::solve();
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        if (sub12::check())
            sub12::solve();
        else
            sub6::solve();
    }

    return 0;
}
