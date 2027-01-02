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
const str NAME = "VODONCAY";

// L[i] / R[i]: tam do (theo hieu ung domino) khi cay i do trai / phai - tinh bang ngan xep, O(n).
// Chia day thanh cac khoi lien tiep, moi khoi do mot cay: do trai tu dau phai [a, i] can a >= L[i];
// do phai tu dau trai [j, i] can R[j] >= i. dp[i] = min so cay de do het 1..i. Phan do trai: min dp
// tren [L[i] - 1, i - 1] (ngan xep min + chat nhi phan); phan do phai: cac doan [j, R[j]] long nhau
// -> ngan xep giu min dp[j - 1]. Thu tu cua: cac cay do phai tu phai sang trai, roi cac cay do trai
// tu trai sang phai (loi giai toi uu khong co cay bi do truoc khi cua).
int n;
vector<int> h;

namespace sub3 {  // mot loi giai chung
    void solve() {
        vector<int> L(n + 1), R(n + 2), dp(n + 1), from(n + 1), typ(n + 1);
        {
            vector<int> st;
            FOR(i, 1, n) {
                int lo = max(1, i - h[i] + 1);
                while (!st.empty() && st.back() >= lo) {
                    lo = min(lo, L[st.back()]);
                    st.pop_back();
                }

                L[i] = lo;
                st.pb(i);
            }
        }

        {
            vector<int> st;
            REP(i, n, 1) {
                int hi = min(n, i + h[i] - 1);
                while (!st.empty() && st.back() <= hi) {
                    hi = max(hi, R[st.back()]);
                    st.pop_back();
                }

                R[i] = hi;
                st.pb(i);
            }
        }

        dp[0] = 0;
        vector<int> mst = {0};       // ngan xep chi so k voi dp[k] tang dan (min hau to)
        vector<pair<int, pii>> rst;  // (j, (min dp[j' - 1], j' dat min)) cac doan do phai long nhau

        FOR(i, 1, n) {
            // do phai: them j = i
            int bestV = dp[i - 1], bestJ = i;

            if (!rst.empty() && rst.back().se.fi < bestV) {
                bestV = rst.back().se.fi;
                bestJ = rst.back().se.se;
            }

            rst.pb({i, {bestV, bestJ}});
            // do trai: min dp[k], k trong [L[i] - 1, i - 1]
            int l = L[i] - 1;
            int idx = lower_bound(all(mst), l) - mst.begin();
            int k = mst[idx];
            int vL = dp[k] + 1, vR = rst.back().se.fi + 1;

            if (vL <= vR) {
                dp[i] = vL;
                typ[i] = 0;
                from[i] = k;
            } else {
                dp[i] = vR;
                typ[i] = 1;
                from[i] = rst.back().se.se;
            }

            while (!mst.empty() && dp[mst.back()] >= dp[i]) mst.pop_back();
            mst.pb(i);

            // bo cac doan do phai khong con chua i + 1
            while (!rst.empty() && R[rst.back().fi] < i + 1) rst.pop_back();
        }

        vector<int> rightCuts, leftCuts;
        int i = n;

        while (i > 0) {
            if (typ[i] == 0) {
                leftCuts.pb(i);
                i = from[i];
            } else {
                int j = from[i];
                rightCuts.pb(j);
                i = j - 1;
            }
        }

        sort(all(rightCuts), greater<int>());
        sort(all(leftCuts));
        cout << dp[n] << endl;
        bool first = true;

        for (int x : rightCuts) {
            cout << (first ? "" : " ") << x;
            first = false;
        }

        for (int x : leftCuts) {
            cout << (first ? "" : " ") << -x;
            first = false;
        }

        cout << endl;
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
    h.assign(n + 1, 0);
    FOR(i, 1, n) cin >> h[i];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub3::solve();
    return 0;
}
