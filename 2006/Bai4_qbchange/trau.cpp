// Trau: duyet moi thu tu xoa (khong buoc an toan, khong cat nhanh), noi duoc kiem tra bang thu moi
// duong gap khuc <= 3 doan.
#include <bits/stdc++.h>

using namespace std;
int R, C, H, W;
vector<string> g;

bool freeCell(const vector<string> &b, int r, int c) {
    if (r < 0 || c < 0 || r >= H || c >= W) return false;
    if (r == 0 || c == 0 || r == H - 1 || c == W - 1) return true;
    return b[r - 1][c - 1] == '.';
}

bool seg(const vector<string> &b, int r1, int c1, int r2, int c2) {  // doan thang, bo hai dau
    if (r1 != r2 && c1 != c2) return false;
    int dr = (r2 > r1) - (r2 < r1), dc = (c2 > c1) - (c2 < c1);
    int r = r1 + dr, c = c1 + dc;

    while (r != r2 || c != c2) {
        if (!freeCell(b, r, c)) return false;
        r += dr;
        c += dc;
    }

    return true;
}

bool conn(const vector<string> &b, int r1, int c1, int r2, int c2) {
    if (seg(b, r1, c1, r2, c2)) return true;

    for (int r = 0; r < H; r++)
        for (int c = 0; c < W; c++) {
            if (!freeCell(b, r, c)) continue;
            if (seg(b, r1, c1, r, c) && seg(b, r, c, r2, c2)) return true;  // 2 doan

            for (int x = 0; x < H; x++)
                for (int y = 0; y < W; y++) {
                    if (!freeCell(b, x, y)) continue;

                    if (seg(b, r1, c1, r, c) && seg(b, r, c, x, y) && seg(b, x, y, r2, c2))
                        return true;
                }
        }

    return false;
}

int best = 0;
set<vector<string>> seen;

void go(vector<string> b, int rem) {
    best = max(best, rem);
    if (!seen.insert(b).second) return;

    for (int i = 0; i < R * C; i++)
        for (int j = i + 1; j < R * C; j++) {
            char x = b[i / C][i % C], y = b[j / C][j % C];
            if (x == '.' || x != y) continue;
            if (!conn(b, i / C + 1, i % C + 1, j / C + 1, j % C + 1)) continue;
            auto nb = b;

            nb[i / C][i % C] = nb[j / C][j % C] = '.';
            go(nb, rem + 2);
        }
}

int main() {
    cin >> R >> C;
    g.resize(R);
    for (auto &s : g) cin >> s;
    H = R + 2;
    W = C + 2;
    go(g, 0);
    cout << best << '\n';
}
