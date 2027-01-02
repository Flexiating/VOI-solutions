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

// dp[i] = p_i + max dp[j] (j > i) qua hai loai buoc. Duyet i tu phai sang trai.
// Buoc 1 (nhan cua j la tien to thuc su cua nhan i): trie, moi nut giu max dp cac the ben phai co
// nhan ket thuc tai do. Buoc 2 (cap may man): bestP[y] = max dp cac the ben phai co so y. Gia tri x
// bac lon (> BL) giu san H[x] = max bestP ban; gia tri bac nho duyet truc tiep. Moi lan bestP[y]
// tang thi cap nhat H cua cac ban bac lon cua y.
int n, m;
vector<str> lab;
vector<int> p;
vector<pii> prs;

namespace sub1 {  // n <= 100: O(n^2) truc tiep
    bool check() {
        return n <= 100 && m <= 100;
    }

    void solve() {
        set<pii> lucky;
        for (auto [x, y] : prs) {
            lucky.insert({x, y});
            lucky.insert({y, x});
        }

        vector<ll> dp(n);
        REP(i, n - 1, 0) {
            dp[i] = p[i];
            FOD(j, i + 1, n) {
                bool ok =
                    lab[j].size() < lab[i].size() && lab[i].compare(0, lab[j].size(), lab[j]) == 0;

                if (lucky.count({p[i], p[j]})) ok = true;
                if (ok) dp[i] = max(dp[i], p[i] + dp[j]);
            }
        }

        cout << *max_element(all(dp)) << endl;
    }
}

namespace sub3 {
    const int V = 100000;
    vector<array<int, 26>> tr;
    vector<ll> bestNode;

    int newNode() {
        array<int, 26> z;
        z.fill(0);
        tr.pb(z);
        bestNode.pb(LLONG_MIN);

        return tr.size() - 1;
    }

    void solve() {
        newNode();
        vector<int> endNode(n);

        FOD(i, 0, n) {
            int u = 0;
            for (char ch : lab[i]) {
                int c = ch - 'A';
                if (!tr[u][c]) {
                    int nn = newNode();
                    tr[u][c] = nn;
                }

                u = tr[u][c];
            }

            endNode[i] = u;
        }

        vector<vector<int>> nb(V + 1);
        {
            sort(all(prs));
            prs.erase(unique(all(prs)), prs.end());

            for (auto [x, y] : prs) {
                nb[x].pb(y);
                if (x != y) nb[y].pb(x);
            }
        }

        FOR(x, 1, V) {
            sort(all(nb[x]));
            nb[x].erase(unique(all(nb[x])), nb[x].end());
        }

        int BL = max(1, (int)sqrt((double)max(1, 2 * (int)prs.size())));
        vector<char> heavy(V + 1, 0);
        FOR(x, 1, V) heavy[x] = (int)nb[x].size() > BL;
        vector<vector<int>> heavyNb(V + 1);  // cac ban bac lon cua y

        FOR(x, 1, V)
            if (heavy[x])
                for (int y : nb[x]) heavyNb[y].pb(x);

        vector<ll> bestP(V + 1, LLONG_MIN), H(V + 1, LLONG_MIN);
        ll ans = LLONG_MIN;

        REP(i, n - 1, 0) {
            ll best = 0;
            // tien to thuc su (bo nut cuoi la chinh nhan i)
            int u = 0;
            int len = lab[i].size();

            FOD(t, 0, len - 1) {
                u = tr[u][lab[i][t] - 'A'];
                best = max(best, bestNode[u]);
            }

            int x = p[i];
            if (heavy[x])
                best = max(best, H[x]);
            else
                for (int y : nb[x]) best = max(best, bestP[y]);

            ll dp = p[i] + best;
            ans = max(ans, dp);
            bestNode[endNode[i]] = max(bestNode[endNode[i]], dp);

            if (dp > bestP[x]) {
                bestP[x] = dp;
                for (int h : heavyNb[x]) H[h] = max(H[h], dp);
            }
        }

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

    cin >> n >> m;
    lab.resize(n);
    p.resize(n);
    FOD(i, 0, n) cin >> lab[i] >> p[i];
    prs.resize(m);
    for (auto &[x, y] : prs) cin >> x >> y;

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
