// ./checker input out_sol out_trau: lech khong qua 0.011
#include <bits/stdc++.h>

int main(int argc, char **argv) {
    std::ifstream o1(argv[2]), o2(argv[3]);
    double a, b;
    if (!(o1 >> a) || !(o2 >> b)) return 1;

    if (fabs(a - b) > 0.011) {
        printf("%.4f vs %.4f\n", a, b);
        return 1;
    }

    return 0;
}
