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
const str NAME = "NKMAXSEQ";

// Tong tien to S. Can max (j - i) voi S[j] - S[i] >= p. Dau trai tot chi la cac i co S[i] nho hon
// moi S truoc no (cuc tieu tien to), dau phai tot la cac j co S[j] lon hon moi S sau no. Hai con
// tro tren hai day nay. O(n).
int n;
ll p;

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<ll> S(n + 1, 0);
        FOR(i, 1, n) {
            ll a;
            cin >> a;
            S[i] = S[i - 1] + a;
        }

        vector<ll> mn(n + 1), mx(n + 1);
        mn[0] = S[0];
        FOR(i, 1, n) mn[i] = min(mn[i - 1], S[i]);
        mx[n] = S[n];
        REP(i, n - 1, 0) mx[i] = max(mx[i + 1], S[i]);
        int best = -1, i = 0, j = 0;

        while (i <= n && j <= n) {
            if (mx[j] - mn[i] >= p) {
                if (j > i) best = max(best, j - i);
                j++;
            } else
                i++;

            if (j < i) j = i;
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

    cin >> n >> p;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
