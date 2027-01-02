#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](int l, int r) {
        return (int)(rng() % (r - l + 1)) + l;
    };

    int T = rnd(1, 3);
    printf("%d\n", T);

    while (T--) {
        int N = rnd(2, 10), M = rnd(1, min(5, N - 1)), L = rnd(1, min(5, N - M));
        vector<int> p(N);
        iota(p.begin(), p.end(), 1);
        shuffle(p.begin(), p.end(), rng);
        printf("%d %d %d\n", N, M, L);
        for (int i = 0; i < M; i++) printf("%d ", p[i]);
        puts("");
        for (int i = 0; i < L; i++) printf("%d ", p[M + i]);
        puts("");
    }
}
