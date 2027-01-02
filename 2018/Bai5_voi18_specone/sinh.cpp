#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int n = rnd(2, 10), S = rnd(1, n), K = rnd(1, S), M = rnd(1, 20);
    vector<string> nm;
    set<string> used;

    while ((int)nm.size() < n) {
        string s;
        int L = rnd(1, 3);
        for (int i = 0; i < L; i++) s += char('a' + rnd(0, 3));
        if (used.insert(s).second) nm.push_back(s);
    }

    printf("%d %d %d %d\n", n, K, S, M);
    for (int i = 0; i < S; i++) printf("%s%c", nm[i].c_str(), i + 1 < S ? ' ' : '\n');

    for (int i = 0; i < M; i++) {
        int a = rnd(0, n - 1), b = rnd(0, n - 2);
        if (b >= a) b++;
        printf("%s %s\n", nm[a].c_str(), nm[b].c_str());
    }
}
