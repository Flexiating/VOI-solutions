// Trau: gan moi cot cho "khong dung" hoac mot nha (nha co so hieu va mau), thu het; khong gia su
// doan lien tiep.
#include <bits/stdc++.h>

using namespace std;
int n, m;
long long P, C;
vector<long long> a;
vector<int> S;
long long best = LLONG_MIN;
vector<int> lab;
vector<int> houseModel;  // nha h co mau houseModel[h]

void evalAll() {
    int H = houseModel.size();
    vector<int> cnt(H, 0);
    vector<long long> mx(H, LLONG_MIN), mn(H, LLONG_MAX);

    for (int i = 0; i < n; i++)
        if (lab[i] >= 0) {
            int h = lab[i];
            cnt[h]++;
            mx[h] = max(mx[h], a[i]);
            mn[h] = min(mn[h], a[i]);
        }

    long long tot = 0;
    for (int h = 0; h < H; h++) {
        if (cnt[h] != S[houseModel[h]]) return;
        tot += P - (mx[h] - mn[h]) * (mx[h] - mn[h]) * C;
    }

    best = max(best, tot);
}

void go(int i) {
    if (i == n) {
        evalAll();
        return;
    }

    for (int h = -1; h < (int)houseModel.size(); h++) {
        lab[i] = h;
        go(i + 1);
    }
}

void pickHouses(int j, int left) {  // chon so nha cho tung mau (>= 1), tong cot <= n
    if (j == m) {
        lab.assign(n, -1);
        go(0);
        return;
    }

    for (int c = 1; c * S[j] <= left; c++) {
        for (int t = 0; t < c; t++) houseModel.push_back(j);
        pickHouses(j + 1, left - c * S[j]);
        for (int t = 0; t < c; t++) houseModel.pop_back();
    }
}

int main() {
    cin >> n >> m >> P >> C;
    a.resize(n);
    for (auto &x : a) cin >> x;
    S.resize(m);
    for (auto &x : S) cin >> x;
    pickHouses(0, n);
    cout << best << '\n';
}
