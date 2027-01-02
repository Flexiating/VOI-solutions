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
const str NAME = "FIBVAL";

// Not nhac = F_i mod 7, day tuan hoan chu ky P = 16 (chu ky Pisano cua 7 voi F1 = 1, F2 = 2).
// Doan ngan (L <= 400): voi moi chu ky p, tim doan dai nhat co s[i] = s[i + p]; doan tuan hoan dai
// nhat co bo p la boi cua p, >= 2p. O(L^2). Doan dai: chi chu ky boi 16 song sot (Fine-Wilf) -> dap
// an 16 * floor(L / 16) (da kiem tra trung voi cach duyet cho moi L tu 65 den 400 va moi vi tri bat
// dau).
int P;
vector<int> per;

int brute(ll u, ll v) {
    int L = v - u + 1;
    vector<int> s(L);
    FOD(i, 0, L) s[i] = per[(u - 1 + i) % P];
    int best = -1;

    FOR(p, 1, L / 2) {
        int run = 0;
        FOD(i, 0, L - p) {
            run = s[i] == s[i + p] ? run + 1 : 0;
            int len = (run + p) / p * p;
            if (len >= 2 * p) best = max(best, len);
        }
    }

    return best;
}

namespace sub2 {  // mot loi giai chung
    void solve() {
        ll u, v;
        cin >> u >> v;
        ll L = v - u + 1;

        if (L <= 400)
            cout << brute(u, v) << endl;
        else
            cout << L / 16 * 16 << endl;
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

    {
        int a = 1, b = 2;
        do {
            per
                .pb(a);

            int c2 = (a + b) % 7;
            a = b;
            b = c2;
        } while (!(a == 1 && b == 2));

        P = per.size();
    }

#ifdef SELFTEST
    FOR(L, 65, 400)
        FOR(u, 1, P) {
            int r = brute(u, u + L - 1);
            if (r != L / 16 * 16) {
                cout << "lech " << L << " " << u << " " << r << endl;
                return 0;
            }
        }

    cout << "P=" << P << " ok" << endl;
    return 0;
#endif

    int k;
    cin >> k;
    while (k--) {

#ifdef FORCE
        FORCE::solve();
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        sub2::solve();
    }

    return 0;
}
