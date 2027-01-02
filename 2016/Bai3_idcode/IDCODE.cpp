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
const str NAME = "IDCODE";

// Danh so lai: moi dinh chua co dinh mang nhan = day tang dan cac dinh da co dinh ke voi no. Luon
// co dinh dinh co nhan nho nhat (tien to dung truoc). Cac nhan tao thanh cay trie; thu tu tu dien =
// thu tu duyet tien thu tu, con xep theo khoa tang dan. Khi co dinh u (so lon nhat hien tai): dinh
// v chua co dinh ke u chuyen tu nut C sang con moi (C, u) - con cuoi cung cua C; dinh chua co nhan
// vao nut (u) - con cuoi cua goc. Tim nut khac rong dau tien theo tien thu tu: di tu goc, o moi nut
// nhay toi con dau tien con dinh trong cay con (con tro chi tang). Tong chi phi O(n + m) vi do sau
// = do dai nhan.
int n, m;
vector<vector<int>> adj;

namespace sub3 {  // mot loi giai chung
    void solve() {
        vector<int> par, firstIdx, subCnt, stampOf, childAt;
        vector<vector<int>> kids, mem;
        auto newNode = [&](int p) {
            par.pb(p);
            firstIdx.pb(0);
            subCnt.pb(0);
            stampOf.pb(0);
            childAt.pb(-1);
            kids.pb({});
            mem.pb({});
            int id = par.size() - 1;

            if (p >= 0) kids[p].pb(id);
            return id;
        };

        vector<int> cls(n + 1, -1), pos(n + 1, -1), newId(n + 1, 0);
        auto removeFrom = [&](int v) {
            int c = cls[v];
            auto &M = mem[c];
            int p = pos[v];

            M[p] = M.back();
            pos[M[p]] = p;
            M.pop_back();
            cls[v] = -1;
        };

        auto addTo = [&](int v, int c) {
            cls[v] = c;
            pos[v] = mem[c].size();
            mem[c].pb(v);
        };

        int root = newNode(-1);
        int first = newNode(root);
        addTo(1, first);
        subCnt[first] = 1;
        subCnt[root] = 1;

        FOR(step, 1, n) {
            int c = root;
            while (mem[c].empty()) {
                while (subCnt[kids[c][firstIdx[c]]] == 0) firstIdx[c]++;
                c = kids[c][firstIdx[c]];
            }

            int u = mem[c].back();
            removeFrom(u);
            newId[u] = step;
            for (int x = c; x >= 0; x = par[x]) subCnt[x]--;
            int rootChild = -1;

            for (int v : adj[u]) {
                if (newId[v]) continue;

                if (cls[v] < 0) {
                    if (rootChild < 0) rootChild = newNode(root);
                    addTo(v, rootChild);
                    subCnt[rootChild]++;
                    subCnt[root]++;
                    continue;
                }

                int C = cls[v];
                if (C == rootChild) continue;

                if (stampOf[C] != step) {
                    stampOf[C] = step;
                    childAt[C] = newNode(C);
                    stampOf.back() = step;
                }

                int nc = childAt[C];
                if (C == nc) continue;
                removeFrom(v);
                addTo(v, nc);
                subCnt[nc]++;  // cay con cua C khong doi
            }
        }

        FOR(i, 1, n) cout << newId[i] << (i < n ? " " : "");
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

    cin >> n >> m;
    adj.assign(n + 1, {});

    FOR(i, 1, m) {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    FOR(i, 1, n) {
        sort(all(adj[i]));
        adj[i].erase(unique(all(adj[i])), adj[i].end());
    }

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub3::solve();
    return 0;
}
