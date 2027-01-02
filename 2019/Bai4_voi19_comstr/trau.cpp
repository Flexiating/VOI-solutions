// Trau: thu moi cach dat lai m1 + m2 ki tu dau (chu A..C, doi khong qua r ki tu), tao F_k bang ghep
// xau that.
#include <bits/stdc++.h>

using namespace std;
int m, m1, m2, r, best = INT_MAX;
string S;

void go(int i, int used, string &T) {
    if (i == m1 + m2) {
        string v = T.substr(0, m2), u = T.substr(m2, m1), a = u, b = v;  // F1 = u, F2 = v
        while ((int)b.size() < m) {
            string c = b + a;
            a = b;
            b = c;
        }

        int e = 0;
        for (int j = 0; j < m; j++) e += T[j] != b[j];
        best = min(best, e);

        return;
    }

    char o = T[i];
    for (char c = 'A'; c <= 'C'; c++) {
        int nu = used + (c != o);
        if (nu > r) continue;
        T[i] = c;
        go(i + 1, nu, T);
    }

    T[i] = o;
}

int main() {
    cin >> m >> m1 >> m2 >> r >> S;
    string T = S;
    go(0, 0, T);
    cout << best << '\n';
}
