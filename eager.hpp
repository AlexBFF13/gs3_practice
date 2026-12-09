#ifndef EAGER_HPP
#define EAGER_HPP

// "Normal" vector operations: every call computes its whole result at once
// and returns it in a new vector. They live in their own namespace, so they
// don't clash with the expression-template operators in the same program.

#include <cassert>

#include "matrix.hpp"
#include "vector.hpp"

namespace eager {

template <typename T>
tws::vector<T> add(const tws::vector<T>& a, const tws::vector<T>& b)
{
    assert(a.size() == b.size());
    tws::vector<T> result(a.size());
    for (int i = 0; i < a.size(); ++i) {
        result[i] = a[i] + b[i];
    }
    return result;
}

template <typename T>
tws::vector<T> scale(T s, const tws::vector<T>& v)
{
    tws::vector<T> result(v.size());
    for (int i = 0; i < v.size(); ++i) {
        result[i] = s * v[i];
    }
    return result;
}

template <typename T>
tws::vector<T> matvec(const tws::matrix<T>& A, const tws::vector<T>& x)
{
    assert(A.num_columns() == x.size());
    tws::vector<T> result(A.num_rows(), T(0));
    for (int j = 0; j < A.num_columns(); ++j) {
        for (int i = 0; i < A.num_rows(); ++i) {
            result[i] += A(i, j) * x[j];
        }
    }
    return result;
}

}  // namespace eager

#endif
