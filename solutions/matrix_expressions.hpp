#ifndef TWS_MATRIX_EXPRESSIONS_HPP
#define TWS_MATRIX_EXPRESSIONS_HPP

// B4 solution: matrix expression templates.
// Each class is a model of tws::Matrix: val_t, num_rows(), num_columns(),
// size(), and operator()(i, j) const that returns a value.

#include <algorithm>
#include <cassert>
#include <utility>

#include "matrix.hpp"
#include "vector.hpp"

namespace tws {

// ---------------------------------------------------------------------------
// B4.1: A - B
// ---------------------------------------------------------------------------
template <Matrix M1, Matrix M2>
class matrix_minus {
   public:
    typedef decltype(typename M1::val_t() - typename M2::val_t()) val_t;

    matrix_minus(M1 const& a, M2 const& b) : a_(a), b_(b)
    {
        assert(a.num_rows() == b.num_rows());
        assert(a.num_columns() == b.num_columns());
    }

    int num_rows() const { return a_.num_rows(); }
    int num_columns() const { return a_.num_columns(); }
    int size() const { return num_rows() * num_columns(); }

    val_t operator()(int i, int j) const { return a_(i, j) - b_(i, j); }

   private:
    M1 const& a_;
    M2 const& b_;
};

template <Matrix M1, Matrix M2>
matrix_minus<M1, M2> operator-(M1 const& a, M2 const& b)
{
    return matrix_minus<M1, M2>(a, b);
}

// ---------------------------------------------------------------------------
// B4.2: L*U from the packed factors of a square LU.
//   L(i,k) = lu(i,k) for k < i,  L(i,i) = 1,  0 above the diagonal
//   U(k,j) = lu(k,j) for k <= j, 0 below the diagonal
// (L*U)(i,j) = sum over k <= min(i,j) of L(i,k) U(k,j); the last term
// (k = min(i,j)) involves the implicit 1 on the diagonal of L.
// Cost: 2 min(i,j) + 1 or 2 flops per element.
// ---------------------------------------------------------------------------
template <Matrix M>
class lu_product {
   public:
    typedef decltype(typename M::val_t() * typename M::val_t()) val_t;

    explicit lu_product(M const& lu) : lu_(lu)
    {
        assert(lu.num_rows() == lu.num_columns());
    }

    int num_rows() const { return lu_.num_rows(); }
    int num_columns() const { return lu_.num_columns(); }
    int size() const { return num_rows() * num_columns(); }

    val_t operator()(int i, int j) const
    {
        const int kmax = std::min(i, j);
        val_t s = 0;
        for (int k = 0; k < kmax; ++k) {
            s += lu_(i, k) * lu_(k, j);
        }
        if (i <= j) {
            s += lu_(i, j);              // L(i,i) = 1 times U(i,j)
        }
        else {
            s += lu_(i, j) * lu_(j, j);  // L(i,j) times U(j,j)
        }
        return s;
    }

   private:
    M const& lu_;
};

// ---------------------------------------------------------------------------
// B4.3: P*A with P given by ipiv (row i swapped with row ipiv[i], in order).
// Apply the same swaps to the index list 0, 1, ..., m-1: afterwards row i of
// P*A is row p[i] of A.
// The one allocation: p, m ints, once per expression (not per element).
// ---------------------------------------------------------------------------
template <Matrix M>
class row_permuted {
   public:
    typedef typename M::val_t val_t;

    row_permuted(M const& a, vector<int> const& ipiv) : a_(a), p_(a.num_rows())
    {
        for (int i = 0; i < a.num_rows(); ++i) {
            p_[i] = i;
        }
        for (int i = 0; i < ipiv.size(); ++i) {
            std::swap(p_[i], p_[ipiv[i]]);
        }
    }

    int num_rows() const { return a_.num_rows(); }
    int num_columns() const { return a_.num_columns(); }
    int size() const { return num_rows() * num_columns(); }

    val_t operator()(int i, int j) const { return a_(p_[i], j); }

   private:
    M const& a_;
    vector<int> p_;  // owned by value: computed here, nobody else has it
};

}  // namespace tws

#endif
