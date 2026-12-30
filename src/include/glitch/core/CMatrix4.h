#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/irrMath.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/core/rect.h"
#include "glitch/core/plane3d.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/detail/CMatrix4Base.h"

namespace glitch { namespace core {
// size about 0x44 (never allocated alone), from glitch::core::matrix4
template<typename T0> struct CMatrix4 {
    enum eConstructor {
        EM4CONST_NOTHING = 0, EM4CONST_COPY = 1, EM4CONST_IDENTITY = 2, EM4CONST_TRANSPOSED = 3, EM4CONST_INVERSE = 4, EM4CONST_INVERSE_TRANSPOSED = 5,
        E_CONSTRUCTOR_0 = 0, E_CONSTRUCTOR_1 = 1, E_CONSTRUCTOR_2 = 2, E_CONSTRUCTOR_4 = 4 // older names
    };
    // inlined everywhere in the original (from Irrlicht 1.5.1)
    FORCE_INLINE T0& operator()(const int row, const int col) { definitelyIdentityMatrix=false; return M[ row * 4 + col ]; }
    FORCE_INLINE const T0& operator()(const int row, const int col) const { return M[row * 4 + col]; }
    FORCE_INLINE T0& operator[](unsigned int index) { definitelyIdentityMatrix=false; return M[index]; }
    FORCE_INLINE const T0& operator[](unsigned int index) const { return M[index]; }
    FORCE_INLINE CMatrix4<T0> &operator=(const CMatrix4<T0> &other) { memcpy(this, &other, sizeof(M) + sizeof(bool)); return *this; }
    FORCE_INLINE CMatrix4<T0>& operator=(const T0& scalar)
    {
        for (int i = 0; i < 16; ++i)
            M[i]=scalar;
        definitelyIdentityMatrix=false;
        return *this;
    }
    FORCE_INLINE const T0* pointer() const { return M; }
    FORCE_INLINE T0* pointer() { definitelyIdentityMatrix=false; return M; }
    FORCE_INLINE bool operator==(const CMatrix4<T0> &other) const
    {
        if (definitelyIdentityMatrix && other.definitelyIdentityMatrix)
            return true;
        for (int i = 0; i < 16; ++i)
            if (M[i] != other.M[i])
                return false;
        return true;
    }
    FORCE_INLINE bool operator!=(const CMatrix4<T0> &other) const { return !(*this == other); }
    FORCE_INLINE CMatrix4<T0> operator+(const CMatrix4<T0> &other) const { CMatrix4<T0> temp(EM4CONST_NOTHING); for (int i = 0; i < 16; ++i) temp[i] = M[i] + other[i]; return temp; }
    FORCE_INLINE CMatrix4<T0> &operator+=(const CMatrix4<T0> &other) { for (int i = 0; i < 16; ++i) M[i] += other[i]; return *this; }
    FORCE_INLINE CMatrix4<T0> operator-(const CMatrix4<T0> &other) const { CMatrix4<T0> temp(EM4CONST_NOTHING); for (int i = 0; i < 16; ++i) temp[i] = M[i] - other[i]; return temp; }
    FORCE_INLINE CMatrix4<T0> &operator-=(const CMatrix4<T0> &other) { for (int i = 0; i < 16; ++i) M[i] -= other[i]; return *this; }
    FORCE_INLINE CMatrix4<T0> &setbyproduct(const CMatrix4<T0> &a, const CMatrix4<T0> &b) { base().setbyproduct(a.base(), b.base()); return *this; }
    FORCE_INLINE CMatrix4<T0> &setbyproduct_nocheck(const CMatrix4<T0> &a, const CMatrix4<T0> &b) { base().setbyproduct_nocheck(a.base(), b.base()); return *this; }
    FORCE_INLINE CMatrix4<T0> &operator*=(const CMatrix4<T0> &other) { base().multEq(other.base()); return *this; }
    FORCE_INLINE CMatrix4<T0> operator*(const T0 &scalar) const { CMatrix4<T0> temp(EM4CONST_NOTHING); for (int i = 0; i < 16; ++i) temp[i] = M[i] * scalar; return temp; }
    FORCE_INLINE CMatrix4<T0> &operator*=(const T0 &scalar) { for (int i = 0; i < 16; ++i) M[i] *= scalar; return *this; }
    FORCE_INLINE CMatrix4<T0>& makeIdentity()
    {
        memset(M, 0, 16*sizeof(T0));
        M[0] = (T0)1;
        M[5] = (T0)1;
        M[10] = (T0)1;
        M[15] = (T0)1;
        definitelyIdentityMatrix=true;
        return *this;
    }
    FORCE_INLINE CMatrix4<T0>& setTranslation(const vector3d<T0>& translation)
    {
        M[12] = translation.X;
        M[13] = translation.Y;
        M[14] = translation.Z;
        definitelyIdentityMatrix=false;
        return *this;
    }
    FORCE_INLINE vector3d<T0> getTranslation() const { return vector3d<T0>(M[12], M[13], M[14]); }
    FORCE_INLINE CMatrix4<T0>& setInverseTranslation(const vector3d<T0>& translation)
    {
        M[12] = -translation.X;
        M[13] = -translation.Y;
        M[14] = -translation.Z;
        definitelyIdentityMatrix=false;
        return *this;
    }
    FORCE_INLINE CMatrix4<T0>& setRotationDegrees(const vector3d<T0>& rotation) { return setRotationRadians(rotation * core::DEGTORAD); }
    FORCE_INLINE CMatrix4<T0>& setInverseRotationRadians(const vector3d<T0>& rotation)
    {
        double cr = cos(rotation.X);
        double sr = sin(rotation.X);
        double cp = cos(rotation.Y);
        double sp = sin(rotation.Y);
        double cy = cos(rotation.Z);
        double sy = sin(rotation.Z);
        M[0] = (T0)(cp*cy);
        M[4] = (T0)(cp*sy);
        M[8] = (T0)(-sp);
        double srsp = sr*sp;
        double crsp = cr*sp;
        M[1] = (T0)(srsp*cy-cr*sy);
        M[5] = (T0)(srsp*sy+cr*cy);
        M[9] = (T0)(sr*cp);
        M[2] = (T0)(crsp*cy+sr*sy);
        M[6] = (T0)(crsp*sy-sr*cy);
        M[10] = (T0)(cr*cp);
        definitelyIdentityMatrix=false;
        return *this;
    }
    FORCE_INLINE CMatrix4<T0>& setInverseRotationDegrees(const vector3d<T0>& rotation) { return setInverseRotationRadians(rotation * core::DEGTORAD); }
    FORCE_INLINE CMatrix4<T0>& setScale(const vector3d<T0>& scale)
    {
        M[0] = scale.X;
        M[5] = scale.Y;
        M[10] = scale.Z;
        definitelyIdentityMatrix=false;
        return *this;
    }
    FORCE_INLINE CMatrix4<T0>& setScale(const T0 scale) { return setScale(vector3d<T0>(scale,scale,scale)); }
    FORCE_INLINE void inverseTranslateVect(vector3df& vect) const { vect.X = vect.X-M[12]; vect.Y = vect.Y-M[13]; vect.Z = vect.Z-M[14]; }
    FORCE_INLINE void inverseRotateVect(vector3df& vect) const
    {
        vector3df tmp = vect;
        vect.X = tmp.X*M[0] + tmp.Y*M[1] + tmp.Z*M[2];
        vect.Y = tmp.X*M[4] + tmp.Y*M[5] + tmp.Z*M[6];
        vect.Z = tmp.X*M[8] + tmp.Y*M[9] + tmp.Z*M[10];
    }
    FORCE_INLINE void rotateVect(vector3df& vect) const
    {
        vector3df tmp = vect;
        vect.X = tmp.X*M[0] + tmp.Y*M[4] + tmp.Z*M[8];
        vect.Y = tmp.X*M[1] + tmp.Y*M[5] + tmp.Z*M[9];
        vect.Z = tmp.X*M[2] + tmp.Y*M[6] + tmp.Z*M[10];
    }
    FORCE_INLINE void rotateVect(vector3df& out, const vector3df& in) const
    {
        out.X = in.X*M[0] + in.Y*M[4] + in.Z*M[8];
        out.Y = in.X*M[1] + in.Y*M[5] + in.Z*M[9];
        out.Z = in.X*M[2] + in.Y*M[6] + in.Z*M[10];
    }
    FORCE_INLINE void rotateVect(T0 *out, const vector3df& in) const
    {
        out[0] = in.X*M[0] + in.Y*M[4] + in.Z*M[8];
        out[1] = in.X*M[1] + in.Y*M[5] + in.Z*M[9];
        out[2] = in.X*M[2] + in.Y*M[6] + in.Z*M[10];
    }
    FORCE_INLINE void transformVect(vector3df& vect) const
    {
        float vector[3];
        vector[0] = vect.X*M[0] + vect.Y*M[4] + vect.Z*M[8] + M[12];
        vector[1] = vect.X*M[1] + vect.Y*M[5] + vect.Z*M[9] + M[13];
        vector[2] = vect.X*M[2] + vect.Y*M[6] + vect.Z*M[10] + M[14];
        vect.X = vector[0];
        vect.Y = vector[1];
        vect.Z = vector[2];
    }
    FORCE_INLINE void transformVect(vector3df& out, const vector3df& in) const
    {
        out.X = in.X*M[0] + in.Y*M[4] + in.Z*M[8] + M[12];
        out.Y = in.X*M[1] + in.Y*M[5] + in.Z*M[9] + M[13];
        out.Z = in.X*M[2] + in.Y*M[6] + in.Z*M[10] + M[14];
    }
    FORCE_INLINE void transformVect(T0 *out, const vector3df &in) const
    {
        out[0] = in.X*M[0] + in.Y*M[4] + in.Z*M[8] + M[12];
        out[1] = in.X*M[1] + in.Y*M[5] + in.Z*M[9] + M[13];
        out[2] = in.X*M[2] + in.Y*M[6] + in.Z*M[10] + M[14];
        out[3] = in.X*M[3] + in.Y*M[7] + in.Z*M[11] + M[15];
    }
    FORCE_INLINE void translateVect(vector3df& vect) const { vect.X = vect.X+M[12]; vect.Y = vect.Y+M[13]; vect.Z = vect.Z+M[14]; }
    FORCE_INLINE void transformPlane(plane3d<float> &plane) const
    {
        vector3df member;
        transformVect(member, plane.getMemberPoint());
        CMatrix4<T0> transposedInverse(*this, EM4CONST_INVERSE_TRANSPOSED);
        vector3df normal = plane.Normal;
        transposedInverse.transformVect(normal);
        plane.setPlane(member, normal);
    }
    FORCE_INLINE void transformPlane(const plane3d<float> &in, plane3d<float> &out) const { out = in; transformPlane(out); }
    FORCE_INLINE bool getInversePrimitive(CMatrix4<T0>& out) const
    {
        out.M[0 ] = M[0];
        out.M[1 ] = M[4];
        out.M[2 ] = M[8];
        out.M[3 ] = 0;
        out.M[4 ] = M[1];
        out.M[5 ] = M[5];
        out.M[6 ] = M[9];
        out.M[7 ] = 0;
        out.M[8 ] = M[2];
        out.M[9 ] = M[6];
        out.M[10] = M[10];
        out.M[11] = 0;
        out.M[12] = (T0)-(M[12]*M[0] + M[13]*M[1] + M[14]*M[2]);
        out.M[13] = (T0)-(M[12]*M[4] + M[13]*M[5] + M[14]*M[6]);
        out.M[14] = (T0)-(M[12]*M[8] + M[13]*M[9] + M[14]*M[10]);
        out.M[15] = 1;
        out.definitelyIdentityMatrix = definitelyIdentityMatrix;
        return true;
    }
    FORCE_INLINE CMatrix4<T0>& buildShadowMatrix(const vector3df& light, plane3df plane, float point=1.0f)
    {
        plane.Normal.normalize();
        const float d = plane.Normal.dotProduct(light);
        M[ 0] = (T0)(-plane.Normal.X * light.X + d);
        M[ 1] = (T0)(-plane.Normal.X * light.Y);
        M[ 2] = (T0)(-plane.Normal.X * light.Z);
        M[ 3] = (T0)(-plane.Normal.X * point);
        M[ 4] = (T0)(-plane.Normal.Y * light.X);
        M[ 5] = (T0)(-plane.Normal.Y * light.Y + d);
        M[ 6] = (T0)(-plane.Normal.Y * light.Z);
        M[ 7] = (T0)(-plane.Normal.Y * point);
        M[ 8] = (T0)(-plane.Normal.Z * light.X);
        M[ 9] = (T0)(-plane.Normal.Z * light.Y);
        M[10] = (T0)(-plane.Normal.Z * light.Z + d);
        M[11] = (T0)(-plane.Normal.Z * point);
        M[12] = (T0)(-plane.D * light.X);
        M[13] = (T0)(-plane.D * light.Y);
        M[14] = (T0)(-plane.D * light.Z);
        M[15] = (T0)(-plane.D * point + d);
        definitelyIdentityMatrix=false;
        return *this;
    }
    FORCE_INLINE CMatrix4<T0>& buildNDCToDCMatrix(const rect<int>& viewport, float zScale)
    {
        const float scaleX = (viewport.getWidth() - 0.75f) / 2.0f;
        const float scaleY = -(viewport.getHeight() - 0.75f) / 2.0f;
        const float dx = -0.5f + ((viewport.m_unk_0 + viewport.m_unk_8) / 2.0f);
        const float dy = -0.5f + ((viewport.m_unk_4 + viewport.m_unk_C) / 2.0f);
        makeIdentity();
        M[12] = (T0)dx;
        M[13] = (T0)dy;
        return setScale(vector3d<T0>((T0)scaleX, (T0)scaleY, (T0)zScale));
    }
    FORCE_INLINE CMatrix4<T0> interpolate(const CMatrix4<T0>& b, float time) const
    {
        CMatrix4<T0> mat(EM4CONST_NOTHING);
        for (unsigned int i=0; i < 16; i += 4)
        {
            mat.M[i+0] = (T0)(M[i+0] + (b.M[i+0] - M[i+0]) * time);
            mat.M[i+1] = (T0)(M[i+1] + (b.M[i+1] - M[i+1]) * time);
            mat.M[i+2] = (T0)(M[i+2] + (b.M[i+2] - M[i+2]) * time);
            mat.M[i+3] = (T0)(M[i+3] + (b.M[i+3] - M[i+3]) * time);
        }
        return mat;
    }
    FORCE_INLINE CMatrix4<T0>& setTextureRotationCenter(float rotateRad)
    {
        const float c = cosf(rotateRad);
        const float s = sinf(rotateRad);
        M[0] = (T0)c;
        M[1] = (T0)s;
        M[4] = (T0)-s;
        M[5] = (T0)c;
        M[8] = (T0)(0.5f * (s - c) + 0.5f);
        M[9] = (T0)(-0.5f * (s + c) + 0.5f);
        definitelyIdentityMatrix = definitelyIdentityMatrix && (rotateRad==0.0f);
        return *this;
    }
    FORCE_INLINE CMatrix4<T0>& setTextureTranslate(float x, float y)
    {
        M[8] = (T0)x;
        M[9] = (T0)y;
        definitelyIdentityMatrix = definitelyIdentityMatrix && (x==0.0f) && (y==0.0f);
        return *this;
    }
    FORCE_INLINE CMatrix4<T0>& setTextureTranslateTransposed(float x, float y)
    {
        M[2] = (T0)x;
        M[6] = (T0)y;
        definitelyIdentityMatrix = definitelyIdentityMatrix && (x==0.0f) && (y==0.0f) ;
        return *this;
    }
    FORCE_INLINE CMatrix4<T0>& setTextureScale(float sx, float sy)
    {
        M[0] = (T0)sx;
        M[5] = (T0)sy;
        definitelyIdentityMatrix = definitelyIdentityMatrix && (sx==1.0f) && (sy==1.0f);
        return *this;
    }
    FORCE_INLINE CMatrix4<T0>& setTextureScaleCenter(float sx, float sy)
    {
        M[0] = (T0)sx;
        M[5] = (T0)sy;
        M[8] = (T0)(0.5f - 0.5f * sx);
        M[9] = (T0)(0.5f - 0.5f * sy);
        definitelyIdentityMatrix = definitelyIdentityMatrix && (sx==1.0f) && (sy==1.0f);
        return *this;
    }
    FORCE_INLINE CMatrix4<T0>& setM(const T0* data) { memcpy(M,data, 16*sizeof(T0)); definitelyIdentityMatrix = false; return *this; }
    FORCE_INLINE void setDefinitelyIdentityMatrix(bool isDefinitelyIdentityMatrix) { definitelyIdentityMatrix = isDefinitelyIdentityMatrix; }
    FORCE_INLINE bool getDefinitelyIdentityMatrix() const { return definitelyIdentityMatrix; }
    FORCE_INLINE detail::CMatrix4Base<T0> &base() { return *reinterpret_cast<detail::CMatrix4Base<T0> *>(this); }
    FORCE_INLINE const detail::CMatrix4Base<T0> &base() const { return *reinterpret_cast<const detail::CMatrix4Base<T0> *>(this); }

    // real functions of the program
    HEADER_INLINE CMatrix4(const glitch::core::CMatrix4<T0> &, typename glitch::core::CMatrix4<T0>::eConstructor constructor = EM4CONST_COPY); // 0x2396a
    CMatrix4() : definitelyIdentityMatrix(false)
    {
        __builtin_memset(M, 0, 16 * sizeof(T0));
        M[0] = static_cast<T0>(1);
        M[5] = static_cast<T0>(1);
        M[10] = static_cast<T0>(1);
        M[15] = static_cast<T0>(1);
        definitelyIdentityMatrix = true;
    }
    HEADER_INLINE CMatrix4(typename glitch::core::CMatrix4<T0>::eConstructor constructor); // 0x89b34
    HEADER_INLINE void multiplyWith1x4Matrix(T0 *) const; // 0x232ea
    HEADER_INLINE void getTransposed(glitch::core::CMatrix4<T0> &) const; // 0x233be
    HEADER_INLINE bool getInverse(glitch::core::CMatrix4<T0> &) const; // 0x234a0
    HEADER_INLINE glitch::core::CMatrix4<T0> getTransposed() const; // 0x23942
    HEADER_INLINE glitch::core::vector3d<T0> getRotationDegrees() const; // 0x75f38
    HEADER_INLINE glitch::core::CMatrix4<T0> &setRotationRadians(const glitch::core::vector3d<T0> &); // 0x78718
    HEADER_INLINE glitch::core::CMatrix4<T0> &postScale(const glitch::core::vector3d<T0> &); // 0x937ee
    HEADER_INLINE void transformBox(glitch::core::aabbox3d<T0> &) const; // 0xe670e
    HEADER_INLINE glitch::core::CMatrix4<T0> operator*(const glitch::core::CMatrix4<T0> &) const; // 0xeda4c
    HEADER_INLINE bool makeInverse(); // 0xef99e
    HEADER_INLINE void transformBoxEx(glitch::core::aabbox3d<T0> &) const; // 0x11021e
    HEADER_INLINE glitch::core::vector3d<T0> getScale() const; // 0x3656a4
    HEADER_INLINE bool isIdentity() const; // 0x373150

    T0 M[16]; // +0x0
    mutable bool definitelyIdentityMatrix; // +0x40
    char pad_41[3]; // +0x41
};
template<typename T0> FORCE_INLINE CMatrix4<T0> operator*(const T0 scalar, const CMatrix4<T0> &mat) { return mat * scalar; }

}}
