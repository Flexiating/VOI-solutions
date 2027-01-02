// Trau: moi tam, moi ban kinh: kiem tra va dem truc tiep. In S lon nhat (checker kiem tra tam/ban
// kinh cua sol).
#include <bits/stdc++.h>

using namespace std;

int main() {
    int m, n;
    cin >> m >> n;
    vector<string> g(m);

    for (auto &s : g) cin >> s;
    int best = -1;

    for (int x = 0; x < m; x++)
        for (int y = 0; y < n; y++)
            for (int r = 0; x - r >= 0 && x + r < m && y - r >= 0 && y + r < n; r++) {
                int c = 0;
                bool bad = false;

                for (int i = 0; i < m; i++)
                    for (int j = 0; j < n; j++)
                        if (abs(i - x) + abs(j - y) <= r && g[i][j] == '*') {
                            c++;
                            if (i + 1 < m && g[i + 1][j] == '*' && abs(i + 1 - x) + abs(j - y) <= r)
                                bad = true;

                            if (j + 1 < n && g[i][j + 1] == '*' && abs(i - x) + abs(j + 1 - y) <= r)
                                bad = true;
                        }

                if (!bad) best = max(best, c);
            }

    cout << best << " 0 0 0\n";
}
