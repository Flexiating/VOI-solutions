// Trau: BFS tren tap cay da do (bitmask), moi buoc cua mot cay con dung sang trai/phai, mo phong
// domino.
#include <bits/stdc++.h>

using namespace std;
int n;
vector<int> h;

int fall(int mask, int i, int dir) {
    mask |= 1 << i;
    vector<int> q = {i};

    for (size_t k = 0; k < q.size(); k++) {
        int t = q[k];
        for (int j = 0; j < n; j++) {
            bool hit = dir < 0 ? (t - h[t] < j && j < t) : (t < j && j < t + h[t]);
            if (hit && !(mask >> j & 1)) {
                mask |= 1 << j;
                q.push_back(j);
            }
        }
    }

    return mask;
}

int main() {
    cin >> n;
    h.resize(n);
    for (auto &x : h) cin >> x;
    vector<int> d(1 << n, -1);
    queue<int> q;

    d[0] = 0;
    q.push(0);

    while (!q.empty()) {
        int s = q.front();
        q.pop();

        for (int i = 0; i < n; i++)
            if (!(s >> i & 1))
                for (int dir : {-1, 1}) {
                    int t = fall(s, i, dir);
                    if (d[t] < 0) {
                        d[t] = d[s] + 1;
                        q.push(t);
                    }
                }
    }

    cout << d[(1 << n) - 1] << '\n';
}
