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
const str NAME = "HIGHWAY";

// Quet duong thang dung theo thu tu (x, y). Trang thai: tap cac doan dang cat duong quet (sap tu
// duoi len), chia mat phang thanh cac "khe". Moi khe nho helper = dinh cuoi cung cham vao khe (nhu
// thuat toan chia da giac don dieu). Khi xu ly dinh v nam trong (hoac tren bien) khe g: vung giua
// helper(g) va v la hinh thang loi rong -> doan v-helper khong cat gi. Moi dinh (tru dinh dau) noi
// voi mot dinh truoc -> do thi "nhin thay nhau" lien thong, nen phai co mot cap A-B. Kiem tra
// tren/duoi chi dung tich co huong (so nguyen), khong dung so thuc.
struct P {
    ll x, y;
};

int nA, nB, V;
vector<P> pt;
vector<int> comp;
vector<int> segL, segR;  // dau trai/phai theo thu tu (x, y)

bool lexLess(int a, int b) {
    return pt[a].x != pt[b].x ? pt[a].x < pt[b].x : pt[a].y < pt[b].y;
}

ll orient(int a, int b, int c) {
    return (pt[b].x - pt[a].x) * (pt[c].y - pt[a].y) - (pt[b].y - pt[a].y) * (pt[c].x - pt[a].x);
}

int qv;  // dinh dang truy van (id doan = -1)

struct Cmp {
    bool operator()(int a, int b) const {
        if (a == b) return false;
        if (a == -1) return orient(segL[b], segR[b], qv) < 0;  // diem nam duoi doan b

        if (b == -1) {
            ll o = orient(segL[a], segR[a], qv);
            return o > 0 || o == 0;
        }  // doan a duoi diem (doan ket thuc tai diem coi la duoi)

        if (segL[a] == segL[b]) return orient(segL[b], segR[b], segR[a]) < 0;
        if (lexLess(segL[b], segL[a])) return orient(segL[b], segR[b], segL[a]) < 0;
        return orient(segL[a], segR[a], segL[b]) > 0;
    }
};

pii answer = {-1, -1};

void report(int h, int v) {
    if (h < 0 || answer.fi >= 0 || comp[h] == comp[v]) return;
    int a = comp[h] == 0 ? h : v, b = comp[h] == 0 ? v : h;
    answer = {a + 1, b - nA + 1};
}

bool segOkBrute(int a, int b) {  // doan a-b chi cham cac doan khac tai a hoac b
    FOD(s, 0, (int)segL.size()) {
        int p = segL[s], q = segR[s];
        ll o1 = orient(a, b, p), o2 = orient(a, b, q), o3 = orient(p, q, a), o4 = orient(p, q, b);

        if ((o1 > 0 && o2 > 0) || (o1 < 0 && o2 < 0) || (o3 > 0 && o4 > 0) || (o3 < 0 && o4 < 0))
            continue;

        if (!o1 && !o2 && !o3 && !o4) {  // thang hang: do dai phan chung
            auto key = [&](int i) {
                return pt[a].x != pt[b].x ? pt[i].x : pt[i].y;
            };

            ll lo = max(min(key(a), key(b)), min(key(p), key(q))),
               hi = min(max(key(a), key(b)), max(key(p), key(q)));

            if (lo < hi) return false;
            continue;
        }

        if (((o1 > 0 && o2 < 0) || (o1 < 0 && o2 > 0)) &&
            ((o3 > 0 && o4 < 0) || (o3 < 0 && o4 > 0)))
            return false;

        int X;
        auto onS = [&](int i) {
            return min(pt[a].x, pt[b].x) <= pt[i].x && pt[i].x <= max(pt[a].x, pt[b].x) &&
                   min(pt[a].y, pt[b].y) <= pt[i].y && pt[i].y <= max(pt[a].y, pt[b].y);
        };

        if (!o1 && onS(p))
            X = p;
        else if (!o2 && onS(q))
            X = q;
        else if (!o3)
            X = a;
        else
            X = b;

        if (!(pt[X].x == pt[a].x && pt[X].y == pt[a].y) &&
            !(pt[X].x == pt[b].x && pt[X].y == pt[b].y))
            return false;
    }

    return true;
}

namespace sub1 {  // N, M <= 500: thu moi cap
    bool check() {
        return V <= 1000 && segL.size() <= 1000;
    }

    void solve() {
        FOD(a, 0, nA)
            FOD(b, nA, V)
                if (segOkBrute(a, b)) {
                    cout << a + 1 << " " << b - nA + 1 << endl;
                    return;
                }

        cout << 0 << endl;
    }
}

namespace sub3 {
    void solve() {
        int S = segL.size();
        vector<vector<int>> ends(V), starts(V);

        FOD(s, 0, S) {
            ends[segR[s]].pb(s);
            starts[segL[s]].pb(s);
        }

        vector<int> ord(V);
        iota(all(ord), 0);
        sort(all(ord), lexLess);
        set<int, Cmp> st;
        vector<set<int, Cmp>::iterator> where(S);
        vector<int> helper(S, -1);
        int helperBot = -1;

        for (int v : ord) {
            qv = v;
            auto it = st.lower_bound(
                -1);  // doan dau tien nam tren v (khong tinh cac doan ket thuc tai v)

            vector<int> E;
            auto lowIt = it;
            int low = -1;

            while (lowIt != st.begin()) {
                auto pv = prev(lowIt);
                if (segR[*pv] == v) {
                    E.pb(*pv);
                    lowIt = pv;
                } else {
                    low = *pv;
                    break;
                }
            }

            report(low >= 0 ? helper[low] : helperBot, v);
            for (int e : E) report(helper[e], v);
            if (answer.fi >= 0) break;
            for (int e : E) st.erase(where[e]);

            for (int s : starts[v]) {
                where[s] = st.insert(s).fi;
                helper[s] = v;
            }

            if (low >= 0)
                helper[low] = v;
            else
                helperBot = v;
        }

        if (answer.fi >= 0)
            cout << answer.fi << " " << answer.se << endl;
        else
            cout << 0 << endl;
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

    int T;
    cin >> T;

    while (T--) {
        pt.clear();
        comp.clear();
        segL.clear();
        segR.clear();
        answer = {-1, -1};
        vector<pii> ed;

        FOD(c, 0, 2) {
            int nn, mm;
            cin >> nn >> mm;
            int base = pt.size();

            (c == 0 ? nA : nB) = nn;
            FOD(i, 0, nn) {
                ll x, y;
                cin >> x >> y;
                pt.pb({x, y});
                comp.pb(c);
            }

            FOD(i, 0, mm) {
                int p, q;
                cin >> p >> q;
                p += base - 1;
                q += base - 1;
                ed.pb({min(p, q), max(p, q)});
            }
        }

        V = pt.size();
        sort(all(ed));
        ed.erase(unique(all(ed)), ed.end());

        for (auto [p, q] : ed) {
            if (lexLess(q, p)) swap(p, q);
            segL.pb(p);
            segR.pb(q);
        }

#ifdef FORCE
        FORCE::solve();
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        if (sub1::check())
            sub1::solve();
        else
            sub3::solve();
    }

    return 0;
}
