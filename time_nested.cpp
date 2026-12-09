// Task B3: y = A * (B * x) with the matvec expression template.
//   lazy: y = A * (B * x);                         everything lazy
//   temp: tmp = B * x;  y = A * tmp;               inner product evaluated first
// Output: "n t_lazy t_temp", redirect to nested.txt.

#include <chrono>
#include <iostream>

#include "matrix.hpp"
#include "matvec_expression.hpp"
#include "vector.hpp"

using namespace tws;

// TODO (B3.1): reuse your timing function of B2 (copy it, or better: move it
// to a header timing.hpp and include it in both programs).

int main()
{
    for (int n = 25; n <= 800; n *= 2) {
        matrix<double> A(n, n), B(n, n);
        vector<double> x(n), y(n), tmp(n);
        randomize(A);
        randomize(B);
        randomize(x);

        // TODO (B3.2): time both versions and check that they give the same y.
        double t_lazy = 0, t_temp = 0;

        std::cout << n << " " << t_lazy << " " << t_temp << std::endl;
    }

    // TODO (B3.4): x = A * x on a 3x3 example, print x, then fix it.
    return 0;
}
