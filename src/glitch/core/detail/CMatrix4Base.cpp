// From Irrlicht 1.5 (zlib licence), altered to the engine of the game.
// Copyright (C) 2002-2008 Nikolaus Gebhardt
// For conditions of distribution and use, see copyright notice in irrlicht.h
#include "glitch/core/detail/CMatrix4Base.h"
#include "glitch/core/CMatrix4.h"

namespace glitch { namespace core { namespace detail {

template<typename T>
CMatrix4Base<T> *CMatrix4Base<T>::setbyproduct_nocheck(const CMatrix4Base<T> &other_a, const CMatrix4Base<T> &other_b)
{
    const T *m1 = other_a.M;
    const T *m2 = other_b.M;

    M[0] = m1[0]*m2[0] + m1[4]*m2[1] + m1[8]*m2[2] + m1[12]*m2[3];
    M[1] = m1[1]*m2[0] + m1[5]*m2[1] + m1[9]*m2[2] + m1[13]*m2[3];
    M[2] = m1[2]*m2[0] + m1[6]*m2[1] + m1[10]*m2[2] + m1[14]*m2[3];
    M[3] = m1[3]*m2[0] + m1[7]*m2[1] + m1[11]*m2[2] + m1[15]*m2[3];

    M[4] = m1[0]*m2[4] + m1[4]*m2[5] + m1[8]*m2[6] + m1[12]*m2[7];
    M[5] = m1[1]*m2[4] + m1[5]*m2[5] + m1[9]*m2[6] + m1[13]*m2[7];
    M[6] = m1[2]*m2[4] + m1[6]*m2[5] + m1[10]*m2[6] + m1[14]*m2[7];
    M[7] = m1[3]*m2[4] + m1[7]*m2[5] + m1[11]*m2[6] + m1[15]*m2[7];

    M[8] = m1[0]*m2[8] + m1[4]*m2[9] + m1[8]*m2[10] + m1[12]*m2[11];
    M[9] = m1[1]*m2[8] + m1[5]*m2[9] + m1[9]*m2[10] + m1[13]*m2[11];
    M[10] = m1[2]*m2[8] + m1[6]*m2[9] + m1[10]*m2[10] + m1[14]*m2[11];
    M[11] = m1[3]*m2[8] + m1[7]*m2[9] + m1[11]*m2[10] + m1[15]*m2[11];

    M[12] = m1[0]*m2[12] + m1[4]*m2[13] + m1[8]*m2[14] + m1[12]*m2[15];
    M[13] = m1[1]*m2[12] + m1[5]*m2[13] + m1[9]*m2[14] + m1[13]*m2[15];
    M[14] = m1[2]*m2[12] + m1[6]*m2[13] + m1[10]*m2[14] + m1[14]*m2[15];
    M[15] = m1[3]*m2[12] + m1[7]*m2[13] + m1[11]*m2[14] + m1[15]*m2[15];

    definitelyIdentityMatrix = false;
    return this;
}

template<typename T>
CMatrix4Base<T> *CMatrix4Base<T>::multEq(const CMatrix4Base<T> &other)
{
    if (other.definitelyIdentityMatrix)
        return this;
    if (definitelyIdentityMatrix) {
        *this = other;
        return this;
    }
    const CMatrix4Base<T> temp(*this);
    return setbyproduct_nocheck(temp, other);
}

template<typename T>
CMatrix4Base<T> CMatrix4Base<T>::mult(const CMatrix4Base<T> &other) const
{
    if (definitelyIdentityMatrix)
        return other;
    if (other.definitelyIdentityMatrix)
        return *this;
    const T *m1 = M;
    const T *m2 = other.M;
    return CMatrix4Base<T>(
        m1[3]*m2[12] + m1[7]*m2[13] + m1[11]*m2[14] + m1[15]*m2[15],
        m1[2]*m2[12] + m1[6]*m2[13] + m1[10]*m2[14] + m1[14]*m2[15],
        m1[1]*m2[12] + m1[5]*m2[13] + m1[9]*m2[14] + m1[13]*m2[15],
        m1[0]*m2[12] + m1[4]*m2[13] + m1[8]*m2[14] + m1[12]*m2[15],
        m1[3]*m2[8] + m1[7]*m2[9] + m1[11]*m2[10] + m1[15]*m2[11],
        m1[2]*m2[8] + m1[6]*m2[9] + m1[10]*m2[10] + m1[14]*m2[11],
        m1[1]*m2[8] + m1[5]*m2[9] + m1[9]*m2[10] + m1[13]*m2[11],
        m1[0]*m2[8] + m1[4]*m2[9] + m1[8]*m2[10] + m1[12]*m2[11],
        m1[3]*m2[4] + m1[7]*m2[5] + m1[11]*m2[6] + m1[15]*m2[7],
        m1[2]*m2[4] + m1[6]*m2[5] + m1[10]*m2[6] + m1[14]*m2[7],
        m1[1]*m2[4] + m1[5]*m2[5] + m1[9]*m2[6] + m1[13]*m2[7],
        m1[0]*m2[4] + m1[4]*m2[5] + m1[8]*m2[6] + m1[12]*m2[7],
        m1[3]*m2[0] + m1[7]*m2[1] + m1[11]*m2[2] + m1[15]*m2[3],
        m1[2]*m2[0] + m1[6]*m2[1] + m1[10]*m2[2] + m1[14]*m2[3],
        m1[1]*m2[0] + m1[5]*m2[1] + m1[9]*m2[2] + m1[13]*m2[3],
        m1[0]*m2[0] + m1[4]*m2[1] + m1[8]*m2[2] + m1[12]*m2[3]);
}

template CMatrix4Base<float> *CMatrix4Base<float>::setbyproduct_nocheck(const CMatrix4Base<float> &, const CMatrix4Base<float> &);
template CMatrix4Base<float> *CMatrix4Base<float>::multEq(const CMatrix4Base<float> &);
template CMatrix4Base<float> CMatrix4Base<float>::mult(const CMatrix4Base<float> &) const;

}}}
