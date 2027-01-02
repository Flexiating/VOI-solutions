// Trau: duyet moi hoan vi cua C theo thu tu tang dan, in hoan vi dau tien thoa ca bon dieu kien.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    string A, B, C;
    cin >> n >> A >> B >> C;
    sort(C.begin(), C.end());
    string ra(A.rbegin(), A.rend()), rb(B.rbegin(), B.rend());

    do {
        string rc(C.rbegin(), C.rend());
        if (C > A && C > B && rc < ra && rc < rb) {
            cout << C << '\n';
            return 0;
        }
    } while (next_permutation(C.begin(), C.end()));

    cout << -1 << '\n';
}
