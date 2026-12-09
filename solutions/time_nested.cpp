// B3 solution: y = A * (B * x), lazy vs with a temporary.
// Output: "n t_lazy t_temp".   ./time_nested > nested.txt

#include <algorithm>
#include <cmath>
#include <iostream>

#include "matrix.hpp"
#include "matvec_expression.hpp"
#include "timing.hpp"
#include "vector.hpp"

using namespace tws;

int main()
{
    for (int n = 25; n <= 800; n *= 2) {
        matrix<double> A(n, n), B(n, n);
        vector<double> x(n), y(n), y_temp(n), tmp(n);
        randomize(A);
        randomize(B);
        randomize(x);

        // Lazy: every y[i] recomputes all n elements of B*x.
        const double t_lazy = time_min([&] { y = A * (B * x); }, 3, 0.5);

        // Temporary: B*x is evaluated once into tmp.
        const double t_temp = time_min([&] {
            tmp = B * x;
            y_temp = A * tmp;
        });

        // Same operations in the same order per element, so the results
        // agree to rounding (relative difference ~ eps).
        double diff = 0, ref = 0;
        for (int i = 0; i < n; ++i) {
            diff = std::max(diff, std::abs(y[i] - y_temp[i]));
            ref = std::max(ref, std::abs(y_temp[i]));
        }
        std::cerr << "n = " << n << " rel. diff " << diff / ref << std::endl;

        std::cout << n << " " << t_lazy << " " << t_temp << std::endl;
    }

    // B3.4: aliasing.
    matrix<double> A(3, 3);
    vector<double> x(3), x_ok(3);
    A(0, 0) = 1;  A(0, 1) = 2;  A(0, 2) = 3;
    A(1, 0) = 1;  A(1, 1) = -1; A(1, 2) = 0;
    A(2, 0) = 18; A(2, 1) = 22; A(2, 2) = 2;
    x[0] = 1; x[1] = 1; x[2] = 1;
    x_ok = x;

    x = A * x;                          // wrong: reads x while writing it
    x_ok = vector<double>(A * x_ok);    // right: evaluated into a new vector first

    std::cerr << "x = A*x               : " << x[0] << " " << x[1] << " " << x[2] << std::endl;
    std::cerr << "x = vector<double>(A*x): " << x_ok[0] << " " << x_ok[1] << " " << x_ok[2] << std::endl;
    return 0;
}
