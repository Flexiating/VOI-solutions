// Trau: thu moi cap (a, b) trong pham vi toa do nho, cong truc tiep.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> L(n), R(n);
    vector<long long> w(n);
    int M = 0;

    for (int i = 0; i < n; i++) {
        cin >> L[i] >> R[i] >> w[i];
        M = max(M, R[i]);
    }

    long long best = 0;
    for (int a = 1; a <= M + 1; a++)
        for (int b = a; b <= M + 1; b++) {
            long long c = 0;
            for (int i = 0; i < n; i++)
                if (a <= L[i] && R[i] <= b) c += w[i];

            best = max(best, c);
        }

    cout << best << '\n';
}
