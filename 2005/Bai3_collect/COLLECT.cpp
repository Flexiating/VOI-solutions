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
const str NAME = "COLLECT";

// Trang thai = (vang, bac, dong), moi loai 0..4 -> 125 trang thai. BFS tu bo ban dau, moi canh =
// mot lan doi hop le (du tien de dua goi, sau khi doi khong loai nao vuot 4). Khong doi tiep tu bo
// co gia tri. In cac bo co gia tri co khoang cach <= K.
int K;

namespace sub2 {  // mot loi giai chung
    void solve() {
        int z, s, m, z0, s0, m0;
        cin >> z >> s >> m >> z0 >> s0 >> m0;
        vector<array<int, 6>> rules;

        array<int, 6> r;
        while (cin >> r[0] >> r[1] >> r[2] >> r[3] >> r[4] >> r[5]) rules.pb(r);
        auto id = [](int a, int b, int c) {
            return (a * 5 + b) * 5 + c;
        };

        auto good = [&](int a, int b, int c) {
            return a >= z0 && b >= s0 && c >= m0;
        };

        vector<int> d(125, -1);
        queue<int> q;
        d[id(z, s, m)] = 0;
        q.push(id(z, s, m));

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            int a = u / 25, b = u / 5 % 5, c = u % 5;

            if (good(a, b, c) || d[u] >= K) continue;

            for (auto &x : rules) {
                if (a < x[0] || b < x[1] || c < x[2]) continue;
                int na = a - x[0] + x[3], nb = b - x[1] + x[4], nc = c - x[2] + x[5];
                if (na > 4 || nb > 4 || nc > 4) continue;
                int v = id(na, nb, nc);

                if (d[v] < 0) {
                    d[v] = d[u] + 1;
                    q.push(v);
                }
            }
        }

        vector<array<int, 4>> res;
        FOD(u, 0, 125)
            if (d[u] >= 0 && good(u / 25, u / 5 % 5, u % 5))
                res.pb({u / 25, u / 5 % 5, u % 5, d[u]});

        if (res.empty()) {
            cout << -1 << endl;
            return;
        }

        cout << res.size() << endl;
        for (auto &x : res) cout << x[0] << " " << x[1] << " " << x[2] << " " << x[3] << endl;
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

    cin >> K;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
