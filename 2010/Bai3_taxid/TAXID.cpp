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
const str NAME = "TAXID";

// cnt(X, c) = so x trong [1, X] co moi chu so co so 36 < c (quy hoach dong chu so). Nhom g cua cuc
// p la g = (p + 1) / 2, gom cac so co chu so lon nhat thuoc [c_(g-1), c_g) (nhom cuoi: c = 36). Cuc
// le lay so nho thu q, cuc chan lay so lon thu q: chat nhi phan X nho nhat co cnt nhom tren [1, X]
// >= thu tu can tim. Doc cac c_i den het dong (vi du cua de chi cho 1 so du m = 5).
ll cntLe(ll X, int c) {  // so x trong [0, X] co moi chu so < c
    if (X < 0) return 0;
    vector<int> d;
    ll t = X;

    if (t == 0) d.pb(0);

    while (t > 0) {
        d.pb(t % 36);
        t /= 36;
    }

    reverse(all(d));
    ll res = 0;
    int L = d.size();
    bool tight = true;

    FOD(i, 0, L) {
        ll pw = 1;
        FOD(j, 0, L - 1 - i) pw *= c;
        ll below = min(d[i], c);

        res += below * pw;
        if (d[i] >= c) {
            tight = false;
            break;
        }
    }

    if (tight) res++;
    return res;
}

ll cntRange(ll X, int lo, int hi) {
    return (cntLe(X, hi) - 1) - (lo > 0 ? cntLe(X, lo) - 1 : 0);
}

namespace sub2 {  // mot loi giai chung
    void solve(ll n, int m, int p, ll q, vector<int> c) {
        int k = c.size(), g = (p + 1) / 2;
        int hi = g <= k ? c[g - 1] : 36, lo = (g >= 2 && k > 0) ? c[min(g - 1, k) - 1] : 0;
        ll total = cntRange(n, lo, hi), want = p % 2 == 1 ? q : total - q + 1;
        ll L = 1, R = n;

        while (L < R) {
            ll mid = L + (R - L) / 2;
            if (cntRange(mid, lo, hi) >= want)
                R = mid;
            else
                L = mid + 1;
        }

        str s;
        ll x = L;

        while (x > 0) {
            int d = x % 36;
            s += d < 10 ? char('0' + d) : char('a' + d - 10);
            x /= 36;
        }

        reverse(all(s));
        cout << s << endl;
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

    ll n, q;
    int m, p;
    cin >> n >> m >> p >> q;
    vector<int> c;
    int x;

    while (cin >> x) c.pb(x);

#ifdef FORCE
    FORCE::solve(n, m, p, q, c);
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve(n, m, p, q, c);
    return 0;
}
