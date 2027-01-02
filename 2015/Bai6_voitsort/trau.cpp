// Trau: dung cay de quy dung nhu de bai, liet ke thu tu sau, so voi hoan vi don vi.
#include <bits/stdc++.h>

using namespace std;

void post(const vector<int> &q, int l, int r, vector<int> &out) {
    if (l > r) return;
    int m = l;

    for (int i = l; i <= r; i++)
        if (q[i] > q[m]) m = i;

    post(q, l, m - 1, out);
    post(q, m + 1, r, out);
    out.push_back(q[m]);
}

int main() {
    int n;
    long long k;
    cin >> n >> k;
    vector<int> q(n);

    for (auto &x : q) cin >> x;
    long long c = 0;

    for (long long t = 0; t < k; t++) {
        vector<int> o;
        post(q, 0, n - 1, o);
        bool ok = true;

        for (int i = 0; i < n; i++)
            if (o[i] != i + 1) ok = false;

        c += ok;
        if (!next_permutation(q.begin(), q.end())) break;
    }

    cout << c << '\n';
}
