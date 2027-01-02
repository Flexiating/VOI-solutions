// Trau: lap: quet moi nguoi chua dac biet, dem so ban dac biet khac nhau; them neu >= K; den khi
// khong doi.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, K, S, M;
    cin >> n >> K >> S >> M;
    set<string> sp;

    for (int i = 0; i < S; i++) {
        string s;
        cin >> s;
        sp.insert(s);
    }

    vector<pair<string, string>> E(M);
    set<string> all = sp;

    for (auto &[a, b] : E) {
        cin >> a >> b;
        all.insert(a);
        all.insert(b);
    }

    bool ch = true;
    while (ch) {
        ch = false;
        for (auto &u : all)
            if (!sp.count(u)) {
                set<string> f;
                for (auto &[a, b] : E) {
                    if (a == u && sp.count(b)) f.insert(b);
                    if (b == u && sp.count(a)) f.insert(a);
                }

                if ((int)f.size() >= K) {
                    sp.insert(u);
                    ch = true;
                }
            }
    }

    cout << sp.size() << '\n';
    bool first = true;

    for (auto &s : sp) {
        cout << (first ? "" : " ") << s;
        first = false;
    }

    cout << '\n';
}
