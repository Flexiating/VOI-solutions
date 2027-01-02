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
const str NAME = "BONUS";

// Bai toi uu, cham theo T / G. Khong co chung minh la tot nhat.
int n, k, d, m;                 // goc trai tren nam trong [1, m] x [1, m], m = n - d + 1
ll s[105][105], val[105][105];  // val[x][y]: tong hinh vuong co goc trai tren (x, y)

void print(const vector<pii> &v) {
    cout << v.size() << endl;
    for (auto [x, y] : v) cout << x << ' ' << y << endl;
}

namespace sub1 {  // k = 1: thu moi hinh vuong
    bool check() {
        return k == 1;
    }

    void solve() {
        pii best = {1, 1};
        FOR(x, 1, m)
            FOR(y, 1, m)
                if (val[x][y] > val[best.fi][best.se]) best = {x, y};

        print({best});
    }
}

namespace full {  // Luyen kim: dat mot hinh vao cho bat ky, bo cac hinh bi de len, nhan hay khong
                  // tuy muc giam va nhiet do

    const double LIMIT = 4;  // de cho 5 giay
    int id[105][105];        // chi so hinh dang dat tai goc nay, -1 neu khong co
    vector<pii> cur, best;
    mt19937 rng(7);

    int rnd(int l, int r) {
        return l + rng() % (r - l + 1);
    }

    void removeAt(int i) {
        id[cur[i].fi][cur[i].se] = -1;
        if (i + 1 != (int)cur.size()) {
            cur[i] = cur.back();
            id[cur[i].fi][cur[i].se] = i;
        }

        cur.pop_back();
    }

    void solve() {
        ll top = 0, sum = 0, bestSum = 0;
        FOR(x, 1, m)
            FOR(y, 1, m) top = max(top, val[x][y]), id[x][y] = -1;

        double total = n <= 10 ? 0.1 : LIMIT;  // bang nho khong can chay lau
        double hot = top * 0.25, cold = top * 0.0008 + 0.05, T = hot;
        auto start = chrono::steady_clock::now();

        for (ll it = 0;; it++) {
            if (it % 256 == 0) {
                double t =
                    chrono::duration<double>(chrono::steady_clock::now() - start).count() / total;

                if (t >= 1) break;
                T = hot * pow(cold / hot, t);
            }

            int x, y, from = -1;  // from: hinh dang duoc xe dich
            if (!cur.empty() && rnd(0, 2)) {
                from = rnd(0, (int)cur.size() - 1);
                tie(x, y) = cur[from];
                int step = rnd(0, 7) ? 1 : rnd(1, d), dir = rnd(0, 3);

                if (dir == 0)
                    x += step;
                else if (dir == 1)
                    x -= step;
                else if (dir == 2)
                    y += step;
                else
                    y -= step;

                if (x < 1 || y < 1 || x > m || y > m) continue;
            } else
                x = rnd(1, m), y = rnd(1, m);

            if (id[x][y] >= 0) continue;
            vector<int> out;  // cac hinh phai bo; mot hinh chi de len toi da 4 hinh roi nhau

            FOR(i, max(1, x - d + 1), min(m, x + d - 1))
                FOR(j, max(1, y - d + 1), min(m, y + d - 1))
                    if (id[i][j] >= 0) out.pb(id[i][j]);

            if (from >= 0 && find(all(out), from) == out.end()) out.pb(from);
            if (out.empty() && (int)cur.size() == k) out.pb(rnd(0, k - 1));
            ll delta = val[x][y];

            for (int i : out) delta -= val[cur[i].fi][cur[i].se];
            if (delta < 0 && exp(delta / T) * 4294967296.0 < rng()) continue;
            sort(all(out), greater<int>());
            for (int i : out) removeAt(i);
            id[x][y] = cur.size();
            cur.pb({x, y});
            sum += delta;
            if (sum > bestSum) bestSum = sum, best = cur;
        }

        print(best);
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

    cin >> n >> k >> d;
    m = n - d + 1;

    FOR(i, 1, n)
        FOR(j, 1, n) {
            cin >> s[i][j];
            s[i][j] += s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1];
        }

    FOR(x, 1, m)
        FOR(y, 1, m)
            val[x][y] = s[x + d - 1][y + d - 1] - s[x - 1][y + d - 1] - s[x + d - 1][y - 1] +
                        s[x - 1][y - 1];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        full::solve();

    return 0;
}
