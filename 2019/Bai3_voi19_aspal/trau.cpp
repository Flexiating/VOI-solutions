// Trau: voi moi so, thu moi hoan vi cac chu so va kiem tra truc tiep dinh nghia sieu doi xung.
#include <bits/stdc++.h>

using namespace std;

bool pal(const string &s) {
    return equal(s.begin(), s.end(), s.rbegin());
}

bool superPal(const string &s) {
    int k = s.size(), h = k / 2;
    return pal(s) && pal(s.substr(0, h)) && pal(s.substr(k - h, h));
}

int main() {
    long long p, q;
    cin >> p >> q;
    long long cnt = 0;

    for (long long x = p; x <= q; x++) {
        string s = to_string(x);
        sort(s.begin(), s.end());
        bool ok = false;

        do {
            if (superPal(s)) {
                ok = true;
                break;
            }
        } while (next_permutation(s.begin(), s.end()));

        cnt += ok;
    }

    cout << cnt % 1000000007 << '\n';
}
