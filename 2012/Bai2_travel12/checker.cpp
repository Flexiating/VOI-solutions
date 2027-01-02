// ./checker input out_sol out_trau: -1 khop; hoac 4 dinh khac nhau tao chu trinh theo thu tu.
#include <bits/stdc++.h>

using namespace std;

int main(int argc, char **argv) {
    ifstream in(argv[1]), o1(argv[2]), o2(argv[3]);
    int n, m;
    in >> n >> m;
    set<pair<int, int>> E;

    for (int i = 0; i < m; i++) {
        int u, v;
        in >> u >> v;
        E.insert({u, v});
        E.insert({v, u});
    }

    int t;
    o2 >> t;
    int a;

    if (!(o1 >> a)) return 1;
    if (t == -1 || a == -1) return (t == -1 && a == -1) ? 0 : 1;
    int p[4];

    p[0] = a;
    if (!(o1 >> p[1] >> p[2] >> p[3])) return 1;
    set<int> s(p, p + 4);

    if (s.size() != 4) return 1;

    for (int i = 0; i < 4; i++)
        if (!E.count({p[i], p[(i + 1) % 4]})) {
            puts("khong phai chu trinh");
            return 1;
        }

    return 0;
}
