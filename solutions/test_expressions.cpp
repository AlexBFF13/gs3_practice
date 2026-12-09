// Task B1: test of the new expressions (same file as ../test_expressions.cpp).
// It only compiles once vector_negate and vector_product exist.

#include <algorithm>
#include <cmath>
#include <iostream>

#include "vector.hpp"
#include "vector_expressions.hpp"

using namespace tws;

template <Vector V1, Vector V2>
double max_diff(const V1& x, const V2& y)
{
    double d = 0;
    for (int i = 0; i < x.size(); ++i) {
        d = std::max(d, std::abs(double(x[i]) - double(y[i])));
    }
    return d;
}

int main()
{
    const int n = 7;
    vector<double> a(n), b(n), c(n);
    vector<float> f(n);
    randomize(a);
    randomize(b);
    randomize(c);
    randomize(f);

    vector<double> z1 = -a;
    vector<double> z2 = a * b;
    vector<double> z3 = -(a * b) + 2.0 * c - a;
    vector<double> z4 = a * f;

    vector<double> r1(n), r2(n), r3(n), r4(n);
    for (int i = 0; i < n; ++i) {
        r1[i] = -a[i];
        r2[i] = a[i] * b[i];
        r3[i] = -(a[i] * b[i]) + 2.0 * c[i] - a[i];
        r4[i] = a[i] * f[i];
    }

    std::cout << "-a                : " << max_diff(z1, r1) << std::endl;
    std::cout << "a * b             : " << max_diff(z2, r2) << std::endl;
    std::cout << "-(a*b) + 2c - a   : " << max_diff(z3, r3) << std::endl;
    std::cout << "a * f (float)     : " << max_diff(z4, r4) << std::endl;
    return 0;
}
