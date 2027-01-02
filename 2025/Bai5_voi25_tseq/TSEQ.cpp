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
const str NAME = "TSEQ";

// B gom cac doan so lien tiep [lo, lo + len - 1]. Treap an (theo vi tri) moi nut la mot doan, co
// con tro cha de tim vi tri cua gia tri X (map: dau doan -> nut).
int q;
int typ[MAXN * 5];
ll P1[MAXN * 5], P2[MAXN * 5];

ll segSum(ll lo, ll len) {
    return (2 * lo + len - 1) * len / 2;
}

namespace sub1 {  // Q, K <= 500: mo phong truc tiep bang vector
    bool check() {
        if (q > 500) return false;

        FOR(i, 1, q)
            if (typ[i] == 1 && P2[i] > 500) return false;

        return true;
    }

    void solve() {
        vector<ll> B = {0};
        ll nxt = 1;

        FOR(i, 1, q) {
            if (typ[i] == 3) {
                ll s = 0;
                FOR(j, P1[i], P2[i]) s += B[j - 1];
                cout << s << endl;
                continue;
            }

            int p = find(all(B), P1[i]) - B.begin();
            if (typ[i] == 1) {
                vector<ll> add;
                FOR(j, 1, P2[i]) add.pb(nxt++);
                B.insert(B.begin() + p + 1, all(add));
            } else
                B.erase(B.begin() + p + 1, B.begin() + p + 1 + P2[i]);
        }
    }
}

namespace sub2 {  // Q <= 5000: danh sach cac doan, moi thao tac O(Q)
    bool check() {
        return q <= 5000;
    }

    void solve() {
        vector<pair<ll, ll>> seg = {{0, 1}};
        ll nxt = 1;  // (lo, len)
        auto cutAfter =
            [&](ll x) {  // cat sao cho x la phan tu cuoi cua mot doan, tra ve chi so doan do
                FOD(i, 0, (int)seg.size()) {
                    auto [lo, len] = seg[i];
                    if (lo <= x && x < lo + len) {
                        if (x < lo + len - 1) {
                            seg[i].se = x - lo + 1;
                            seg.insert(seg.begin() + i + 1, {x + 1, lo + len - 1 - x});
                        }

                        return i;
                    }
                }

                return -1;
            };

        FOR(i, 1, q) {
            if (typ[i] == 1) {
                int id = cutAfter(P1[i]);
                seg.insert(seg.begin() + id + 1, {nxt, P2[i]});
                nxt += P2[i];
            } else if (typ[i] == 2) {
                int id = cutAfter(P1[i]);
                ll h = P2[i];

                while (h > 0) {
                    auto &[lo, len] = seg[id + 1];
                    if (len <= h) {
                        h -= len;
                        seg.erase(seg.begin() + id + 1);
                    } else {
                        lo += h;
                        len -= h;
                        h = 0;
                    }
                }
            } else {
                ll L = P1[i], R = P2[i], pos = 0, s = 0;
                for (auto [lo, len] : seg) {  // giao [pos + 1, pos + len] voi [L, R]
                    ll a = max(L, pos + 1), b = min(R, pos + len);
                    if (a <= b) s += segSum(lo + (a - pos - 1), b - a + 1);
                    pos += len;
                }

                cout << s << endl;
            }
        }
    }
}

namespace sub5 {
    struct node {
        ll lo, len, sz, sum;
        unsigned pr;
        node *l, *r, *p;
    };

    mt19937 rng(12345);

    node *newNode(ll lo, ll len) {
        return new node{lo, len, len, segSum(lo, len), (unsigned)rng(), nullptr, nullptr, nullptr};
    }

    ll SZ(node *t) {
        return t ? t->sz : 0;
    }

    ll SUM(node *t) {
        return t ? t->sum : 0;
    }

    void upd(node *t) {
        if (!t) return;
        t->sz = SZ(t->l) + SZ(t->r) + t->len;
        t->sum = SUM(t->l) + SUM(t->r) + segSum(t->lo, t->len);
        if (t->l) t->l->p = t;
        if (t->r) t->r->p = t;
    }

    map<ll, node *> where;  // dau doan -> nut

    node *merge(node *a, node *b) {
        if (!a || !b) return a ? a : b;

        if (a->pr > b->pr) {
            a->r = merge(a->r, b);
            upd(a);
            return a;
        }

        b->l = merge(a, b->l);
        upd(b);
        return b;
    }

    void split(node *t, ll k, node *&a, node *&b) {  // a = k phan tu dau
        if (!t) {
            a = b = nullptr;
            return;
        }

        ll ls = SZ(t->l);
        if (k <= ls) {
            split(t->l, k, a, t->l);
            upd(t);
            b = t;
        } else if (k >= ls + t->len) {
            split(t->r, k - ls - t->len, t->r, b);
            upd(t);
            a = t;
        } else {  // cat ngang doan cua nut t
            ll c = k - ls;
            node *u = newNode(t->lo + c, t->len - c);
            where[u->lo] = u;
            t->len = c;
            node *R0 = t->r;
            t->r = nullptr;
            if (R0) R0->p = nullptr;
            upd(t);
            a = t;
            b = merge(u, R0);
        }

        if (a) a->p = nullptr;
        if (b) b->p = nullptr;
    }

    ll posOf(ll x) {  // vi tri (1-indexed) cua gia tri x
        node *t = prev(where.upper_bound(x))->se;
        ll res = SZ(t->l) + (x - t->lo) + 1;

        while (t->p) {
            if (t->p->r == t) res += SZ(t->p->l) + t->p->len;
            t = t->p;
        }

        return res;
    }

    void eraseAll(node *t) {
        if (!t) return;
        where.erase(t->lo);
        eraseAll(t->l);
        eraseAll(t->r);
        delete t;
    }

    void solve() {
        node *root = newNode(0, 1);
        where[0] = root;
        ll nxt = 1;

        FOR(i, 1, q) {
            node *a, *b, *c;
            if (typ[i] == 1) {
                ll p = posOf(P1[i]);
                split(root, p, a, b);
                node *u = newNode(nxt, P2[i]);
                where[nxt] = u;
                nxt += P2[i];
                root = merge(merge(a, u), b);
            } else if (typ[i] == 2) {
                ll p = posOf(P1[i]);
                split(root, p, a, b);
                split(b, P2[i], b, c);
                eraseAll(b);
                root = merge(a, c);
            } else {
                split(root, P1[i] - 1, a, b);
                split(b, P2[i] - P1[i] + 1, b, c);
                cout << SUM(b) << endl;
                root = merge(merge(a, b), c);
            }

            root->p = nullptr;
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

    cin >> q;
    FOR(i, 1, q) cin >> typ[i] >> P1[i] >> P2[i];

#ifdef FORCE
    FORCE::solve();
    return 0;  // chi dung khi doi chieu: -DFORCE=subX
#endif

    if (sub1::check())
        sub1::solve();
    else if (sub2::check())
        sub2::solve();
    else
        sub5::solve();

    return 0;
}
