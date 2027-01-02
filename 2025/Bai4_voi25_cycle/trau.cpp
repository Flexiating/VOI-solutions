// Trau: thu moi vi tri 2 khoi, moi cach gan (hoan vi) hoc sinh vao o.
#include <bits/stdc++.h>

using namespace std;
int N;

int d(int a, int b) {
    int x = abs(a - b);
    return min(x, N - x);
}

long long best(vector<int> p, vector<int> slots) {
    sort(slots.begin(), slots.end());
    long long r = LLONG_MAX;

    do {
        long long c = 0;
        for (size_t i = 0; i < p.size(); i++) c += d(p[i], slots[i]);
        r = min(r, c);
    } while (next_permutation(slots.begin(), slots.end()));

    return r;
}

int main() {
    int T;
    cin >> T;

    while (T--) {
        int M, L;
        cin >> N >> M >> L;
        vector<int> P(M), Q(L);

        for (auto &x : P) cin >> x;
        for (auto &x : Q) cin >> x;
        long long ans = LLONG_MAX;

        for (int s = 1; s <= N; s++)
            for (int t = 1; t <= N; t++) {
                vector<int> a, b;
                set<int> used;
                bool ok = true;

                for (int j = 0; j < M; j++) {
                    int x = (s - 1 + j) % N + 1;
                    a.push_back(x);
                    used.insert(x);
                }

                for (int j = 0; j < L; j++) {
                    int x = (t - 1 + j) % N + 1;
                    if (used.count(x)) ok = false;
                    b.push_back(x);
                }

                if (ok) ans = min(ans, best(P, a) + best(Q, b));
            }

        cout << ans << '\n';
    }
}
