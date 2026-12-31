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
