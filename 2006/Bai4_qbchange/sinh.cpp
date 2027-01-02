#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int R = rng() % 3 + 2, C = rng() % 3 + 2;
    vector<string> b(R, string(C, '.'));
    vector<pair<int, int>> cells;

    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) cells.push_back({i, j});

    shuffle(cells.begin(), cells.end(), rng);
    int p = 0, kinds = rng() % 3 + 1;

    for (int k = 0; k < kinds && p < (int)cells.size(); k++) {
        int cnt = rng() % 3 + 2;
        for (int t = 0; t < cnt && p < (int)cells.size(); t++) {
            auto [i, j] = cells[p++];
            b[i][j] = 'A' + k;
        }
    }

    printf("%d %d\n", R, C);
    for (auto &s : b) puts(s.c_str());
}
