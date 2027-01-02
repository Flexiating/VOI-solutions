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
const str NAME = "COMSTR";

// Moi vi tri cua F_k la ban sao cua mot vi tri trong B = v + u = S[0, m1 + m2). Cac vi tri i < |B|
// luon khop (F_k bat dau bang B). Gom cac vi tri i >= |B| theo nguon j: dat B*[j] = ch thi so loi =
// tong_j - dem_j[ch]. Khong doi: dem_j[S[j]]; doi sang chu tot nhat duoc loi dem_j[best] -
// dem_j[S[j]]. Chon toi da r vi tri co loi lon nhat.
int m, m1, m2, r;
str S;

vector<int> srcOf() {  // nguon cua tung vi tri i < m
    vector<int> prev, cur;
    FOD(i, 0, m1) prev.pb(m2 + i);
    FOD(i, 0, m2) cur.pb(i);  // F1 = u, F2 = v

    while ((int)cur.size() < m) {
        vector<int> nx = cur;
        nx.insert(nx.end(), all(prev));
        prev = cur;
        cur = nx;
    }

    cur.resize(m);
    return cur;
}

namespace sub1 {  // r = 0: dem truc tiep
    bool check() {
        return r == 0;
    }

    void solve() {
        auto src = srcOf();
        int err = 0;
        FOD(i, 0, m) err += S[i] != S[src[i]];
        cout << err << endl;
    }
}

namespace sub3 {
    void solve() {
        auto src = srcOf();
        int L = m1 + m2;
        vector<array<int, 26>> cnt(L);
        vector<int> tot(L, 0);

        FOD(i, 0, L) cnt[i].fill(0);

        FOD(i, L, m) {
            cnt[src[i]][S[i] - 'A']++;
            tot[src[i]]++;
        }

        ll err = 0;
        vector<int> gain;

        FOD(j, 0, L) {
            int keep = cnt[j][S[j] - 'A'], best = 0;
            FOD(c, 0, 26)
                if (c != S[j] - 'A') best = max(best, cnt[j][c]);

            err += tot[j] - keep;
            if (best > keep) gain.pb(best - keep);
        }

        sort(all(gain), greater<int>());
        FOD(i, 0, min(r, (int)gain.size())) err -= gain[i];
        cout << err << endl;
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

    cin >> m >> m1 >> m2 >> r >> S;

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
