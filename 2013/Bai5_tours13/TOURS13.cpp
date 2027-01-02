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
const str NAME = "TOURS13";

// Hanh trinh re nhat qua i = min( dist(i -> u) + c(u, i) ) tren moi canh u -> i.
// Dijkstra tu tung dinh (do thi luu dang CSR cho nhanh): O(n * m log m).
static char buf[1 << 25];
int bufLen = 0, bufPos = 0;

inline int gc() {
    if (bufPos == bufLen) {
        bufLen = fread(buf, 1, sizeof(buf), stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }

    return buf[bufPos++];
}

inline ll rd() {
    int c = gc();
    while (c < '0' || c > '9') c = gc();
    ll x = 0;

    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }

    return x;
}

const ll INFLL = 4e18;

int n, m;

namespace sub3 {  // mot loi giai chung
    void solve(str &out) {
        vector<int> eu(m), ev(m);
        vector<ll> ec(m);
        vector<int> st(n + 2, 0);

        FOD(i, 0, m) {
            eu[i] = rd();
            ev[i] = rd();
            ec[i] = rd();
            st[eu[i] + 1]++;
        }

        FOR(i, 1, n) st[i + 1] += st[i];
        vector<int> to(m);
        vector<ll> w(m);

        {
            vector<int> pos(st.begin(), st.end());
            FOD(i, 0, m) {
                int p = pos[eu[i]]++;
                to[p] = ev[i];
                w[p] = ec[i];
            }
        }

        vector<ll> dist(n + 1);
        FOR(s, 1, n) {
            fill(all(dist), INFLL);
            dist[s] = 0;
            ll best = INFLL;
            priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;

            pq.push({0, s});
            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();
                if (d != dist[u]) continue;
                if (d >= best) break;

                FOD(p, st[u], st[u + 1]) {
                    int v = to[p];
                    ll nd = d + w[p];

                    if (v == s) {
                        best = min(best, nd);
                        continue;
                    }

                    if (nd < dist[v] && nd < best) {
                        dist[v] = nd;
                        pq.push({nd, v});
                    }
                }
            }

            out += to_string(best == INFLL ? -1 : best);
            out += '\n';
        }
    }
}

int main() {
    if (fopen((NAME + ".inp").c_str(), "r")) {
        freopen((NAME + ".inp").c_str(), "r", stdin);
        freopen((NAME + ".out").c_str(), "w", stdout);
    }

    int T = rd();
    str out;

    while (T--) {
        n = rd();
        m = rd();

#ifdef FORCE
        FORCE::solve(out);
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        sub3::solve(out);
    }

    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
