// Trau: mo phong truc tiep bang list.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int q;
    cin >> q;
    vector<long long> B = {0};
    long long nxt = 1;

    while (q--) {
        long long t, x, y;
        cin >> t >> x >> y;

        if (t == 3) {
            long long s = 0;
            for (long long j = x; j <= y; j++) s += B[j - 1];
            cout << s << '\n';
            continue;
        }

        size_t p = find(B.begin(), B.end(), x) - B.begin();
        if (t == 1) {
            vector<long long> add;
            for (int j = 0; j < y; j++) add.push_back(nxt++);
            B.insert(B.begin() + p + 1, add.begin(), add.end());
        } else
            B.erase(B.begin() + p + 1, B.begin() + p + 1 + y);
    }
}
