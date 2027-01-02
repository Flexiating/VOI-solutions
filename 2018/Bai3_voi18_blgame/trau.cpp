// Trau: BFS tren tap o bi khoi hop de (luu ca bo kich thuoc), kiem tra truc tiep tung o.
#include <bits/stdc++.h>

using namespace std;
int m, n;
set<pair<int, int>> redc;

bool valid(int i, int j, int R, int C) {
    if (i < 1 || j < 1 || i + R - 1 > m || j + C - 1 > n) return false;

    for (int x = i; x < i + R; x++)
        for (int y = j; y < j + C; y++)
            if (redc.count({x, y})) return false;

    return true;
}

int main() {
    int a, b, c, k;
    cin >> a >> b >> c >> m >> n >> k;

    for (int s = 0; s < k; s++) {
        int x, y;
        cin >> x >> y;
        redc.insert({x, y});
    }

    typedef array<int, 5> S;
    set<S> vis;
    queue<S> q;

    S st = {1, 1, a, b, c};
    set<pair<int, int>> lit;

    if (valid(1, 1, a, b)) {
        vis.insert(st);
        q.push(st);
    }

    while (!q.empty()) {
        auto [i, j, R, C, H] = q.front();
        q.pop();

        for (int x = i; x < i + R; x++)
            for (int y = j; y < j + C; y++) lit.insert({x, y});

        vector<S> nx = {{i + 1, j, R, C, H}, {i - 1, j, R, C, H}, {i, j + 1, R, C, H},
                        {i, j - 1, R, C, H}, {i + R, j, H, C, R}, {i - H, j, H, C, R},
                        {i, j + C, R, H, C}, {i, j - H, R, H, C}};

        for (auto &s : nx)
            if (valid(s[0], s[1], s[2], s[3]) && !vis.count(s)) {
                vis.insert(s);
                q.push(s);
            }
    }

    cout << lit.size() << '\n';
}
