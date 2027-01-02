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
const str NAME = "QBMSEQ";

// u_k = k(k+1)/2 (so tam giac): x la so tam giac <=> 8x + 1 la so chinh phuong. Tim doan lien tiep
// khong giam dai nhat chi gom so tam giac. O(n).
int n;

bool tri(ll x) {
    ll s = sqrtl((long double)(8 * x + 1));
    while (s * s > 8 * x + 1) s--;
    while ((s + 1) * (s + 1) <= 8 * x + 1) s++;

    return s * s == 8 * x + 1;
}

namespace sub1 {  // mot loi giai chung
    void solve() {
        int best = 0, cur = 0;
        ll prev = -1;

        FOR(i, 1, n) {
            ll a;
            cin >> a;

            if (!tri(a)) {
                cur = 0;
                prev = -1;
                continue;
            }

            cur = (prev >= 0 && a >= prev) ? cur + 1 : 1;
            prev = a;
            best = max(best, cur);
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

    cin >> n;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub1::solve();
    return 0;
}
