// ./checker input out_sol out_trau: NO SOLUTION khop; moi dong la bieu thuc goc them ngoac, cac gia
// tri doi mot khac nhau.
#include <bits/stdc++.h>

using namespace std;
typedef __int128 i128;
string S;
size_t p;
i128 expr();
i128 term();

i128 atom() {
    if (S[p] == '(') {
        p++;
        i128 v = expr();
        if (S[p] != ')') throw 1;
        p++;

        return v;
    }

    i128 v = 0;
    if (!isdigit(S[p])) throw 1;
    while (p < S.size() && isdigit(S[p])) v = v * 10 + (S[p++] - '0');

    return v;
}

i128 term() {
    i128 v = atom();
    while (p < S.size() && S[p] == '*') {
        p++;
        v *= atom();
    }

    return v;
}

i128 expr() {
    i128 v = term();
    while (p < S.size() && (S[p] == '+' || S[p] == '-')) {
        char o = S[p++];
        i128 w = term();
        v = o == '+' ? v + w : v - w;
    }

    return v;
}

int main(int argc, char **argv) {
    ifstream in(argv[1]), o1(argv[2]), o2(argv[3]);
    int n;
    in >> n;
    string t;

    getline(o2, t);
    string first;
    getline(o1, first);

    if (t == "NO SOLUTION" || first == "NO SOLUTION") {
        return (t == "NO SOLUTION") == (first == "NO SOLUTION") ? 0 : 1;
    }

    set<i128> seen;
    for (int i = 0; i < n; i++) {
        string e;
        in >> e;
        string line = i == 0 ? first : "";

        if (i) getline(o1, line);
        string stripped;

        for (char c : line)
            if (c != '(' && c != ')') stripped += c;

        if (stripped != e) {
            puts("khong dung bieu thuc goc");
            return 1;
        }

        S = line;
        p = 0;
        i128 v;
        try {
            v = expr();
            if (p != S.size()) throw 1;
        } catch (...) {
            puts("loi cu phap");
            return 1;
        }

        if (!seen.insert(v).second) {
            puts("trung gia tri");
            return 1;
        }
    }

    return 0;
}
