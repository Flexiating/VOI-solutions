// Trau: thu chen cay cao nhat vao moi vi tri; dem moi hoan vi n + 1 phan tu khong co 3 phan tu
// giam.
#include <bits/stdc++.h>

using namespace std;

bool good(const vector<long long> &v) {
    int k = v.size();
    for (int i = 0; i < k; i++)
        for (int j = i + 1; j < k; j++)
            if (v[i] > v[j])
                for (int l = j + 1; l < k; l++)
                    if (v[j] > v[l]) return false;

    return true;
}

int main() {
    int n;
    long long h;
    cin >> n >> h;
    vector<long long> a(n);

    for (auto &x : a) cin >> x;
    int c = 0;

    for (int p = 0; p <= n; p++) {
        auto v = a;
        v.insert(v.begin() + p, h);
        c += good(v);
    }

    vector<long long> p(n + 1);
    iota(p.begin(), p.end(), 1);
    long long cnt = 0;

    do cnt += good(p);
    while (next_permutation(p.begin(), p.end()));
    cout << c << '\n' << cnt % 1000000000 << '\n';
}
