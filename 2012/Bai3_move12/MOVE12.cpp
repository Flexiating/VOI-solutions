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
const str NAME = "MOVE12";

// Chat nhi phan thoi diem T. Canh sat hang i toi duoc cac cot [c_i - T/t_i, c_i + T/t_i]. Can ghep
// moi cot voi mot canh sat: duyet cot tang dan, dua cac doan co dau trai <= cot vao heap theo dau
// phai, lay doan co dau phai nho nhat (phai >= cot).
int n;
vector<ll> c, t;

bool can(ll T) {
    vector<pair<ll, ll>> seg(n);
    FOD(i, 0, n) {
        ll d = T / t[i];
        seg[i] = {max(1LL, c[i] - d), min((ll)n, c[i] + d)};
    }

    sort(all(seg));
    priority_queue<ll, vector<ll>, greater<ll>> pq;
    int p = 0;

    FOR(col, 1, n) {
        while (p < n && seg[p].fi <= col) pq.push(seg[p++].se);
        while (!pq.empty() && pq.top() < col) pq.pop();
        if (pq.empty()) return false;
        pq.pop();
    }

    return true;
}

namespace sub2 {  // mot loi giai chung
    void solve() {
        ll lo = 0, hi = (ll)n * 10000;
        while (lo < hi) {
            ll mid = (lo + hi) / 2;
            if (can(mid))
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

    cin >> n;
    c.resize(n);
    t.resize(n);
    FOD(i, 0, n) cin >> c[i] >> t[i];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
