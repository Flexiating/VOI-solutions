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
const str NAME = "BWPOINTS";

// Moi doan den-trang co the thu lai thanh mot cap diem KE NHAU (theo thu tu tren truc) khac mau nam
// trong no.
// => chon nhieu cap ke nhau khac mau khong chung diem nhat: tham lam tu trai sang. O(n log n).
int n;

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<pair<ll, int>> p;
        FOD(i, 0, n) {
            ll x;
            cin >> x;
            p.pb({x, 0});
        }

        FOD(i, 0, n) {
            ll x;
            cin >> x;
            p.pb({x, 1});
        }

        sort(all(p));
        int k = 0;

        for (int i = 0; i + 1 < 2 * n;) {
            if (p[i].se != p[i + 1].se) {
                k++;
                i += 2;
            } else
                i++;
        }

        cout << k << endl;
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

    sub2::solve();
    return 0;
}
