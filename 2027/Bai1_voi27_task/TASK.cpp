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
const str NAME = "TASK";

// Mot ngay bat dau tu viec i lam moi viec tu i tro di them 1 lan w: tong loi nhuan = tong suf[i]
// tren cac diem bat dau.
int n, L, R;
int w[N];
ll suf[N],
    f[N];  // f[i]: tot nhat khi da lam xong i viec dau, tinh ca phan cong them cua cac viec con lai

namespace sub1 {  // R = N, w > 0: suf giam dan, nen chon that nhieu diem bat dau va that som
    bool check() {
        return R == n && *min_element(w + 1, w + n + 1) > 0;
    }

    void solve() {
        ll res = 0;
        FOR(i, 0, n / L - 1) res += suf[i * L + 1];
        cout << res << endl;
    }
}

namespace sub23 {  // O(N^2)
    bool check() {
        return n <= 2000;
    }

    void solve() {
        f[0] = 0;
        FOR(i, 1, n) {
            f[i] = LLONG_MIN;
            FOR(j, max(0, i - R), i - L)
                if (f[j] != LLONG_MIN) f[i] = max(f[i], f[j] + suf[j + 1]);
        }

        cout << f[n] << endl;
    }
}

namespace sub4 {  // Hang doi don dieu tren f[j] + suf[j + 1], i - R <= j <= i - L
    void solve() {
        deque<int> dq;
        auto val = [&](int j) {
            return f[j] + suf[j + 1];
        };

        f[0] = 0;
        FOR(i, 1, n) {
            int j = i - L;
            if (j >= 0 && f[j] != LLONG_MIN) {
                while (!dq.empty() && val(dq.back()) <= val(j)) dq.pop_back();
                dq.pb(j);
            }

            while (!dq.empty() && dq.front() < i - R) dq.pop_front();
            f[i] = dq.empty() ? LLONG_MIN : val(dq.front());
        }

        cout << f[n] << endl;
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

    cin >> n >> L >> R;
    FOR(i, 1, n) cin >> w[i];
    REP(i, n, 1) suf[i] = suf[i + 1] + w[i];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else if (sub23::check())
        sub23::solve();
    else
        sub4::solve();

    return 0;
}
