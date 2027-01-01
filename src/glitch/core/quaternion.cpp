// glitch/core/quaternion.cpp
// The mathematics follow quaternion.h of the Irrlicht Engine 1.5 (zlib licence).
#include "glitch/core/quaternion.h"

namespace glitch {
namespace core {

template <class T0>
inline CMatrix4<T0>::CMatrix4(typename CMatrix4<T0>::eConstructor constructor) : definitelyIdentityMatrix(false)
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

static inline quaternion lerp(const quaternion &q1, const quaternion &q2, float time)
{
    const float scale = 1.0f - time;
    return (q1 * scale) + (q2 * time);
}

quaternion &quaternion::normalize()
{
    float amount = X;
    float amount2 = Y;
    float amount3 = Z;
    float amount4 = W;
    float amount5 = amount * amount + amount2 * amount2 + amount3 * amount3 + amount4 * amount4;
    if (amount5 == 1.0f) {
        return *this;
    }
    float amount6 = 1.0f / sqrtf(amount5);
    X = amount * amount6;
    Y = amount2 * amount6;
    Z = amount3 * amount6;
    W = amount4 * amount6;
    return *this;
}

quaternion quaternion::operator*(const quaternion &other) const
{
    quaternion tmp;

    tmp.W = (other.W * W) - (other.X * X) - (other.Y * Y) - (other.Z * Z);
    tmp.X = (other.W * X) + (other.X * W) + (other.Y * Z) - (other.Z * Y);
    tmp.Y = (other.W * Y) + (other.Y * W) + (other.Z * X) - (other.X * Z);
    tmp.Z = (other.W * Z) + (other.Z * W) + (other.X * Y) - (other.Y * X);

    return tmp;
}

quaternion &quaternion::slerp(quaternion q1, quaternion q2, float time)
{
    float angle = q1.dotProduct(q2);

    if (angle < 0.0f) {
        q1 *= -1.0f;
        angle *= -1.0f;
    }

    float scale;
    float invscale;
    if (angle + 1.0f > 0.05f) {
        if (1.0f - angle >= 0.05f) {
            const float theta = acosf(angle);
            const float invsintheta = reciprocal(sinf(theta));
            scale = sinf(theta * (1.0f - time)) * invsintheta;
            invscale = sinf(theta * time) * invsintheta;
            *this = (q1 * scale) + (q2 * invscale);
        } else {
            *this = lerp(q1, q2, time);
            normalize();
        }
    } else {
        q2.set(-q1.Y, q1.X, -q1.W, q1.Z);
        scale = sinf(PI * (0.5f - time));
        invscale = sinf(PI * time);
        *this = (q1 * scale) + (q2 * invscale);
    }

    return *this;
}

matrix4 quaternion::getMatrix() const
{
    matrix4 m(matrix4::EM4CONST_NOTHING);
    getMatrix_transposed(m);
    return m;
}

quaternion &quaternion::set(float x, float y, float z)
{
    double angle;

    angle = x * 0.5;
    const double sr = sin(angle);
    const double cr = cos(angle);

    angle = y * 0.5;
    const double sp = sin(angle);
    const double cp = cos(angle);

    angle = z * 0.5;
    const double sy = sin(angle);
    const double cy = cos(angle);

    const double cpcy = cp * cy;
    const double spcy = sp * cy;
    const double cpsy = cp * sy;
    const double spsy = sp * sy;

    X = static_cast<float>(sr * cpcy - cr * spsy);
    Y = static_cast<float>(cr * spcy + sr * cpsy);
    Z = static_cast<float>(cr * cpsy - sr * spcy);
    W = static_cast<float>(cr * cpcy + sr * spsy);

    return normalize();
}

}
}

namespace glitch { namespace core {

// the larger of the trace and the diagonal elements decides which part is found first
void quaternion::operator=(const matrix4 &m)
{
    const float trace = m[0] + m[5] + m[10];
    if (trace > 0.0f) {
        float s = sqrtf(trace + 1.0f);
        W = s * 0.5f;
        s = 0.5f / s;
        X = (m[9] - m[6]) * s;
        Y = (m[2] - m[8]) * s;
        Z = (m[4] - m[1]) * s;
    } else if (m[0] > m[5] && m[0] > m[10]) {
        float s = sqrtf(m[0] + 1.0f - m[5] - m[10]);
        X = s * 0.5f;
        s = 0.5f / s;
        Y = (m[1] + m[4]) * s;
        Z = (m[8] + m[2]) * s;
        W = (m[9] - m[6]) * s;
    } else if (m[5] > m[10]) {
        float s = sqrtf(m[5] + 1.0f - m[0] - m[10]);
        Y = s * 0.5f;
        s = 0.5f / s;
        X = (m[1] + m[4]) * s;
        Z = (m[6] + m[9]) * s;
        W = (m[2] - m[8]) * s;
    } else {
        float s = sqrtf(m[10] + 1.0f - m[0] - m[5]);
        Z = s * 0.5f;
        s = 0.5f / s;
        X = (m[2] + m[8]) * s;
        Y = (m[6] + m[9]) * s;
        W = (m[4] - m[1]) * s;
    }
    normalize();
}

void quaternion::getMatrix_transposed(matrix4 &dest) const
{
    const float x2 = X + X;
    const float xx = X * x2;
    const float y2 = Y + Y;
    const float z2 = Z + Z;
    const float zz = Z * z2;
    const float xy = x2 * Y;
    const float xz = x2 * Z;
    const float wx = x2 * W;
    const float yz = y2 * Z;
    const float wy = y2 * W;
    const float wz = z2 * W;
    const float yy = Y * y2;

    dest[0] = 1.0f - yy - zz;
    dest[4] = xy + wz;
    dest[8] = xz - wy;
    dest[12] = 0.0f;

    dest[1] = xy - wz;
    dest[5] = 1.0f - xx - zz;
    dest[9] = yz + wx;
    dest[13] = 0.0f;

    dest[2] = xz + wy;
    dest[6] = yz - wx;
    dest[10] = 1.0f - yy - xx;
    dest[14] = 0.0f;

    dest[3] = 0.0f;
    dest[7] = 0.0f;
    dest[11] = 0.0f;
    dest[15] = 1.0f;
}

void quaternion::toAngleAxis(float &angle, vector3df &axis) const
{
    const float scale = sqrtf(X*X + Y*Y + Z*Z);

    if (iszero(scale) || W > 1.0f || W < -1.0f) {
        angle = 0.0f;
        axis.X = 0.0f;
        axis.Y = 1.0f;
        axis.Z = 0.0f;
    } else {
        const float invscale = 1.0f / scale;
        angle = 2.0f * acosf(W);
        axis.X = X * invscale;
        axis.Y = Y * invscale;
        axis.Z = Z * invscale;
    }
}

vector3df quaternion::operator*(const vector3df &v) const
{
    const vector3df &qvec = reinterpret_cast<const vector3df &>(X);
    vector3df uv = v.crossProduct(qvec);
    vector3df uuv = uv.crossProduct(qvec);
    uv *= 2.0f * W;
    uuv *= 2.0f;

    return v + uv + uuv;
}

} }
