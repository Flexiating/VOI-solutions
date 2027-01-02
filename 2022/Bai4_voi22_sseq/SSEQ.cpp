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
const str NAME = "SSEQ";

// Quet b tang dan. f(a) = tong trong so cac doan co a <= L, R <= b.
// Khi b chay toi R cua doan (L, R, w): cong w cho moi a <= L. Dap so = max(0, max f) sau moi lan
// cong. (Chon a > b hoac a, b xa moi doan cho trong so 0.)
int n;
int L[MAXN], Rr[MAXN];
ll w[MAXN];

const int C = 1000000;

namespace sub2 {  // n <= 2000: thu moi a trong cac L, quet doan theo R
    bool check() {
        return n <= 2000;
    }

    void solve() {
        vector<int> ord(n);
        iota(all(ord), 1);
        sort(all(ord), [&](int x, int y) { return Rr[x] < Rr[y]; });
        ll best = 0;

        FOR(i, 1, n) {
            ll cur = 0;
            FOD(t, 0, n) {
                int j = ord[t];
                if (L[j] >= L[i]) cur += w[j];

                if (t + 1 == n || Rr[ord[t + 1]] != Rr[j])
                    best = max(best, cur);  // het nhom cung R
            }
        }

        cout << best << endl;
    }
}

namespace sub4 {
    ll mx[4 * C + 5], lz[4 * C + 5];

    void upd(int id, int l, int r, int u, int v, ll val) {
        if (v < l || r < u) return;

        if (u <= l && r <= v) {
            mx[id] += val;
            lz[id] += val;
            return;
        }

        int mid = (l + r) >> 1;
        upd(2 * id, l, mid, u, v, val);
        upd(2 * id + 1, mid + 1, r, u, v, val);
        mx[id] = max(mx[2 * id], mx[2 * id + 1]) + lz[id];
    }

    void solve() {
        vector<int> ord(n);
        iota(all(ord), 1);
        sort(all(ord), [&](int x, int y) { return Rr[x] < Rr[y]; });
        ll best = 0;

        for (int i = 0; i < n;) {
            int j = i;
            while (j < n && Rr[ord[j]] == Rr[ord[i]]) {
                upd(1, 1, C, 1, L[ord[j]], w[ord[j]]);
                j++;
            }

            best = max(best, mx[1]);
            i = j;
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
    FOR(i, 1, n) cin >> L[i] >> Rr[i] >> w[i];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub2::check())
        sub2::solve();
    else
        sub4::solve();

    return 0;
}
