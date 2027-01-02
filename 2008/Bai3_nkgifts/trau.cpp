// Trau: mo phong ca luoi chong banh (moi o la mot danh sach tu tren xuong).
#include <bits/stdc++.h>

using namespace std;

int main() {
    int k;
    long long p, q, u, v;
    cin >> k >> p >> q >> u >> v;
    int S = 1 << k;
    vector<vector<vector<int>>> g(S, vector<vector<int>>(S));

    for (int i = 0; i < S; i++)
        for (int j = 0; j < S; j++) g[i][j] = {i * S + j};

    while (S > 1) {
        int h = S / 2;
        vector<vector<vector<int>>> n1(h, vector<vector<int>>(S));

        for (int i = 0; i < h; i++)
            for (int j = 0; j < S; j++) {
                auto bot = g[S - 1 - i][j];
                reverse(bot.begin(), bot.end());
                n1[i][j] = bot;
                for (int x : g[i][j]) n1[i][j].push_back(x);
            }

        vector<vector<vector<int>>> n2(h, vector<vector<int>>(h));
        for (int i = 0; i < h; i++)
            for (int j = 0; j < h; j++) {
                auto left = n1[i][h - 1 - j];
                reverse(left.begin(), left.end());
                n2[i][j] = left;
                for (int x : n1[i][h + j]) n2[i][j].push_back(x);
            }

        g = n2;
        S = h;
    }

    int s0 = 1 << k;
    auto &col = g[0][0];
    long long a = 0, b = 0;

    for (int i = 0; i < (int)col.size(); i++) {
        if (col[i] == p * s0 + q) a = i + 1;
        if (col[i] == u * s0 + v) b = i + 1;
    }

    cout << a << " " << b << '\n';
}
