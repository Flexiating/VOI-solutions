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
const str NAME = "ROBOT";

// Vat can chi nam trong me cung N x N. Ngoai hop [0, N + 1]^2 robot di thang: nhay thang toi diem
// vao hop (neu co). Trong hop: mo phong tung giay, nho thoi diem gap lai trang thai (o, huong) ->
// co chu trinh thi lay S theo modulo. Khi robot roi hop thi no di thang ra xa mai mai.
int n;
ll X, Y, S;
vector<str> g;
int dx[4] = {0, -1, 0, 1}, dy[4] = {-1, 0, 1, 0};  // len, trai, xuong, phai (quay trai: d + 1)

bool blocked(ll x, ll y) {
    return x >= 1 && x <= n && y >= 1 && y <= n && g[y - 1][x - 1] == '#';
}

void stepOnce(ll &x, ll &y, int &d) {
    while (blocked(x + dx[d], y + dy[d])) d = (d + 1) % 4;
    x += dx[d];
    y += dy[d];
}

namespace sub1 {  // S <= 1e5: mo phong truc tiep
    bool check() {
        return S <= 100000;
    }

    void solve() {
        ll x = X, y = Y;
        int d = 0;
        FOR(t, 1, S) stepOnce(x, y, d);
        cout << x << " " << y << endl;
    }
}

namespace sub2 {
    bool inBox(ll x, ll y) {
        return x >= 0 && x <= n + 1 && y >= 0 && y <= n + 1;
    }

    void solve() {
        ll x = X, y = Y, s = S;
        int d = 0;

        // buoc 1: neu ngoai hop, di thang (huong len) toi hop
        if (!inBox(x, y)) {
            ll need = -1;
            if (x >= 0 && x <= n + 1 && y > n + 1)
                need = y - (n + 1);  // dang o duoi hop, di len se vao

            if (need < 0 || need > s) {
                cout << x << " " << y - s << endl;
                return;
            }

            y -= need;
            s -= need;
        }

        int W = n + 2;
        vector<int> seen((ll)W * W * 4, -1);
        ll t = 0;

        while (s > 0) {
            if (!inBox(x, y)) {
                cout << x + dx[d] * s << " " << y + dy[d] * s << endl;
                return;
            }

            ll id = ((y * W) + x) * 4 + d;
            if (seen[id] >= 0) {
                ll cyc = t - seen[id];
                s %= cyc;
                fill(all(seen), -1);
                if (s == 0) break;
            }

            seen[id] = t;
            stepOnce(x, y, d);
            t++;
            s--;
        }

        cout << x << " " << y << endl;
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

    cin >> n >> X >> Y >> S;
    g.resize(n);
    FOD(i, 0, n) cin >> g[i];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub2::solve();

    return 0;
}
