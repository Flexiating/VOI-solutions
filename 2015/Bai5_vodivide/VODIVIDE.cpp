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
const str NAME = "VODIVIDE";

// Son nhan dong co a nho hon trong moi cap. Tap S (N/2 dong cua Son) hop le <=> sap a giam dan, moi
// tien to do dai i chua <= i/2 phan tu cua S (dieu kien Hall). Tham lam: duyet theo a giam dan, o
// vi tri chan them b vao heap min, giu heap toi da i/2 phan tu (bo b nho nhat) -> tong b lon nhat.
// Bang a: gia su Vinh khong uu tien (Son lay duoc dong minh muon) - de khong noi ro.
int n;
vector<ll> a, b;

namespace sub3 {  // mot loi giai chung
    void solve() {
        vector<int> ord(n);
        iota(all(ord), 0);
        sort(all(ord), [&](int x, int y) { return a[x] != a[y] ? a[x] > a[y] : b[x] < b[y]; });
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;

        FOD(i, 0, n) {
            pq.push({b[ord[i]], ord[i]});
            while ((int)pq.size() > (i + 1) / 2) pq.pop();
        }

        vector<bool> son(n, false);
        ll total = 0;

        while (!pq.empty()) {
            son[pq.top().se] = true;
            total += pq.top().fi;
            pq.pop();
        }

        vector<int> st;
        vector<pii> pairs;

        FOD(i, 0, n) {
            int c = ord[i];
            if (son[c]) {
                pairs.pb({c, st.back()});
                st.pop_back();
            } else
                st.pb(c);
        }

        cout << total << endl;
        for (auto [s, v] : pairs) cout << s + 1 << " " << v + 1 << endl;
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
    a.resize(n);
    b.resize(n);
    for (auto &x : a) cin >> x;
    for (auto &x : b) cin >> x;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub3::solve();
    return 0;
}
