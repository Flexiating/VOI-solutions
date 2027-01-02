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
const str NAME = "CYCLE";

// Chi phi dua mot nhom K nguoi vao khoi [s, s + K - 1] tren vong tron:
// cost(s) = min_c sum_i |F_i - c|, F_i = (#nguoi o 1..i) - (#o cua khoi trong 1..i), c = trung vi
// (luong tren cung i -> i+1). Doi khoi s -> s + 1: F tang 1 tren dung K chi so [s, s + K - 1] (sai
// khac mot hang so, khong anh huong). Hai nhom doc lap: dap an = min cost_M(s) + min cost_L(t), t
// nam trong phan con lai cua vong tron.
int n, m, l;

vector<ll> costSlow(vector<int> &pos, int K) {  // O(n^2): tinh lai F moi s
    vector<int> P(n + 1, 0);
    for (int p : pos) P[p]++;
    FOR(i, 1, n) P[i] += P[i - 1];
    vector<ll> res(n + 1);

    FOR(s, 1, n) {
        vector<ll> F(n);
        FOR(i, 1, n) {
            int B = 0;  // so o cua khoi trong [1, i]
            FOD(j, 0, K) {
                int x = (s - 1 + j) % n + 1;
                if (x <= i) B++;
            }

            F[i - 1] = P[i] - B;
        }

        nth_element(F.begin(), F.begin() + n / 2, F.end());
        ll c = F[n / 2], t = 0;
        for (ll f : F) t += abs(f - c);
        res[s] = t;
    }

    return res;
}

template <class T>
struct BIT {
    int sz;
    vector<T> bit;

    void init(int n) {
        sz = n;
        bit.assign(n + 1, 0);
    }

    void UPD(int x, T val) {
        for (; x <= sz; x += x & -x) bit[x] += val;
    }

    T GET(int x) {
        if (x <= 0) return 0;
        x = min(x, sz);
        T res = 0;
        for (; x > 0; x -= x & -x) res += bit[x];

        return res;
    }
};

vector<ll> costFast(vector<int> &pos, int K) {
    vector<int> P(n + 1, 0);
    for (int p : pos) P[p]++;
    FOR(i, 1, n) P[i] += P[i - 1];
    vector<ll> key(n + 1);  // IN: key = F - s (F tu tang khi s tang); OUT: key = F

    FOR(i, 1, n) key[i] = P[i] - min(i, K);  // khoi ban dau [1, K]
    int LO = -(K + n + 3), HI = 2 * K + 3, SZ = HI - LO + 1;
    auto id = [&](ll v) {
        return (int)(v - LO + 1);
    };

    BIT<ll> cO, sO, cI, sI;
    cO.init(SZ);
    sO.init(SZ);
    cI.init(SZ);
    sI.init(SZ);
    ll totIn = 0, totOut = 0;
    vector<ll> srt;

    FOR(i, 1, n) srt.pb(key[i]);
    sort(all(srt));
    int need = (n + 1) / 2;
    ll c = srt[need - 1];

    FOR(i, 1, n) {
        if (i <= K) {
            key[i] -= 1;
            cI.UPD(id(key[i]), 1);
            sI.UPD(id(key[i]), key[i]);
            totIn += key[i];
        } else {
            cO.UPD(id(key[i]), 1);
            sO.UPD(id(key[i]), key[i]);
            totOut += key[i];
        }
    }

    vector<ll> res(n + 1);
    FOR(s, 1, n) {
        if (s > 1) {  // s - 1 -> s: phan tu s - 1 roi khoi, phan tu s + K - 1 vao khoi
            int out = s - 1, in = (s + K - 2) % n + 1;
            ll v = key[out] + s;  // gia tri that luc nay
            cI.UPD(id(key[out]), -1);
            sI.UPD(id(key[out]), -key[out]);
            totIn -= key[out];
            key[out] = v;
            cO.UPD(id(v), 1);
            sO.UPD(id(v), v);
            totOut += v;
            cO.UPD(id(key[in]), -1);
            sO.UPD(id(key[in]), -key[in]);
            totOut -= key[in];
            key[in] -= s;
            cI.UPD(id(key[in]), 1);
            sI.UPD(id(key[in]), key[in]);
            totIn += key[in];
        }

        while (cO.GET(id(c)) + cI.GET(id(c - s)) < need) c++;  // trung vi chi tang
        ll a = cO.GET(id(c)), b = sO.GET(id(c));
        ll costO = c * a - b + (totOut - b) - c * (n - K - a);
        ll t = c - s, a2 = cI.GET(id(t)), b2 = sI.GET(id(t));
        ll costI = t * a2 - b2 + (totIn - b2) - t * (K - a2);

        res[s] = costO + costI;
    }

    return res;
}

vector<int> Pm, Ql;

ll combineAns(vector<ll> &cm, vector<ll> &cl) {
    // khoi Toan bat dau s, khoi Van bat dau t thuoc [s + m, s + n - l] (vong) -> cua so truot do
    // dai n - m - l + 1
    int w = n - m - l + 1;
    vector<ll> c2(2 * n + 1);

    FOR(i, 1, n) c2[i] = c2[i + n] = cl[i];
    deque<int> dq;
    ll best = LLONG_MAX;
    int nxt = 1 + m;  // chi so tiep theo can them

    FOR(s, 1, n) {
        int lo = s + m, hi = s + m + w - 1;
        while (nxt <= hi) {
            while (!dq.empty() && c2[dq.back()] >= c2[nxt]) dq.pop_back();
            dq.pb(nxt);
            nxt++;
        }

        while (dq.front() < lo) dq.pop_front();
        best = min(best, cm[s] + c2[dq.front()]);
    }

    return best;
}

namespace sub1234 {  // n <= 5000
    bool check() {
        return n <= 5000;
    }

    void solve() {
        auto cm = costSlow(Pm, m), cl = costSlow(Ql, l);
        cout << combineAns(cm, cl) << endl;
    }
}

namespace sub6 {
    void solve() {
        auto cm = costFast(Pm, m), cl = costFast(Ql, l);
        cout << combineAns(cm, cl) << endl;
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
        cin >> n >> m >> l;
        Pm.assign(m, 0);
        Ql.assign(l, 0);
        for (int &x : Pm) cin >> x;
        for (int &x : Ql) cin >> x;

#ifdef FORCE
        FORCE::solve();
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        if (sub1234::check())
            sub1234::solve();
        else
            sub6::solve();
    }

    return 0;
}
