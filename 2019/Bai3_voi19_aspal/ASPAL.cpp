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
const str NAME = "ASPAL";

// Day sieu doi xung do dai k: S = L + (giua) + L voi L = X + (tam) + dao(X), |X| = k / 4.
// Nen moi chu so xuat hien 4 * (so lan trong X) + 2 * [tam] + [giua] lan. Gan sieu doi xung <=> so
// du (mod 4) cua so lan xuat hien cac chu so la: k%4 = 0: toan 0; = 1: dung mot chu so du 1; = 2:
// dung mot chu so du 2; = 3: mot chu so du 3, hoac mot du 1 va mot du 2. Dem trong [1, X] bang
// digit DP; phan tu do dai L con lai: f(lop, L) = so xau do dai L co so lan xuat hien moi chu so
// dong du cho truoc, chi phu thuoc so chu so can du 0/1/2/3 (lop = (z0, z1, z2, z3), 286 lop).
str P, Q;

bool goodCounts(const array<int, 10> &c, int k) {
    vector<int> r;
    FOD(d, 0, 10)
        if (c[d] % 4) r.pb(c[d] % 4);

    sort(all(r));
    if (k % 4 == 0) return r.empty();
    if (k % 4 == 1) return r == vector<int>{1};
    if (k % 4 == 2) return r == vector<int>{2};

    return r == vector<int>{3} || r == vector<int>{1, 2};
}

bool goodStr(const str &s) {
    array<int, 10> c{};
    for (char ch : s) c[ch - '0']++;
    return goodCounts(c, s.size());
}

namespace sub1 {  // q <= 1e5
    bool check() {
        return Q.size() <= 6 && stoll(Q) <= 100000;
    }

    void solve() {
        ll p = stoll(P), q = stoll(Q), cnt = 0;
        for (ll x = p; x <= q; x++) cnt += goodStr(to_string(x));
        cout << cnt % MOD1 << endl;
    }
}

namespace sub4 {
    int idx[11][11][11][11], nc = 0;
    vector<array<int, 4>> cls;
    vector<vector<int>> f;  // f[L][lop]

    void build(int maxL) {
        memset(idx, -1, sizeof idx);
        FOR(a, 0, 10)
            FOR(b, 0, 10 - a)
                FOR(c, 0, 10 - a - b) {
                    int d = 10 - a - b - c;
                    idx[a][b][c][d] = nc++;
                    cls.pb({a, b, c, d});
                }

        vector<array<int, 4>> nxt(
            nc);  // nxt[lop][r] = lop sau khi mot chu so can du r dat mot ki tu (con can du r - 1)

        FOD(i, 0, nc)
            FOD(r, 0, 4) {
                auto z = cls[i];
                if (!z[r]) {
                    nxt[i][r] = -1;
                    continue;
                }

                z[r]--;
                z[(r + 3) % 4]++;
                nxt[i][r] = idx[z[0]][z[1]][z[2]][z[3]];
            }

        f.assign(maxL + 1, vector<int>(nc, 0));
        f[0][idx[10][0][0][0]] = 1;

        FOR(L, 1, maxL)
            FOD(i, 0, nc) {
                ll s = 0;
                FOD(r, 0, 4)
                    if (nxt[i][r] >= 0) s += (ll)cls[i][r] * f[L - 1][nxt[i][r]];

                f[L][i] = s % MOD1;
            }
    }

    // tong so xau do dai L ghep sau tien to co dem cnt, sao cho tong do dai k hop le
    ll tail(const array<int, 10> &cnt, int L, int k) {
        // can[d] = (t_d - cnt_d) mod 4, voi t la mau dich; mau co toi da 2 chu so khac 0
        array<int, 10> need;
        int z[4] = {0, 0, 0, 0};

        FOD(d, 0, 10) {
            need[d] = (4 - cnt[d] % 4) % 4;
            z[need[d]]++;
        }

        auto get = [&]() {
            return (ll)f[L][idx[z[0]][z[1]][z[2]][z[3]]];
        };

        auto shift = [&](int d, int t) {
            z[need[d]]--;
            need[d] = (need[d] + t) % 4;
            z[need[d]]++;
        };

        ll s = 0;
        int m4 = k % 4;

        if (m4 == 0)
            s = get();
        else if (m4 <= 3) {
            int one = m4;  // mot chu so du m4
            FOD(d, 0, 10) {
                shift(d, one);
                s += get();
                shift(d, 4 - one);
            }

            if (m4 == 3)
                FOD(d, 0, 10)
                    FOD(e, 0, 10)
                        if (d != e) {
                            shift(d, 1);
                            shift(e, 2);
                            s += get();
                            shift(e, 2);
                            shift(d, 3);
                        }
        }

        return s % MOD1;
    }

    ll countUpTo(const str &X) {  // so so gan sieu doi xung trong [1, X]
        int n = X.size();
        ll s = 0;
        array<int, 10> cnt{};

        FOR(k, 1, n - 1)
            FOR(d, 1, 9) {
                cnt.fill(0);
                cnt[d] = 1;
                s += tail(cnt, k - 1, k);
            }

        cnt.fill(0);
        FOD(i, 0, n) {
            int lim = X[i] - '0';
            FOD(d, (i == 0 ? 1 : 0), lim) {
                cnt[d]++;
                s += tail(cnt, n - i - 1, n);
                cnt[d]--;
            }

            cnt[lim]++;
        }

        s += goodCounts(cnt, n);
        return s % MOD1;
    }

    void solve() {
        build(max(P.size(), Q.size()));
        ll ans = (countUpTo(Q) - countUpTo(P) + goodStr(P) + MOD1) % MOD1;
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

    cin >> P >> Q;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else
        sub4::solve();

    return 0;
}
