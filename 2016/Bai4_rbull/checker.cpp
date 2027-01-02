// ./checker input out_sol out_trau: S bang trau, hinh thoi nam trong luoi, khong co hai coc ke
// nhau, dem dung S.
#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    ifstream in(argv[1]), o1(argv[2]), o2(argv[3]);
    int m, n;
    in >> m >> n;
    vector<string> g(m);

    for (auto &s : g) in >> s;
    long long S, x, y, r, S2;
    if (!(o1 >> S >> x >> y >> r) || !(o2 >> S2)) return 1;

    if (S != S2) {
        puts("S sai");
        return 1;
    }

    x--;
    y--;

    if (x - r < 0 || x + r >= m || y - r < 0 || y + r >= n) {
        puts("ra ngoai");
        return 1;
    }

    int c = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (abs(i - x) + abs(j - y) <= r && g[i][j] == '*') {
                c++;
                if (i + 1 < m && g[i + 1][j] == '*' && abs(i + 1 - x) + abs(j - y) <= r) {
                    puts("ke nhau");
                    return 1;
                }

                if (j + 1 < n && g[i][j + 1] == '*' && abs(i - x) + abs(j + 1 - y) <= r) {
                    puts("ke nhau");
                    return 1;
                }
            }

    if (c != S) {
        puts("dem sai");
        return 1;
    }

    return 0;
}
