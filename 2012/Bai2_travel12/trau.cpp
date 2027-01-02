// Trau: thu moi bo 4 dinh va thu tu; in 1 neu co chu trinh (checker kiem tra chu trinh cua sol), -1
// neu khong.
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<bool>> a(n + 1, vector<bool>(n + 1, false));

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        a[u][v] = a[v][u] = true;
    }

    for (int x = 1; x <= n; x++)
        for (int y = 1; y <= n; y++)
            for (int z = 1; z <= n; z++)
                for (int t = 1; t <= n; t++) {
                    if (x == y || x == z || x == t || y == z || y == t || z == t) continue;

                    if (a[x][y] && a[y][z] && a[z][t] && a[t][x]) {
                        puts("1");
                        return 0;
                    }
                }

    puts("-1");
}
