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
const str NAME = "PAIR";

// Co dinh tong nho nhat s: x ghep duoc voi y khi x + y thuoc [s, s + d] (d <= 1).
// Moi gia tri x co toi da hai ban (s - x va s + 1 - x) -> do thi la cac duong di; chi gia tri m (2m
// = s hoac s + 1) tu ghep. Ghep tham lam tu dau la cua moi duong di (dau khong phai m) la toi uu.
// Moi cap gia tri chi thuoc toi da 2 gia tri s -> tong cong O(n^2) canh.
int n, d;
vector<ll> val;
vector<int> cnt;

namespace sub1 {  // n <= 10: thu moi cach ghep
    bool check() {
        return n <= 10;
    }

    vector<ll> a;
    int best = 0;

    void go(int mask, vector<ll> &sums) {
        if (!sums.empty()) {
            ll mn = *min_element(all(sums)), mx = *max_element(all(sums));
            if (mx - mn > d) return;
            best = max(best, (int)sums.size());
        }

        int i = 0;
        while (i < n && (mask >> i & 1)) i++;
        if (i >= n) return;
        go(mask | 1 << i, sums);  // bo i

        FOR(j, i + 1, n - 1)
            if (!(mask >> j & 1)) {
                sums.pb(a[i] + a[j]);
                go(mask | 1 << i | 1 << j, sums);
                sums.pop_back();
            }
    }

    void solve() {
        vector<ll> s;
        go(0, s);
        cout << best << endl;
    }
}

namespace sub5 {
    void solve() {
        int k = val.size();
        // moi canh (i <= j) theo tong
        vector<pair<ll, pii>> e;

        e.reserve((ll)k * (k + 1) / 2);
        FOD(i, 0, k)
            FOD(j, i, k) {
                if (i == j && cnt[i] < 2) continue;
                e.pb({val[i] + val[j], {i, j}});
            }

        sort(all(e));
        vector<int> stamp(k, -1), nb1(k), nb2(k), selfL(k), deg(k), seen(k, -1);
        int best = 0, ver = 0;
        vector<ll> cand;

        for (auto &x : e) {
            cand.pb(x.fi);
            if (d) cand.pb(x.fi - 1);
        }

        sort(all(cand));
        cand.erase(unique(all(cand)), cand.end());

        for (ll s : cand) {
            ver++;
            int lo = lower_bound(all(e), make_pair(s, pii(-1, -1))) - e.begin();
            vector<int> nodes;
            auto touch = [&](int x) {
                if (stamp[x] != ver) {
                    stamp[x] = ver;
                    deg[x] = 0;
                    selfL[x] = 0;
                    nodes.pb(x);
                }
            };

            for (int p = lo; p < (int)e.size() && e[p].fi <= s + d; p++) {
                auto [i, j] = e[p].se;
                touch(i);
                touch(j);

                if (i == j)
                    selfL[i] = 1;
                else {
                    (deg[i] == 0 ? nb1[i] : nb2[i]) = j;
                    deg[i]++;
                    (deg[j] == 0 ? nb1[j] : nb2[j]) = i;
                    deg[j]++;
                }
            }

            int tot = 0;
            // duyet tu cac dau la khong tu ghep, sau do cac dinh con lai (chi co the la dinh tu
            // ghep don le)
            for (int pass = 0; pass < 2; pass++)
                for (int x : nodes) {
                    if (seen[x] == ver) continue;
                    if (pass == 0 && !(deg[x] <= 1 && !(selfL[x] && deg[x] == 1))) continue;
                    int cur = x, prv = -1;
                    ll left = cnt[x];

                    seen[x] = ver;
                    while (true) {
                        int nx = -1;
                        if (deg[cur] >= 1 && nb1[cur] != prv)
                            nx = nb1[cur];
                        else if (deg[cur] == 2 && nb2[cur] != prv)
                            nx = nb2[cur];

                        if (nx == -1 || seen[nx] == ver) {
                            if (selfL[cur]) tot += left / 2;
                            break;
                        }

                        ll c2 = cnt[nx], p = min(left, c2);
                        tot += p;
                        left = c2 - p;
                        prv = cur;
                        cur = nx;
                        seen[cur] = ver;
                    }
                }

            best = max(best, tot);
        }

        cout << best << endl;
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

    cin >> n >> d;
    vector<ll> a(n);
    for (auto &x : a) cin >> x;
    sub1::a = a;
    sort(all(a));

    for (ll x : a) {
        if (val.empty() || val.back() != x) {
            val.pb(x);
            cnt.pb(0);
        }

        cnt.back()++;
    }

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub5::solve();

    return 0;
}
