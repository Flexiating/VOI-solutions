// Sinh hoan vi tranh 321 bang cach thu ngau nhien.
#include <bits/stdc++.h>

using namespace std;

bool good(const vector<int> &v) {
    int k = v.size();
    for (int i = 0; i < k; i++)
        for (int j = i + 1; j < k; j++)
            if (v[i] > v[j])
                for (int l = j + 1; l < k; l++)
                    if (v[j] > v[l]) return false;

    return true;
}

int main(int argc, char **argv) {
    mt19937 rng(atoi(argv[1]));
    int n = rng() % 7 + 2;
    vector<int> v;
    set<int> s;

    while ((int)s.size() < n) s.insert(rng() % 50 + 1);
    v.assign(s.begin(), s.end());

    for (int t = 0; t < 200; t++) {
        auto w = v;
        int i = rng() % n, j = rng() % n;
        swap(w[i], w[j]);
        if (good(w)) v = w;
    }

    printf("%d %d\n", n, 1000);
    for (int x : v) printf("%d ", x);
    puts("");
}
