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
const str NAME = "SPECONE";

// Thu tu tin nhan tu chon -> mot nguoi tro thanh dac biet ngay khi co >= K ban (khac nhau) da dac
// biet. Lan truyen bang hang doi: khi u thanh dac biet, tang dem cua cac ban; ai dat K thi vao hang
// doi. Tap thu duoc la lon nhat (tinh chat don dieu: them nguoi dac biet chi giup nguoi khac).
int n, K, S, msg;
map<str, int> idOf;
vector<str> nameOf;

int getId(const str &s) {
    auto it = idOf.find(s);
    if (it != idOf.end()) return it->se;
    idOf[s] = nameOf.size();
    nameOf.pb(s);

    return nameOf.size() - 1;
}

vector<vector<int>> adj;
vector<int> initSp;

void output(const vector<bool> &sp) {
    vector<str> res;
    FOD(i, 0, (int)nameOf.size())
        if (sp[i]) res.pb(nameOf[i]);

    sort(all(res));
    cout << res.size() << endl;
    FOD(i, 0, (int)res.size()) cout << res[i] << (i + 1 < (int)res.size() ? " " : "");
    cout << endl;
}

namespace sub1 {  // K = 1: moi nguoi lien thong voi mot nguoi dac biet
    bool check() {
        return K == 1;
    }

    void solve() {
        vector<bool> sp(nameOf.size(), false);
        queue<int> q;

        for (int u : initSp)
            if (!sp[u]) {
                sp[u] = true;
                q.push(u);
            }

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : adj[u])
                if (!sp[v]) {
                    sp[v] = true;
                    q.push(v);
                }
        }

        output(sp);
    }
}

namespace sub3 {
    void solve() {
        int V = nameOf.size();
        vector<bool> sp(V, false);
        vector<int> cnt(V, 0);
        queue<int> q;

        for (int u : initSp)
            if (!sp[u]) {
                sp[u] = true;
                q.push(u);
            }

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : adj[u])
                if (!sp[v] && ++cnt[v] >= K) {
                    sp[v] = true;
                    q.push(v);
                }
        }

        output(sp);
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

    cin >> n >> K >> S >> msg;
    FOR(i, 1, S) {
        str s;
        cin >> s;
        initSp.pb(getId(s));
    }

    vector<pii> E;
    FOR(i, 1, msg) {
        str x, y;
        cin >> x >> y;
        int u = getId(x), v = getId(y);

        E.pb({min(u, v), max(u, v)});
    }

    sort(all(E));
    E.erase(unique(all(E)), E.end());  // tin nhan lap lai giua cung hai nguoi chi tinh mot lan
    adj.assign(nameOf.size(), {});

    for (auto [u, v] : E) {
        adj[u].pb(v);
        adj[v].pb(u);
    }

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
