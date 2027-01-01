// From Irrlicht 1.5 (zlib licence), altered to the engine of the game.
// Copyright (C) 2002-2008 Nikolaus Gebhardt
// For conditions of distribution and use, see copyright notice in irrlicht.h
#include "glitch/core/CMatrix4.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/vector2d.h"

namespace glitch { namespace core {

// Cramer's rule with the 2x2 determinants of the columns taken in pairs
template<typename T>
CMatrix4<T>::CMatrix4(typename CMatrix4<T>::eConstructor constructor)
    : definitelyIdentityMatrix(false)
{
    switch (constructor) {
    case EM4CONST_NOTHING:
    case EM4CONST_COPY:
        break;
    default:
        makeIdentity();
        break;
    }
}

template<typename T>
bool CMatrix4<T>::getInverse(CMatrix4<T> &out) const
{
    if (definitelyIdentityMatrix) {
        out = *this;
        return true;
    }

    const T a0 = M[10] * M[15] - M[11] * M[14];
    const T a1 = M[6] * M[15] - M[7] * M[14];
    const T a2 = M[6] * M[11] - M[7] * M[10];
    const T a3 = M[2] * M[15] - M[3] * M[14];
    const T a4 = M[2] * M[11] - M[3] * M[10];
    const T a5 = M[2] * M[7] - M[3] * M[6];
    const T b0 = M[8] * M[13] - M[9] * M[12];
    const T b1 = M[4] * M[13] - M[5] * M[12];
    const T b2 = M[4] * M[9] - M[5] * M[8];
    const T b3 = M[0] * M[13] - M[1] * M[12];
    const T b4 = M[0] * M[9] - M[1] * M[8];
    const T b5 = M[0] * M[5] - M[1] * M[4];

    const T determinant = a0 * b5 - a1 * b4 + a2 * b3 + a3 * b2 - a4 * b1 + a5 * b0;
    if (fabsf(determinant) <= 1.0e-6f)
        return false;

    out[0] = a0 * M[5] - a1 * M[9] + a2 * M[13];
    out[1] = a3 * M[9] - a0 * M[1] - a4 * M[13];
    out[2] = a1 * M[1] - a3 * M[5] + a5 * M[13];
    out[3] = a4 * M[5] - a2 * M[1] - a5 * M[9];
    out[4] = a1 * M[8] - a0 * M[4] - a2 * M[12];
    out[5] = a0 * M[0] - a3 * M[8] + a4 * M[12];
    out[6] = a3 * M[4] - a1 * M[0] - a5 * M[12];
    out[7] = a2 * M[0] - a4 * M[4] + a5 * M[8];
    out[8] = b0 * M[7] - b1 * M[11] + b2 * M[15];
    out[9] = b3 * M[11] - b0 * M[3] - b4 * M[15];
    out[10] = b1 * M[3] - b3 * M[7] + b5 * M[15];
    out[11] = b4 * M[7] - b2 * M[3] - b5 * M[11];
    out[12] = b1 * M[10] - b0 * M[6] - b2 * M[14];
    out[13] = b0 * M[2] - b3 * M[10] + b4 * M[14];
    out[14] = b3 * M[6] - b1 * M[2] - b5 * M[14];
    out[15] = b2 * M[2] - b4 * M[6] + b5 * M[10];

    const T scale = reciprocal(determinant);
    for (int i = 0; i < 16; ++i)
        out[i] *= scale;
    out.definitelyIdentityMatrix = definitelyIdentityMatrix;
    return true;
}

template<typename T>
CMatrix4<T>::CMatrix4(const CMatrix4<T> &other, typename CMatrix4<T>::eConstructor constructor)
    : definitelyIdentityMatrix(false)
{
    switch ( constructor )
    {
        case EM4CONST_IDENTITY:
            makeIdentity();
            break;
        case EM4CONST_NOTHING:
            break;
        case EM4CONST_COPY:
            *this = other;
            break;
        case EM4CONST_TRANSPOSED:
            other.getTransposed(*this);
            break;
        case EM4CONST_INVERSE:
            if (!other.getInverse(*this))
                memset(pointer(), 0, 16*sizeof(T));
            break;
        case EM4CONST_INVERSE_TRANSPOSED:
            if (!other.getInverse(*this))
                memset(pointer(), 0, 16*sizeof(T));
            else
                *this=getTransposed();
            break;
    }
}

template<typename T>
void CMatrix4<T>::multiplyWith1x4Matrix(T *matrix) const
{
    /*
    0  1  2  3
    4  5  6  7
    8  9  10 11
    12 13 14 15
    */

    T mat[4];
    mat[0] = matrix[0];
    mat[1] = matrix[1];
    mat[2] = matrix[2];
    mat[3] = matrix[3];

    matrix[0] = M[0]*mat[0] + M[4]*mat[1] + M[8]*mat[2] + M[12]*mat[3];
    matrix[1] = M[1]*mat[0] + M[5]*mat[1] + M[9]*mat[2] + M[13]*mat[3];
    matrix[2] = M[2]*mat[0] + M[6]*mat[1] + M[10]*mat[2] + M[14]*mat[3];
    matrix[3] = M[3]*mat[0] + M[7]*mat[1] + M[11]*mat[2] + M[15]*mat[3];
}

template<typename T>
void CMatrix4<T>::getTransposed(CMatrix4<T> &o) const
{
    o[ 0] = M[ 0];
    o[ 1] = M[ 4];
    o[ 2] = M[ 8];
    o[ 3] = M[12];

    o[ 4] = M[ 1];
    o[ 5] = M[ 5];
    o[ 6] = M[ 9];
    o[ 7] = M[13];

    o[ 8] = M[ 2];
    o[ 9] = M[ 6];
    o[10] = M[10];
    o[11] = M[14];

    o[12] = M[ 3];
    o[13] = M[ 7];
    o[14] = M[11];
    o[15] = M[15];
    o.definitelyIdentityMatrix=definitelyIdentityMatrix;
}

template<typename T>
CMatrix4<T> CMatrix4<T>::getTransposed() const
{
    CMatrix4<T> t ( EM4CONST_NOTHING );
    getTransposed ( t );
    return t;
}

template<typename T>
vector3d<T> CMatrix4<T>::getRotationDegrees() const
{
    const CMatrix4<T> &mat = *this;

    double Y = -asin(mat(0,2));
    const double C = cos(Y);
    Y *= RADTODEG64;

    double rotx, roty, X, Z;

    if (fabs(C)>ROUNDING_ERROR_64)
    {
        const double invC = 1.0/C;
        rotx = mat(2,2) * invC;
        roty = mat(1,2) * invC;
        X = atan2( roty, rotx ) * RADTODEG64;
        rotx = mat(0,0) * invC;
        roty = mat(0,1) * invC;
        Z = atan2( roty, rotx ) * RADTODEG64;
    }
    else
    {
        X = 0.0;
        rotx = mat(1,1);
        roty = -mat(1,0);
        Z = atan2( roty, rotx ) * RADTODEG64;
    }

    // fix values that get below zero
    // before it would set (!) values to 360
    // that where above 360:
    if (X < 0.0) X += 360.0;
    if (Y < 0.0) Y += 360.0;
    if (Z < 0.0) Z += 360.0;

    return vector3d<T>((T)X,(T)Y,(T)Z);
}

template<typename T>
CMatrix4<T> &CMatrix4<T>::setRotationRadians(const vector3d<T> &rotation)
{
    const double cr = cos( rotation.X );
    const double sr = sin( rotation.X );
    const double cp = cos( rotation.Y );
    const double sp = sin( rotation.Y );
    const double cy = cos( rotation.Z );
    const double sy = sin( rotation.Z );

    M[0] = (T)( cp*cy );
    M[1] = (T)( cp*sy );
    M[2] = (T)( -sp );

    const double srsp = sr*sp;
    const double crsp = cr*sp;

    M[4] = (T)( srsp*cy-cr*sy );
    M[5] = (T)( srsp*sy+cr*cy );
    M[6] = (T)( sr*cp );

    M[8] = (T)( crsp*cy+sr*sy );
    M[9] = (T)( crsp*sy-sr*cy );
    M[10] = (T)( cr*cp );
    definitelyIdentityMatrix=false;
    return *this;
}

template<typename T>
void CMatrix4<T>::transformBox(aabbox3d<T> &box) const
{
    if (definitelyIdentityMatrix)
        return;

    transformVect(box.MinEdge);
    transformVect(box.MaxEdge);
    box.repair();
}

template<typename T>
void CMatrix4<T>::transformBoxEx(aabbox3d<T> &box) const
{
    const float Amin[3] = {box.MinEdge.X, box.MinEdge.Y, box.MinEdge.Z};
    const float Amax[3] = {box.MaxEdge.X, box.MaxEdge.Y, box.MaxEdge.Z};

    float Bmin[3];
    float Bmax[3];

    Bmin[0] = Bmax[0] = M[12];
    Bmin[1] = Bmax[1] = M[13];
    Bmin[2] = Bmax[2] = M[14];

    const CMatrix4<T> &m = *this;

    for (unsigned int i = 0; i < 3; ++i)
    {
        for (unsigned int j = 0; j < 3; ++j)
        {
            const float a = m(j,i) * Amin[j];
            const float b = m(j,i) * Amax[j];

            if (a < b)
            {
                Bmin[i] += a;
                Bmax[i] += b;
            }
            else
            {
                Bmin[i] += b;
                Bmax[i] += a;
            }
        }
    }

    box.MinEdge.X = Bmin[0];
    box.MinEdge.Y = Bmin[1];
    box.MinEdge.Z = Bmin[2];

    box.MaxEdge.X = Bmax[0];
    box.MaxEdge.Y = Bmax[1];
    box.MaxEdge.Z = Bmax[2];
}

template<typename T>
bool CMatrix4<T>::makeInverse()
{
    if (definitelyIdentityMatrix)
        return true;

    CMatrix4<T> temp ( EM4CONST_NOTHING );

    if (getInverse(temp))
    {
        *this = temp;
        return true;
    }

    return false;
}

template<typename T>
CMatrix4<T> CMatrix4<T>::operator*(const CMatrix4<T> &m2) const
{
    const detail::CMatrix4Base<T> product = base().mult(m2.base());
    CMatrix4<T> result ( EM4CONST_NOTHING );
    memcpy(result.M, product.M, sizeof(result.M));
    result.definitelyIdentityMatrix = product.definitelyIdentityMatrix;
    return result;
}

template<typename T>
CMatrix4<T> &CMatrix4<T>::postScale(const vector3d<T> &scale)
{
    if (definitelyIdentityMatrix) {
        definitelyIdentityMatrix = false;
        M[0] = scale.X;
        M[5] = scale.Y;
        M[10] = scale.Z;
    } else {
        definitelyIdentityMatrix = false;
        M[0] *= scale.X;
        M[1] *= scale.X;
        M[2] *= scale.X;
        M[4] *= scale.Y;
        M[5] *= scale.Y;
        M[6] *= scale.Y;
        M[8] *= scale.Z;
        M[9] *= scale.Z;
        M[10] *= scale.Z;
    }
    return *this;
}

template<typename T>
bool CMatrix4<T>::isIdentity() const
{
    if (definitelyIdentityMatrix)
        return true;
    if (!equals( M[ 0], (T)1 ) ||
        !equals( M[ 5], (T)1 ) ||
        !equals( M[10], (T)1 ) ||
        !equals( M[15], (T)1 ))
        return false;

    for (int i=0; i<4; ++i)
        for (int j=0; j<4; ++j)
            if ((j != i) && (!iszero((*this)(i,j))))
                return false;

    definitelyIdentityMatrix=true;
    return true;
}

template<typename T>
CMatrix4<T> buildTextureTransform(T rotation, const vector2d<T> &center, const vector2d<T> &translation, const vector2d<T> &scale)
{
    const float c = cosf(rotation);
    const float s = sinf(rotation);
    CMatrix4<T> m(CMatrix4<T>::EM4CONST_NOTHING);
    m[0] = scale.X * c;
    m[1] = scale.Y * s;
    m[2] = 0;
    m[3] = 0;
    m[4] = -s * scale.X;
    m[5] = scale.Y * c;
    m[6] = 0;
    m[7] = 0;
    m[8] = (center.X - c * center.X + s * center.Y) * scale.X + translation.X;
    m[9] = (center.Y - s * center.X - c * center.Y) * scale.Y + translation.Y;
    m[10] = 1;
    m[11] = 0;
    m[12] = 0;
    m[13] = 0;
    m[14] = 0;
    m[15] = 1;
    return m;
}

// the types that the game uses
template CMatrix4<float> &CMatrix4<float>::postScale(const vector3d<float> &);
template bool CMatrix4<float>::isIdentity() const;
template CMatrix4<float> buildTextureTransform<float>(float, const vector2d<float> &, const vector2d<float> &, const vector2d<float> &);
template bool CMatrix4<float>::getInverse(CMatrix4<float> &) const;
template CMatrix4<float>::CMatrix4(const CMatrix4<float> &, CMatrix4<float>::eConstructor);
template void CMatrix4<float>::multiplyWith1x4Matrix(float *) const;
template void CMatrix4<float>::getTransposed(CMatrix4<float> &) const;
template CMatrix4<float> CMatrix4<float>::getTransposed() const;
template vector3d<float> CMatrix4<float>::getRotationDegrees() const;
template CMatrix4<float> &CMatrix4<float>::setRotationRadians(const vector3d<float> &);
template void CMatrix4<float>::transformBox(aabbox3d<float> &) const;
template void CMatrix4<float>::transformBoxEx(aabbox3d<float> &) const;
template bool CMatrix4<float>::makeInverse();
template CMatrix4<float> CMatrix4<float>::operator*(const CMatrix4<float> &) const;
template CMatrix4<float>::CMatrix4(CMatrix4<float>::eConstructor);

}}
