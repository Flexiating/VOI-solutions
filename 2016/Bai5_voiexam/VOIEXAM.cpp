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
const str NAME = "VOIEXAM";

// Moi bieu thuc <= 4 toan hang -> toi da 5 cach dat ngoac, moi cach cho mot gia tri (toi 1e24 ->
// __int128). Ghep cap hai phia bieu thuc - gia tri (Kuhn); du n cap thi in cach dat ngoac tuong
// ung, nguoc lai NO SOLUTION.
typedef __int128 i128;
int n;

struct Opt {
    i128 val;
    str txt;
};

vector<vector<Opt>> opts;

i128 apply(i128 a, char o, i128 b) {
    return o == '+' ? a + b : o == '-' ? a - b : a * b;
}

void build(const vector<i128> &num, const vector<str> &ns, const str &ops, int l, int r,
           vector<pair<i128, str>> &out) {
    if (l == r) {
        out.pb({num[l], ns[l]});
        return;
    }

    FOD(k, l, r) {
        vector<pair<i128, str>> L, Rr;
        build(num, ns, ops, l, k, L);
        build(num, ns, ops, k + 1, r, Rr);

        for (auto &a : L)
            for (auto &b : Rr)
                out.pb({apply(a.fi, ops[k], b.fi), "(" + a.se + ops[k] + b.se + ")"});
    }
}

vector<vector<int>> g;
vector<int> matchV, matchE;
vector<int> vis;
int visStamp = 0;

bool aug(int e) {
    for (int v : g[e])
        if (vis[v] != visStamp) {
            vis[v] = visStamp;
            if (matchV[v] < 0 || aug(matchV[v])) {
                matchV[v] = e;
                matchE[e] = v;
                return true;
            }
        }

    return false;
}

namespace sub2 {  // mot loi giai chung
    void solve() {
        vector<i128> allv;
        for (auto &o : opts)
            for (auto &x : o) allv.pb(x.val);

        sort(all(allv));
        allv.erase(unique(all(allv)), allv.end());
        g.assign(n, {});

        FOD(i, 0, n)
            for (auto &x : opts[i]) {
                int id = lower_bound(all(allv), x.val) - allv.begin();
                g[i].pb(id);
            }

        matchV.assign(allv.size(), -1);
        matchE.assign(n, -1);
        vis.assign(allv.size(), 0);

        FOD(i, 0, n) {
            ++visStamp;
            if (!aug(i)) {
                cout << "NO SOLUTION" << endl;
                return;
            }
        }

        FOD(i, 0, n) {
            i128 v = allv[matchE[i]];
            for (auto &x : opts[i])
                if (x.val == v) {
                    cout << x.txt << endl;
                    break;
                }
        }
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
    opts.resize(n);

    FOD(i, 0, n) {
        str s;
        cin >> s;
        vector<i128> num;
        vector<str> ns;
        str ops;
        str cur;

        for (char ch : s) {
            if (isdigit(ch))
                cur += ch;
            else {
                ns.pb(cur);
                i128 v = 0;
                for (char d : cur) v = v * 10 + (d - '0');
                num.pb(v);
                cur.clear();
                ops += ch;
            }
        }

        ns.pb(cur);
        {
            i128 v = 0;
            for (char d : cur) v = v * 10 + (d - '0');
            num.pb(v);
        }

        vector<pair<i128, str>> out;
        build(num, ns, ops, 0, num.size() - 1, out);
        map<i128, str> uniq;

        for (auto &[v, t] : out)
            if (!uniq.count(v)) uniq[v] = t;

        for (auto &[v, t] : uniq) opts[i].pb({v, t});
    }

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
