// Trau: quay lui gan gia tri (moi cach dat ngoac) cho tung bieu thuc, chi in co/khong co dap an.
#include <bits/stdc++.h>

using namespace std;
typedef __int128 i128;

vector<i128> evalAll(vector<i128> a, string op, int l, int r) {
    if (l == r) return {a[l]};
    vector<i128> res;

    for (int k = l; k < r; k++)
        for (auto x : evalAll(a, op, l, k))
            for (auto y : evalAll(a, op, k + 1, r))
                res.push_back(op[k] == '+' ? x + y : op[k] == '-' ? x - y : x * y);

    return res;
}

int n;
vector<vector<i128>> V;
set<i128> used;

bool go(int i) {
    if (i == n) return true;

    for (auto v : V[i])
        if (!used.count(v)) {
            used.insert(v);
            if (go(i + 1)) return true;
            used.erase(v);
        }

    return false;
}

int main() {
    cin >> n;
    V.resize(n);

    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        vector<i128> a;
        string op, cur;

        for (char c : s) {
            if (isdigit(c))
                cur += c;
            else {
                a.push_back(stoll(cur));
                cur.clear();
                op += c;
            }
        }

        a.push_back(stoll(cur));
        auto r = evalAll(a, op, 0, a.size() - 1);
        sort(r.begin(), r.end());
        r.erase(unique(r.begin(), r.end()), r.end());
        V[i] = r;
    }

    cout << (go(0) ? "YES" : "NO SOLUTION") << '\n';
}
