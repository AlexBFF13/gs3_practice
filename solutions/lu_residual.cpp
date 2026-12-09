// B4 solution: || P*A0 - L*U ||_F / || A0 ||_F with matrix expressions.

#include <cmath>
#include <iostream>
#include <limits>

#include "lu.hpp"  // HW3
#include "matrix.hpp"
#include "matrix_expressions.hpp"
#include "vector.hpp"

using namespace tws;

// B4.4: Frobenius norm of any Matrix. Column by column (j outer): for a
// stored matrix the inner loop walks down a column, contiguous in memory.
template <Matrix M>
double frobenius(M const& E)
{
    double s = 0;
    for (int j = 0; j < E.num_columns(); ++j) {
        for (int i = 0; i < E.num_rows(); ++i) {
            const double e = E(i, j);  // evaluated once, used twice
            s += e * e;
        }
    }
    return std::sqrt(s);
}

int main()
{
    for (int n : {1, 7, 64, 65, 300}) {
        matrix<double> A0(n, n);
        randomize(A0);

        matrix<double> A = A0;
        vector<int> ipiv(n);
        lu_v4<double>(A, ipiv);

        // B4.5: one statement; the temporaries (row_permuted, lu_product,
        // matrix_minus) live until the ';', so the references stay valid.
        const double res =
            frobenius(row_permuted(A0, ipiv) - lu_product(A)) / frobenius(A0);

        std::cout << "n = " << n << "  residual = " << res << "  ("
                  << res / std::numeric_limits<double>::epsilon()
                  << " eps)" << std::endl;
    }

    // B4.6: a mutation check: break one pivot, the residual must jump.
    const int n = 64;
    matrix<double> A0(n, n);
    randomize(A0);
    matrix<double> A = A0;
    vector<int> ipiv(n);
    lu_v4<double>(A, ipiv);
    ipiv[3] = (ipiv[3] + 1) % n;
    std::cout << "wrong ipiv: residual = "
              << frobenius(row_permuted(A0, ipiv) - lu_product(A)) / frobenius(A0)
              << std::endl;
    return 0;
}
