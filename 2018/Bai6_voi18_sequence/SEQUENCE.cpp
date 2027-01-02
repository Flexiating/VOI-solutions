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
const str NAME = "SEQUENCE";

// Dat c_i = a_i - i, can day d_i = b_i - i khong giam, cuc tieu tong |c_i - d_i|.
// Slope trick: hang doi uu tien max; them c_i; neu dinh > c_i thi cong (dinh - c_i), lay dinh ra,
// them c_i lan nua. Truy vet: opt_i = dinh sau buoc i; d_N = opt_N, d_i = min(opt_i, d_{i+1}).
int n;
vector<ll> a;

void printAns(ll cost, const vector<ll> &d) {
    cout << cost << endl;
    FOD(i, 0, n) cout << d[i] + i + 1 << (i + 1 < n ? " " : "");
    cout << endl;
}

namespace sub4 {  // n <= 3000: DP O(n^2) tren cac gia tri c (gia tri toi uu luon nam trong tap c)
    bool check() {
        return n <= 3000;
    }

    void solve() {
        vector<ll> c(n);
        FOD(i, 0, n) c[i] = a[i] - (i + 1);
        vector<ll> v = c;

        sort(all(v));
        v.erase(unique(all(v)), v.end());
        int V = v.size();
        vector<vector<ll>> f(
            n, vector<ll>(V));  // f[i][j] = chi phi nho nhat cho i + 1 so dau voi d_i <= v[j]

        vector<vector<int>> arg(n, vector<int>(V));
        FOD(i, 0, n)
            FOD(j, 0, V) {
                ll here = llabs(c[i] - v[j]) + (i ? f[i - 1][j] : 0);
                if (j && f[i][j - 1] <= here) {
                    f[i][j] = f[i][j - 1];
                    arg[i][j] = arg[i][j - 1];
                } else {
                    f[i][j] = here;
                    arg[i][j] = j;
                }
            }

        vector<ll> d(n);
        int j = V - 1;

        REP(i, n - 1, 0) {
            int k = arg[i][j];
            d[i] = v[k];
            j = k;
        }

        printAns(f[n - 1][V - 1], d);
    }
}

namespace sub5 {
    void solve() {
        priority_queue<ll> pq;
        ll cost = 0;
        vector<ll> opt(n);

        FOD(i, 0, n) {
            ll c = a[i] - (i + 1);
            pq.push(c);

            if (pq.top() > c) {
                cost += pq.top() - c;
                pq.pop();
                pq.push(c);
            }

            opt[i] = pq.top();
        }

        vector<ll> d(n);
        d[n - 1] = opt[n - 1];
        REP(i, n - 2, 0) d[i] = min(opt[i], d[i + 1]);
        printAns(cost, d);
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
    a.resize(n);
    FOD(i, 0, n) cin >> a[i];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub4::check())
        sub4::solve();
    else
        sub5::solve();

    return 0;
}
