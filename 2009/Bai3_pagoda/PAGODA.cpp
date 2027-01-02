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
const str NAME = "PAGODA";

// Can hoan vi X cua cac chu so C: X > Mx = max(A, B) (so tu trai) va X <_phai V (so tu phai sang, V
// = dao cua min(dao A, dao B)). X nho nhat => tien to chung voi Mx dai nhat: thu i tu n-1 ve 0, chu
// so d > Mx[i] nho nhat sao cho phan con lai [i+1, n-1] (tap chu so R) xep duoc thoa dieu kien
// phai. Kiem tra nhanh: (a) ton tai j, e < V[j] voi V[j+1..] + e nam trong R - voi moi e chi can j
// lon nhat co V[j] > e; (b) R dung bang V[i+1..] va phan truoc thua nho hon tu phai. Dung khoi nho
// nhat: ung vien j = [sap tang phan con lai] + e (lon nhat < V[j]) + V[j+1..]; so sanh cac ung vien
// theo tung manh (chuoi chu so giong nhau / doan cua V) voi bam de tim LCP.
int n;
str A, B, Cs;
typedef unsigned long long ull;

const ull MOD = (1ULL << 61) - 1;

ull mulm(ull a, ull b) {
    __uint128_t r = (__uint128_t)a * b;
    ull lo = (ull)(r & MOD) + (ull)(r >> 61);
    return lo >= MOD ? lo - MOD : lo;
}

vector<int> V;
vector<ull> H, PW;
vector<int> runV;

ull sub(int s, int len) {
    ull r = H[s + len] + MOD - mulm(H[s], PW[len]);
    return r >= MOD ? r - MOD : r;
}

int lcpV(int a, int b, int lim) {
    int lo = 0, hi = lim;
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        if (sub(a, mid) == sub(b, mid))
            lo = mid;
        else
            hi = mid - 1;
    }

    return lo;
}

struct Piece {
    int type, d, start, len;
};  // type 0: chu so d lap len lan; type 1: V[start .. start+len-1]

int charAt(const Piece &p, int off) {
    return p.type == 0 ? p.d : V[p.start + off];
}

int cmpPieces(const vector<Piece> &X, const vector<Piece> &Y) {
    int a = 0, ao = 0, b = 0, bo = 0;
    while (a < (int)X.size() && b < (int)Y.size()) {
        const Piece &p = X[a], &q = Y[b];
        int r = min(p.len - ao, q.len - bo), l;

        if (p.type == 0 && q.type == 0)
            l = p.d == q.d ? r : 0;
        else if (p.type == 0) {
            int s = q.start + bo;
            l = V[s] == p.d ? min(r, runV[s]) : 0;
        } else if (q.type == 0) {
            int s = p.start + ao;
            l = V[s] == q.d ? min(r, runV[s]) : 0;
        } else
            l = lcpV(p.start + ao, q.start + bo, r);

        if (l < r) {
            int x = charAt(p, ao + l), y = charAt(q, bo + l);
            return x < y ? -1 : 1;
        }

        ao += r;
        bo += r;

        if (ao == p.len) {
            a++;
            ao = 0;
        }

        if (bo == q.len) {
            b++;
            bo = 0;
        }
    }

    return 0;
}

namespace sub2 {  // mot loi giai chung
    void solve() {
        str Mx = max(A, B);
        str ra(A.rbegin(), A.rend()), rb(B.rbegin(), B.rend());
        str W = min(ra, rb);

        V.resize(n);
        FOD(i, 0, n) V[i] = W[n - 1 - i] - '0';
        vector<int> M(n);

        FOD(i, 0, n) M[i] = Mx[i] - '0';
        H.assign(n + 1, 0);
        PW.assign(n + 1, 1);

        FOD(i, 0, n) {
            H[i + 1] = (mulm(H[i], 1000003) + V[i] + 1) % MOD;
            PW[i + 1] = mulm(PW[i], 1000003);
        }

        runV.assign(n + 1, 0);
        REP(i, n - 1, 0) runV[i] = (i + 1 < n && V[i + 1] == V[i]) ? runV[i + 1] + 1 : 1;
        array<int, 10> cntC{};
        for (char ch : Cs) cntC[ch - '0']++;
        vector<array<int, 10>> cntM(n + 1), S(n + 1);

        cntM[0].fill(0);
        FOD(i, 0, n) {
            cntM[i + 1] = cntM[i];
            cntM[i + 1][M[i]]++;
        }

        S[n].fill(0);
        S[n - 1].fill(0);

        REP(j, n - 2, 0) {
            S[j] = S[j + 1];
            S[j][V[j + 1]]++;
        }  // S[j] = dem V[j+1..n-1]

        vector<char> rl(n + 1, 0);
        FOR(i, 1, n) rl[i] = M[i - 1] < V[i - 1] || (M[i - 1] == V[i - 1] && rl[i - 1]);
        array<int, 10> jLast;

        FOD(e, 0, 10) {
            jLast[e] = -1;
            REP(j, n - 1, 0)
                if (V[j] > e) {
                    jLast[e] = j;
                    break;
                }
        }

        auto le = [&](const array<int, 10> &a, const array<int, 10> &b) {
            FOD(x, 0, 10)
                if (a[x] > b[x]) return false;

            return true;
        };

        REP(i, n - 1, 0) {
            array<int, 10> base;
            bool okp = true;

            FOD(x, 0, 10) {
                base[x] = cntC[x] - cntM[i][x];
                if (base[x] < 0) okp = false;
            }

            if (!okp) continue;

            FOR(d, M[i] + 1, 9) {
                if (!base[d]) continue;
                array<int, 10> Rm = base;
                Rm[d]--;
                bool feasA = false;

                FOD(e, 0, 10) {
                    int j = jLast[e];
                    if (j < i + 1) continue;
                    array<int, 10> need = S[j];
                    need[e]++;

                    if (le(need, Rm)) {
                        feasA = true;
                        break;
                    }
                }

                bool feasB = Rm == S[i] && (d < V[i] || (d == V[i] && rl[i]));
                if (!feasA && !feasB) continue;

                // dung khoi nho nhat
                int L = n - 1 - i;
                vector<Piece> best;
                bool has = false;

                if (feasB) {
                    if (L > 0) best = {{1, 0, i + 1, L}};
                    has = true;
                }

                FOR(j, i + 1, n - 1) {
                    if (!le(S[j], Rm)) continue;
                    array<int, 10> rest = Rm;
                    FOD(x, 0, 10) rest[x] -= S[j][x];
                    int e = -1;

                    REP(x, V[j] - 1, 0)
                        if (rest[x] > 0) {
                            e = x;
                            break;
                        }

                    if (e < 0) continue;
                    rest[e]--;
                    vector<Piece> c;

                    FOD(x, 0, 10)
                        if (rest[x]) c.pb({0, x, 0, rest[x]});

                    c.pb({0, e, 0, 1});
                    if (n - 1 - j > 0) c.pb({1, 0, j + 1, n - 1 - j});

                    if (!has || cmpPieces(c, best) < 0) {
                        best = c;
                        has = true;
                    }
                }

                str out = Mx.substr(0, i);
                out += char('0' + d);

                for (auto &p : best) {
                    if (p.type == 0)
                        out += str(p.len, char('0' + p.d));
                    else
                        FOD(x, 0, p.len) out += char('0' + V[p.start + x]);
                }

                cout << out << endl;
                return;
            }
        }

        cout << -1 << endl;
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

    cin >> n >> A >> B >> Cs;

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    sub2::solve();
    return 0;
}
