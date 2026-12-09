#ifndef TWS_MATRIX_EXPRESSIONS_HPP
#define TWS_MATRIX_EXPRESSIONS_HPP

// Task B4: matrix expression templates.
// A matrix expression must be a model of the concept tws::Matrix (matrix.hpp):
//   typename M::val_t,  m.num_rows(),  m.num_columns(),  m.size(),  m(i, j)

#include <cassert>
#include <utility>

#include "matrix.hpp"
#include "vector.hpp"

namespace tws {

// ---------------------------------------------------------------------------
// TODO (B4.1): matrix_minus<M1, M2> and operator-(M1, M2):  (A - B)(i, j)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// TODO (B4.2): lu_product<M>: the product L*U of the factors stored in one
// square matrix after an LU factorization (L unit lower triangular, strictly
// below the diagonal; U on and above the diagonal).
// (L*U)(i, j) is computed on demand from the packed matrix; no L, U or L*U
// matrix is ever stored.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// TODO (B4.3): row_permuted<M>: P*A, where P is given by ipiv as in HW3
// (row i was swapped with row ipiv[i], for i = 0, 1, ...).
// (P*A)(i, j) = A(p[i], j) for a permutation vector p that you build once
// in the constructor from ipiv.
// ---------------------------------------------------------------------------

}  // namespace tws

#endif
