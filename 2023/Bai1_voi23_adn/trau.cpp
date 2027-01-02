// Trau: thu moi cach dien '?', dem truc tiep cac doan co it nhat hai ki tu khac nhau.
#include <bits/stdc++.h>

using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    vector<int> p;

    for (int i = 0; i < n; i++)
        if (s[i] == '?') p.push_back(i);

    long long best = LLONG_MAX;
    string al = "ATGX";

    for (int m = 0; m < (1 << (2 * p.size())); m++) {
        string t = s;
        for (size_t j = 0; j < p.size(); j++) t[p[j]] = al[m >> (2 * j) & 3];
        long long c = 0;

        for (int i = 0; i < n; i++) {
            set<char> st;
            for (int j = i; j < n; j++) {
                st.insert(t[j]);
                if (st.size() >= 2) c++;
            }
        }

        best = min(best, c);
    }

    cout << best << '\n';
}
