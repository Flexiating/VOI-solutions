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
const str NAME = "CROSS12";

// Thoi gian qua cau cua tung nguoi chi phu thuoc r (<= 100 gia tri): tham lam nhay xa nhat toi doan
// tot. Chieu ve doi xung. Roi la bai toan qua cau co den pin kinh dien: sap thoi gian tang dan t1
// <= t2 <= ...; khi con > 3 nguoi, dua hai nguoi cham nhat qua bang min(t1 + 2 t2 + tn, 2 t1 +
// t(n-1) + tn).
int n, m;

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<int> r(n);
        for (auto &x : r) cin >> x;
        str s;
        cin >> s;
        vector<char> ok(m + 2, 1);

        FOR(i, 1, m) ok[i] = s[i - 1] == '0';
        vector<ll> tr(101, -1);

        FOR(R, 1, 100) {
            int p = 0;
            ll steps = 0;
            bool good = true;

            while (p < m + 1) {
                int q = min(m + 1, p + R);
                while (q > p && !ok[q]) q--;

                if (q == p) {
                    good = false;
                    break;
                }

                p = q;
                steps++;
            }

            tr[R] = good ? steps : (ll)4e12;
        }

        vector<ll> t(n);
        FOD(i, 0, n) t[i] = tr[r[i]];
        sort(all(t));
        ll ans = 0;
        int k = n;

        while (k > 3) {
            ans += min(t[0] + 2 * t[1] + t[k - 1], 2 * t[0] + t[k - 2] + t[k - 1]);
            k -= 2;
        }

        if (k == 3)
            ans += t[0] + t[1] + t[2];
        else if (k == 2)
            ans += t[1];
        else
            ans += t[0];

        cout << ans << endl;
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

    cin >> n >> m;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
