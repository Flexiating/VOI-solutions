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
const str NAME = "VOITSORT";

// Thu tu sau cua cay Cartesian (max) = phep sap xep bang mot ngan xep. TSort <=> sap duoc bang ngan
// xep <=> tranh mau 231. Dem hoan vi TSort nho hon sigma (theo tu dien): duyet tien to; trang thai
// = ngan xep + so da xuat o. So cach hoan thanh = tich Catalan(so chua dung trong moi khe giua cac
// phan tu ngan xep). Phan tu ke tiep chi co the nam trong khe chua gia tri chua dung nho nhat. Dap
// an <= k nen tinh moi thu theo mod 2^64 (unsigned tran so tu nhien) la dung.
typedef unsigned long long ull;
int n;
ll k;
vector<int> p;

bool tsort(const vector<int> &q) {
    vector<int> st;
    int o = 0;

    for (int x : q) {
        while (!st.empty() && st.back() < x) {
            if (st.back() != o + 1) return false;
            o++;
            st.pop_back();
        }

        st.pb(x);
    }

    while (!st.empty()) {
        if (st.back() != o + 1) return false;
        o++;
        st.pop_back();
    }

    return true;
}

namespace sub1 {  // n, k <= 1000: duyet tung hoan vi
    bool check() {
        return k <= 1000;
    }

    void solve() {
        vector<int> q = p;
        ll cnt = 0;

        FOR(t, 1, k) {
            cnt += tsort(q);
            if (!next_permutation(all(q))) break;
        }

        cout << cnt << endl;
    }
}

namespace sub3 {  // dem theo tien to
    vector<ull> cat;

    ull countLess(const vector<int> &s) {
        vector<bool> seen(n + 2, false);
        vector<int> st;
        int o = 0;

        ull res = 0;
        FOD(i, 0, n) {
            int v = 1;
            while (seen[v]) v++;  // gia tri chua dung nho nhat (O(n) moi buoc la du)
            int lo = o, hi = n + 1;

            for (int x : st) {
                if (x < v)
                    lo = max(lo, x);
                else
                    hi = min(hi, x);
            }

            // tich Catalan cua cac khe phia tren hi
            ull P = 1;
            {
                vector<int> big;
                for (int x : st)
                    if (x > hi) big.pb(x);

                sort(all(big));
                int prev = hi;

                for (int x : big) {
                    int g = 0;
                    FOD(y, prev + 1, x) g += !seen[y];
                    P *= cat[g];
                    prev = x;
                }

                int g = 0;
                FOR(y, prev + 1, n) g += !seen[y];
                if (hi <= n) P *= cat[g];
            }

            int G = 0;
            FOD(y, lo + 1, hi) G += !seen[y];
            int a = 0;

            FOD(y, lo + 1, hi) {
                if (seen[y]) continue;
                if (y >= s[i]) break;
                res += P * cat[a] * cat[G - 1 - a];
                a++;
            }

            int x = s[i];
            if (!(lo < x && x < hi)) return res;  // tien to khong con hop le

            while (!st.empty() && st.back() < x) {
                o++;
                st.pop_back();
            }

            st.pb(x);
            seen[x] = true;
        }

        return res;
    }

    void solve() {
        cat.assign(n + 2, 0);
        cat[0] = 1;

        FOR(i, 1, n + 1)
            FOD(j, 0, i) cat[i] += cat[j] * cat[i - 1 - j];

        vector<int> e = p;
        FOD(t, 1, k) {
            vector<int> keep = e;
            if (!next_permutation(all(e))) {
                e = keep;
                break;
            }
        }

        ull ans = countLess(e) + (tsort(e) ? 1 : 0) - countLess(p);
        cout << ans << endl;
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
    p.resize(n);
    for (auto &x : p) cin >> x;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub3::solve();

    return 0;
}
