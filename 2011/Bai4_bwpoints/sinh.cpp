#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 8 + 1;
    set<int> s;

    while ((int)s.size() < 2 * n) s.insert((int)(rng() % 60) - 30);
    vector<int> v(s.begin(), s.end());
    shuffle(v.begin(), v.end(), rng);
    printf("%d\n", n);
    for (int i = 0; i < n; i++) printf("%d ", v[i]);
    puts("");
    for (int i = n; i < 2 * n; i++) printf("%d ", v[i]);
    puts("");
}
