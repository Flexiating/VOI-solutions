#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937_64 rng(atoi(argv[1]));
    int len = rng() % 7 + 1;
    long long lo = 1;

    for (int i = 1; i < len; i++) lo *= 10;
    long long p = lo + rng() % (lo * 9), q = p + rng() % 60;

    if (rng() % 4 == 0) {
        p = 1 + rng() % 50;
        q = p + rng() % 200;
    }  // doi khi bat dau tu so nho

    printf("%lld %lld\n", p, q);
}
