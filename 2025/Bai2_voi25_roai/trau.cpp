// Trau hinh hoc: voi moi cap vi tri robot, xet tung o don vi [k, k+1] tren y = 0 (dau mut nguyen),
// lay diem giua, kiem tra doan thang toi robot co cat tam chan nao khong.
#include <bits/stdc++.h>

using namespace std;
int N, K;
vector<double> L, R;

bool sees(double u, double v) {
    // giao voi y = 1 tai x = (u + v) / 2; vach trai x = 0 (y 1..2), vach phai x = N
    double m = (u + v) / 2;
    if (m <= 0 || m >= N) return false;  // cat vach bien (hoac cham)

    for (int i = 0; i < K; i++)
        if (m >= L[i] && m <= R[i]) return false;

    return true;
}

int main() {
    cin >> N >> K;
    L.resize(K);
    R.resize(K);
    for (int i = 0; i < K; i++) cin >> L[i] >> R[i];
    long long best = 0;

    for (int a = 0; a <= N; a++)
        for (int b = a + 1; b <= N; b++) {
            long long c = 0;
            for (int x = -2 * N - 2; x <= 2 * N + 2; x++) {
                double v = x + 0.5;
                if (sees(a, v) || sees(b, v)) c++;
            }

            best = max(best, c);
        }

    cout << best << '\n';
}
