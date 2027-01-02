// Trau: thu moi kich thuoc h x w, moi vi tri trong A va trong B, so sanh truc tiep.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int M, N;
        cin >> M >> N;
        vector<string> A(M), B(M);

        for (auto &s : A) cin >> s;
        for (auto &s : B) cin >> s;
        int best = 0;

        for (int h = 1; h <= M; h++)
            for (int w = 1; w <= N; w++) {
                if (h * w <= best) continue;
                bool found = false;

                for (int x = 0; x + h <= M && !found; x++)
                    for (int y = 0; y + w <= N && !found; y++)
                        for (int u = 0; u + h <= M && !found; u++)
                            for (int v = 0; v + w <= N && !found; v++) {
                                bool ok = true;
                                for (int i = 0; i < h && ok; i++)
                                    for (int j = 0; j < w && ok; j++)
                                        if (A[x + i][y + j] != B[u + i][v + j]) ok = false;

                                if (ok) found = true;
                            }

                if (found) best = h * w;
            }

        cout << best << '\n';
    }
}
