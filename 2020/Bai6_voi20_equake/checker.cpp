// ./checker input out_sol out_trau: dong 1 phai bang chi phi cua trau; ke hoach phai hop le, dung
// chi phi da in va cho chenh lech nho nhat.
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int main(int argc, char **argv) {
    ifstream in(argv[1]), o1(argv[2]), o2(argv[3]);
    int n;
    ll c;

    in >> n >> c;
    vector<ll> p(n + 1);
    ll P = 0;

    for (int i = 1; i <= n; i++) {
        in >> p[i];
        P += p[i];
    }

    map<pair<int, int>, ll> d;
    for (int i = 1; i < n; i++) {
        int u, v;
        ll w;
        in >> u >> v >> w;
        d[{u, v}] = d[{v, u}] = w;
    }

    ll got, want;
    if (!(o1 >> got) || !(o2 >> want)) {
        puts("thieu");
        return 1;
    }

    if (got != want) {
        printf("chi phi %lld khac %lld\n", got, want);
        return 1;
    }

    int s;
    o1 >> s;
    ll cost = 0;

    for (int h = 0; h < s; h++) {
        int i, j;
        ll q;

        if (!(o1 >> i >> j >> q)) {
            puts("thieu dong");
            return 1;
        }

        if (!d.count({i, j}) || q <= 0 || q > p[i]) {
            puts("buoc sai");
            return 1;
        }

        p[i] -= q;
        p[j] += q;
        cost += (q + c - 1) / c * d[{i, j}];
    }

    if (cost != got) {
        puts("tong khong khop");
        return 1;
    }

    ll mx = *max_element(p.begin() + 1, p.end()), mn = *min_element(p.begin() + 1, p.end());
    if (mx - mn != (P % n ? 1 : 0)) {
        puts("chua can bang");
        return 1;
    }

    return 0;
}
