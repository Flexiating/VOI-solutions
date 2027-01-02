// Trau: thu moi cach them keo; cach chon te nhat tim bang cach thu moi hoan vi.
#include <bits/stdc++.h>

using namespace std;
int n, S, K, lo[20], hi[20], c[20], best;

bool good() {
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);

    do {
        int lucky = 0;
        for (int i = 0; i < n; i++) lucky += c[i] + c[n + p[i]] >= S;
        if (lucky < K) return false;
    } while (next_permutation(p.begin(), p.end()));

    return true;
}

void go(int i, int sum) {
    if (best >= 0 && sum >= best) return;

    if (i == 2 * n) {
        if (good()) best = sum;
        return;
    }

    for (c[i] = lo[i]; c[i] <= hi[i]; c[i]++) go(i + 1, sum + c[i] - lo[i]);
}

int main() {
    int T;
    cin >> T;

    while (T--) {
        cin >> n >> S >> K;
        best = -1;
        for (int i = 0; i < n; i++) cin >> lo[i] >> hi[i] >> lo[n + i] >> hi[n + i];
        go(0, 0);
        cout << best << '\n';
    }
}
