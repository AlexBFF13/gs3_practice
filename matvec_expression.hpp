#ifndef TWS_MATVEC_EXPRESSION_HPP
#define TWS_MATVEC_EXPRESSION_HPP

#include "matrix.hpp"
#include "vector.hpp"

namespace tws {

template <Matrix M, Vector V>
class matvec {
   public:
    // The type of the matrix-vector product is the result of multiplying the
    // value type of the matrix with the value type of the vector.
    // So a double matrix times a float vector will result in a double vector.
    typedef decltype(typename M::val_t() * typename V::val_t()) val_t;

    typedef int idx_t;

    matvec(M const& Mat, V const& v) : Mat_(Mat), v_(v)
    {
        assert(Mat_.num_columns() == v_.size());
    }
    ~matvec() {}

    idx_t size() const { return Mat_.num_rows(); }

    val_t operator[](idx_t i) const
    {
        assert(i >= 0);
        assert(i < size());
        val_t sum = 0;
        for (idx_t j = 0; j < Mat_.num_columns(); ++j) {
            sum += Mat_(i, j) * v_[j];
        }
        return sum;
    }

   private:
    M const& Mat_;
    V const& v_;
};

template <Matrix M, Vector V>
matvec<M, V> operator*(M const& Mat, V const& v)
{
    return matvec<M, V>(Mat, v);
}

}  // namespace tws

#endif