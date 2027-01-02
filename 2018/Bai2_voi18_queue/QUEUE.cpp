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
const str NAME = "QUEUE";

// Phuc vu duoc k xe dau <=> k doan [a_i, b_i] dau co the ghep voi k diem do khac nhau. Tinh chat
// don dieu theo k -> chat nhi phan. Kiem tra: sap theo b tang dan, moi doan lay diem trong nho nhat
// >= a (DSU "diem ke tiep con trong").
int m, n;
vector<int> A, B;
int par_[MAXN];

int findFree(int x) {
    while (par_[x] != x) {
        par_[x] = par_[par_[x]];
        x = par_[x];
    }

    return x;
}

bool feasible(int k) {
    vector<int> id(k);
    iota(all(id), 0);
    sort(all(id), [&](int i, int j) { return B[i] < B[j]; });
    FOR(i, 1, m + 1) par_[i] = i;

    for (int i : id) {
        int p = findFree(A[i]);
        if (p > B[i]) return false;
        par_[p] = p + 1;
    }

    return true;
}

namespace sub1 {  // N, M <= 300: thu tung k tang dan
    bool check() {
        return n <= 300 && m <= 300;
    }

    int solve() {
        int k = 0;
        while (k < n && feasible(k + 1)) k++;
        return k;
    }
}

namespace sub4 {
    int solve() {
        int lo = 0, hi = n;
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (feasible(mid))
                lo = mid;
            else
                hi = mid - 1;
        }

        return lo;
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
        cin >> m >> n;
        A.assign(n, 0);
        B.assign(n, 0);
        FOD(i, 0, n) cin >> A[i] >> B[i];

#ifdef FORCE
        cout << FORCE::solve() << endl;
        continue;  // chi dung khi doi chieu: -DFORCE=subX
#endif

        if (sub1::check())
            cout << sub1::solve() << endl;
        else
            cout << sub4::solve() << endl;
    }

    return 0;
}
