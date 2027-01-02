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
const str NAME = "ROBOCON";

// Hai robot phai di lien tuc. Tap o robot co the dung o dung thoi diem t: moi hang la mot bitset
// cot. Robot 1: phai (cot + 1), xuong, xuong-phai. Robot 2: trai, xuong, xuong-trai. Moi buoc O(n *
// n / 64); dung o thoi diem dau tien hai tap giao nhau.
const int MX = 512;

int n, k;

namespace sub3 {  // mot loi giai chung
    void solve() {
        vector<bitset<MX>> fr(n + 2), a(n + 2), b(n + 2), na(n + 2), nb(n + 2);
        FOR(r, 1, n)
            FOR(c, 1, n) fr[r][c] = 1;

        FOR(i, 1, k) {
            int u, v;
            cin >> u >> v;
            fr[u][v] = 0;
        }

        a[1][1] = 1;
        b[1][n] = 1;

        FOR(t, 0, 4 * n) {
            FOR(r, 1, n)
                if ((a[r] & b[r]).any()) {
                    cout << t << endl;
                    return;
                }

            FOR(r, 1, n) {
                na[r] = ((a[r] << 1) | a[r - 1] | (a[r - 1] << 1)) & fr[r];
                nb[r] = ((b[r] >> 1) | b[r - 1] | (b[r - 1] >> 1)) & fr[r];
            }

            swap(a, na);
            swap(b, nb);
        }

        cout << -1 << endl;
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

    cin >> n >> k;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub3::solve();
    return 0;
}
