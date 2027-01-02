// ./checker input out_sol out_trau: moi dong: neu trau in 0 thi sol cung phai 0; nguoc lai tap cua
// sol hop le (chi so trong doan, khac nhau, tong chia het k).
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

pair<ll, ll> fp(ll x, ll m) {
    if (!x) return {0, 1 % m};
    auto [a, b] = fp(x >> 1, m);
    ll c = (__int128)a * ((2 * b - a + 2 * m) % m) % m, d = ((__int128)a * a + (__int128)b * b) % m;

    return x & 1 ? make_pair(d, (c + d) % m) : make_pair(c, d);
}

int main(int argc, char **argv) {
    ifstream in(argv[1]), o1(argv[2]), o2(argv[3]);
    int T;
    in >> T;

    while (T--) {
        ll n, i, k;
        in >> n >> i >> k;
        ll q1, q2;

        if (!(o1 >> q1) || !(o2 >> q2)) return 1;
        vector<ll> tmp(q2);
        for (auto &x : tmp) o2 >> x;

        if (q2 == 0) {
            if (q1 != 0) return 1;
            continue;
        }

        if (q1 <= 0) {
            puts("thieu dap an");
            return 1;
        }

        set<ll> st;
        ll s = 0;

        for (ll j = 0; j < q1; j++) {
            ll x;
            o1 >> x;

            if (x < i || x > i + n - 1 || !st.insert(x).second) {
                puts("chi so sai");
                return 1;
            }

            s = (s + fp(x, k).first) % k;
        }

        if (s % k) {
            puts("khong chia het");
            return 1;
        }
    }

    return 0;
}
