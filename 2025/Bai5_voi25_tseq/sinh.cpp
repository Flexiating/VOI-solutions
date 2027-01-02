#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    auto rnd = [&](long long l, long long r) {
        return (long long)(rng() % (r - l + 1)) + l;
    };

    int q = rnd(1, 40);
    vector<long long> B = {0};
    long long nxt = 1;
    vector<string> out;

    for (int i = 0; i < q; i++) {
        int t = rnd(1, 3);
        char buf[100];

        if (t == 1) {
            long long x = B[rnd(0, B.size() - 1)], k = rnd(1, 6);
            size_t p = find(B.begin(), B.end(), x) - B.begin();
            vector<long long> add;

            for (int j = 0; j < k; j++) add.push_back(nxt++);
            B.insert(B.begin() + p + 1, add.begin(), add.end());
            sprintf(buf, "1 %lld %lld", x, k);
        } else if (t == 2) {
            size_t p = rnd(0, B.size() - 1);
            if (p + 1 >= B.size()) {
                i--;
                continue;
            }

            long long h = rnd(1, B.size() - 1 - p);
            sprintf(buf, "2 %lld %lld", B[p], h);
            B.erase(B.begin() + p + 1, B.begin() + p + 1 + h);
        } else {
            long long l = rnd(1, B.size()), r = rnd(l, B.size());
            sprintf(buf, "3 %lld %lld", l, r);
        }

        out.push_back(buf);
    }

    printf("%d\n", (int)out.size());
    for (auto &s : out) puts(s.c_str());
}
