// ./checker input out_sol out_trau: moi dong la cay khung (n-1 canh) co chi phi bang trau.
#include <bits/stdc++.h>

using namespace std;
int p[200005];

int f(int x) {
    return p[x] == x ? x : p[x] = f(p[x]);
}

int main(int argc, char **argv) {
    ifstream in(argv[1]), o1(argv[2]), o2(argv[3]);
    int T;
    in >> T;

    while (T--) {
        int n, m;
        in >> n >> m;
        vector<long long> a(n, 0), b(n, 0);

        for (int i = 1; i < n; i++) in >> a[i];
        for (int i = 1; i < n; i++) in >> b[i];
        vector<array<int, 3>> e(m);

        for (auto &x : e) in >> x[0] >> x[1] >> x[2];
        long long best;
        o2 >> best;
        string line;

        do {
            if (!getline(o1, line)) {
                puts("thieu dong");
                return 1;
            }
        } while (line.find_first_not_of(" \r") == string::npos && n > 1);

        stringstream ss(line);
        vector<int> ids;
        int x;

        while (ss >> x) ids.push_back(x);

        if ((int)ids.size() != n - 1) {
            puts("so canh sai");
            return 1;
        }

        for (int i = 1; i <= n; i++) p[i] = i;
        int k = 0;
        set<int> s;

        for (int id : ids) {
            if (id < 1 || id > m || !s.insert(id).second) {
                puts("chi so sai");
                return 1;
            }

            int u = f(e[id - 1][0]), v = f(e[id - 1][1]);
            if (u == v) {
                puts("co chu trinh");
                return 1;
            }

            p[u] = v;
            k += e[id - 1][2] == 1;
        }

        if (a[k] + b[n - 1 - k] != best) {
            puts("chi phi khong nho nhat");
            return 1;
        }
    }

    return 0;
}
