// Trau: tinh day not truc tiep, thu moi doan con va moi so khoi k >= 2.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int k;
    cin >> k;

    while (k--) {
        long long u, v;
        cin >> u >> v;
        vector<int> s;
        long long a = 1, b = 2;

        for (long long i = 1; i <= v; i++) {
            if (i >= u) s.push_back((a % 7 + 6) % 7);
            long long c = (a + b) % 70;
            a = b;
            b = c;
        }

        int L = s.size(), best = -1;
        for (int x = 0; x < L; x++)
            for (int len = 2; x + len <= L; len++)
                for (int p = 1; p * 2 <= len; p++) {
                    if (len % p) continue;
                    bool ok = true;

                    for (int i = x; i + p < x + len && ok; i++)
                        if (s[i] != s[i + p]) ok = false;

                    if (ok) {
                        best = max(best, len);
                        break;
                    }
                }

        cout << best << '\n';
    }
}
