// Task B4: check an LU factorization of HW3 with matrix expression templates.
//   residual = || P*A0 - L*U ||_F / || A0 ||_F
// without storing P*A0, L, U or L*U.

#include <cmath>
#include <iostream>
#include <limits>

#include "lu.hpp"                 // your HW3 code
#include "matrix.hpp"
#include "matrix_expressions.hpp"
#include "vector.hpp"

using namespace tws;

// TODO (B4.4): Frobenius norm of any Matrix (also of an expression).

int main()
{
    for (int n : {1, 7, 64, 65, 300}) {
        matrix<double> A0(n, n);
        randomize(A0);

        matrix<double> A = A0;          // will hold L and U
        vector<int> ipiv(n);
        lu_v4<double>(A, ipiv);     // <double>: T cannot be deduced through the conversion to matrixview

        // TODO (B4.5): the relative residual, with one line that uses
        // row_permuted, lu_product and operator-.
        double res = 0;

        std::cout << "n = " << n << "  residual = " << res << "  ("
                  << res / std::numeric_limits<double>::epsilon()
                  << " eps)" << std::endl;
    }
    return 0;
}
