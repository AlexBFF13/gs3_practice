#ifndef TWS_VECTOR_EXPRESSIONS_HPP
#define TWS_VECTOR_EXPRESSIONS_HPP

#include <cassert>

#include "vector.hpp"

namespace tws {

// ---------------------------------------------------------------------------
// v1 + v2
// ---------------------------------------------------------------------------
template <Vector V1, Vector V2>
class vector_sum {
   public:
    typedef decltype(typename V1::val_t() + typename V2::val_t()) val_t;
    typedef int idx_t;

    vector_sum(V1 const& v1, V2 const& v2) : v1_(v1), v2_(v2)
    {
        assert(v1.size() == v2.size());
    }

    idx_t size() const { return v1_.size(); }

    val_t operator[](idx_t i) const
    {
        assert(i >= 0);
        assert(i < size());
        return v1_[i] + v2_[i];
    }

   private:
    V1 const& v1_;
    V2 const& v2_;
};

template <Vector V1, Vector V2>
vector_sum<V1, V2> operator+(V1 const& v1, V2 const& v2)
{
    return vector_sum<V1, V2>(v1, v2);
}

// ---------------------------------------------------------------------------
// v1 - v2
// ---------------------------------------------------------------------------
template <Vector V1, Vector V2>
class vector_minus {
   public:
    typedef decltype(typename V1::val_t() - typename V2::val_t()) val_t;
    typedef int idx_t;

    vector_minus(V1 const& v1, V2 const& v2) : v1_(v1), v2_(v2)
    {
        assert(v1.size() == v2.size());
    }

    idx_t size() const { return v1_.size(); }

    val_t operator[](idx_t i) const
    {
        assert(i >= 0);
        assert(i < size());
        return v1_[i] - v2_[i];
    }

   private:
    V1 const& v1_;
    V2 const& v2_;
};

template <Vector V1, Vector V2>
vector_minus<V1, V2> operator-(V1 const& v1, V2 const& v2)
{
    return vector_minus<V1, V2>(v1, v2);
}

// ---------------------------------------------------------------------------
// s * v and v * s
// ---------------------------------------------------------------------------
template <Scalar S, Vector V>
class scalar_vector_multiply {
   public:
    typedef decltype(S() * typename V::val_t()) val_t;
    typedef int idx_t;

    scalar_vector_multiply(S const& s, V const& v) : s_(s), v_(v) {}

    idx_t size() const { return v_.size(); }

    val_t operator[](idx_t i) const
    {
        assert(i >= 0);
        assert(i < size());
        return s_ * v_[i];
    }

   private:
    S s_;
    V const& v_;
};

template <Scalar S, Vector V>
scalar_vector_multiply<S, V> operator*(S const& s, V const& v)
{
    return scalar_vector_multiply<S, V>(s, v);
}

template <Vector V, Scalar S>
scalar_vector_multiply<S, V> operator*(V const& v, S const& s)
{
    return scalar_vector_multiply<S, V>(s, v);
}

// ---------------------------------------------------------------------------
// B1.1: unary minus, -v. One operand, so one template parameter.
// ---------------------------------------------------------------------------
template <Vector V>
class vector_negate {
   public:
    typedef decltype(-typename V::val_t()) val_t;
    typedef int idx_t;

    explicit vector_negate(V const& v) : v_(v) {}

    idx_t size() const { return v_.size(); }

    val_t operator[](idx_t i) const
    {
        assert(i >= 0);
        assert(i < size());
        return -v_[i];
    }

   private:
    V const& v_;
};

// One argument = the unary operator-. The binary one above takes two.
template <Vector V>
vector_negate<V> operator-(V const& v)
{
    return vector_negate<V>(v);
}

// ---------------------------------------------------------------------------
// B1.2: element-wise product, v1 * v2. Same shape as vector_sum.
// No ambiguity with s * v: an int or double is not a Vector, a vector is not
// a Scalar, so exactly one operator* matches each call.
// ---------------------------------------------------------------------------
template <Vector V1, Vector V2>
class vector_product {
   public:
    typedef decltype(typename V1::val_t() * typename V2::val_t()) val_t;
    typedef int idx_t;

    vector_product(V1 const& v1, V2 const& v2) : v1_(v1), v2_(v2)
    {
        assert(v1.size() == v2.size());
    }

    idx_t size() const { return v1_.size(); }

    val_t operator[](idx_t i) const
    {
        assert(i >= 0);
        assert(i < size());
        return v1_[i] * v2_[i];
    }

   private:
    V1 const& v1_;
    V2 const& v2_;
};

template <Vector V1, Vector V2>
vector_product<V1, V2> operator*(V1 const& v1, V2 const& v2)
{
    return vector_product<V1, V2>(v1, v2);
}

}  // namespace tws

#endif
