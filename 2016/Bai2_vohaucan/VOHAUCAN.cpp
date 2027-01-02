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
const str NAME = "VOHAUCAN";

// Chuyen het xang qua tung doan giua hai be lien tiep (do dai d). Voi X lit o dau doan va n chuyen
// di toi: toi da min(X, nK) lit duoc cho, ton (2n - 1) d -> g(X) = max_n min(X, nK) - (2n - 1) d.
// K <= 2d: chi mot chuyen: min(X, K) - d. K > 2d: voi q = X / K, r = X % K: n = q cho qK - (2q -
// 1)d, n = q + 1 cho X - (2q + 1)d; chon n = q + 1 khi r >= 2d. Gop cac buoc co cung q (X giam deu
// (2q + 1)d) de chay nhanh; so lan doi q nho.
ll L, Q, K, Dd;

// tra ve -1 neu khong qua duoc cnt doan do dai d
ll runSegments(ll X, ll d, ll cnt) {
    if (cnt == 0) return X;
    if (K < d) return -1;

    while (cnt > 0) {
        if (X < d) return -1;

        if (K <= 2 * d || X < K) {
            if (X > K) {
                X = K - d;
                cnt--;
                continue;
            }

            // X <= K: moi doan tru d
            ll s = X / d;
            if (s < cnt) return -1;

            return X - cnt * d;
        }

        ll q = X / K, r = X % K;
        if (r >= 2 * d) {
            ll step = (2 * q + 1) * d;
            ll s = min(cnt, (r - 2 * d) / step + 1);
            X -= s * step;
            cnt -= s;
        } else {
            X = q * K - (2 * q - 1) * d;
            cnt--;
        }
    }

    return X;
}

namespace sub1 {  // L / D <= 1e4: tung doan, g tinh truc tiep theo cong thuc
    bool check() {
        return L / Dd <= 10000;
    }

    ll g(ll X, ll d) {
        if (X < d || K < d) return -1;
        if (K <= 2 * d) return min(X, K) - d;
        ll q = X / K, best = X < K ? X - d : -1;

        if (q >= 1) best = max(best, q * K - (2 * q - 1) * d);
        if (X - q * K >= d) best = max(best, X - (2 * q + 1) * d);
        return best;
    }

    void solve() {
        ll X = Q;
        FOD(i, 0, L / Dd) {
            X = g(X, Dd);
            if (X < 0) break;
        }

        if (X >= 0 && L % Dd) X = g(X, L % Dd);
        cout << X << endl;
    }
}

namespace sub2 {
    void solve() {
        ll X = runSegments(Q, Dd, L / Dd);
        if (X >= 0 && L % Dd) X = runSegments(X, L % Dd, 1);
        cout << X << endl;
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

    cin >> L >> Q >> K >> Dd;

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
