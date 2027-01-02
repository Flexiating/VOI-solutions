// Trau: lan luot voi moi o S: bo qua, hoac thu moi duong don toi mot o T (khong qua o da dung, o
// S/T khac, '#', toi da 1 '*').
#include <bits/stdc++.h>

using namespace std;
int n, best = 0;
string g[3];
bool used[3][20];
vector<pair<int, int>> Ss;
void go(int k, int cnt);

void path(int r, int c, int stars, int k, int cnt) {
    int dr[4] = {0, 0, 1, -1}, dc[4] = {1, -1, 0, 0};
    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr > 2 || nc < 0 || nc >= n || used[nr][nc]) continue;
        char ch = g[nr][nc];

        if (ch == '#' || ch == 'S') continue;

        if (ch == 'T') {
            used[nr][nc] = 1;
            go(k + 1, cnt + 1);
            used[nr][nc] = 0;
            continue;
        }

        int ns = stars + (ch == '*');
        if (ns > 1) continue;
        used[nr][nc] = 1;
        path(nr, nc, ns, k, cnt);
        used[nr][nc] = 0;
    }
}

void go(int k, int cnt) {
    best = max(best, cnt);
    if (k == (int)Ss.size()) return;
    go(k + 1, cnt);
    auto [r, c] = Ss[k];
    used[r][c] = 1;
    path(r, c, 0, k, cnt);
    used[r][c] = 0;
}

int main() {
    cin >> n >> g[0] >> g[1] >> g[2];
    for (int c = 0; c < n; c++)
        for (int r = 0; r < 3; r++)
            if (g[r][c] == 'S') Ss.push_back({r, c});

    go(0, 0);
    cout << best << '\n';
}
