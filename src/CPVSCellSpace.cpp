#include "glitch/ps/PSConstants.h"
#include "game/CPVSCellSpace.h"
#include <emmintrin.h>
#include "glitch/core/CMatrix4.h"
#include "glitch/core/vector3d.h"
#include <cmath>
#include <cstring>


static inline unsigned int FloatToUnsigned(float value)
{
    __m128 scalar = _mm_set_ss(value);
    scalar = _mm_max_ss(scalar, _mm_setzero_ps());
    float clamped = _mm_cvtss_f32(scalar);
    unsigned int result = static_cast<unsigned int>(clamped);
    if (clamped >= 4294967296.0f)
        result = 0xffffffffU;
    return result;
}

CPVSCellSpace::CPVSCellSpace(const glitch::core::vector3df &origin,
                             const glitch::core::vector3df &xStep,
                             const glitch::core::vector3df &yStep,
                             const glitch::core::vector3df &zStep,
                             unsigned int width,
                             unsigned int height,
                             unsigned int depth)
    : m_unk_0(0.0f, 0.0f, 0.0f),
      m_unk_C(0.0f, 0.0f, 0.0f),
      m_unk_18(0.0f, 0.0f, 0.0f),
      m_unk_24(0.0f, 0.0f, 0.0f),
      m_unk_34(glitch::core::CMatrix4<float>::E_CONSTRUCTOR_2)
{
    m_unk_78 = width;
    m_unk_7C = height;
    m_unk_80 = depth;
    m_unk_0.X = origin.X;
    m_unk_0.Y = origin.Y;
    m_unk_0.Z = origin.Z;
    m_unk_C.X = xStep.X;
    m_unk_C.Y = xStep.Y;
    m_unk_C.Z = xStep.Z;
    m_unk_18.X = yStep.X;
    m_unk_18.Y = yStep.Y;
    m_unk_18.Z = yStep.Z;
    m_unk_24.X = zStep.X;
    m_unk_24.Y = zStep.Y;
    m_unk_24.Z = zStep.Z;
    m_unk_30 = false;
    calcTransMatrix();
}

int CPVSCellSpace::getCellForPosition(const glitch::core::vector3df &position) const
{
    unsigned int cellX;
    unsigned int cellY;
    unsigned int cellZ;

    return getCellForPositionXYZ(position, cellX, cellY, cellZ);
}

static inline unsigned int FloatToUnsignedT(float value)
{
    return static_cast<unsigned int>(value);
}

int CPVSCellSpace::getCellForPositionXYZ(const glitch::core::vector3df &position,
                                         unsigned int &cellX,
                                         unsigned int &cellY,
                                         unsigned int &cellZ) const
{
    glitch::core::vector3df delta = position - m_unk_0;
    if (delta.X < 0.0f || delta.Y < 0.0f)
        return -1;
    if (delta.Z < 0.0f)
        return -1;

    delta.X /= m_unk_C.X;
    cellX = FloatToUnsignedT(delta.X);

    delta.Y /= m_unk_18.Y;
    cellY = FloatToUnsignedT(delta.Y);

    delta.Z /= m_unk_24.Z;
    cellZ = FloatToUnsignedT(delta.Z);

    int result = -1;
    if (cellX < m_unk_78)
        if (cellY < m_unk_7C)
            if (cellZ < m_unk_80)
                result = static_cast<int>((cellY + cellZ * m_unk_7C) * m_unk_78 + cellX);

    return result;
}

CPVSCellSpace &CPVSCellSpace::operator=(const CPVSCellSpace &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_C = other.m_unk_C;
    m_unk_18 = other.m_unk_18;
    m_unk_24 = other.m_unk_24;
    m_unk_30 = other.m_unk_30;
    m_unk_34 = other.m_unk_34;
    m_unk_78 = other.m_unk_78;
    m_unk_7C = other.m_unk_7C;
    m_unk_80 = other.m_unk_80;
    return *this;
}

CPVSCellSpace::CPVSCellSpace() throw()
    : m_unk_0(0.0f, 0.0f, 0.0f),
      m_unk_C(0.0f, 0.0f, 0.0f),
      m_unk_18(0.0f, 0.0f, 0.0f),
      m_unk_24(0.0f, 0.0f, 0.0f)
{
}


void CPVSCellSpace::calcTransMatrix()
{
    glitch::core::vector3df c0 = m_unk_C;
    glitch::core::vector3df c1 = m_unk_18;
    glitch::core::vector3df c2 = m_unk_24;
    glitch::core::vector3df x = m_unk_C;
    glitch::core::vector3df y = m_unk_18;
    glitch::core::vector3df z = m_unk_24;

    x.normalize();
    y.normalize();
    z.normalize();

    glitch::core::matrix4 scale(glitch::core::matrix4::E_CONSTRUCTOR_2);
    scale.M[0] = 1.0f / std::sqrt(c0.X * c0.X + c0.Y * c0.Y + c0.Z * c0.Z);
    scale.M[5] = 1.0f / std::sqrt(c1.X * c1.X + c1.Y * c1.Y + c1.Z * c1.Z);
    scale.definitelyIdentityMatrix = false;
    scale.M[10] = 1.0f / std::sqrt(c2.X * c2.X + c2.Y * c2.Y + c2.Z * c2.Z);

    glitch::core::matrix4 rotation(glitch::core::matrix4::E_CONSTRUCTOR_2);
    rotation.M[0] = x.X;
    rotation.M[4] = x.Y;
    rotation.M[8] = x.Z;
    rotation.M[1] = y.X;
    rotation.M[5] = y.Y;
    rotation.M[9] = y.Z;
    rotation.M[2] = z.X;
    rotation.M[6] = z.Y;
    rotation.definitelyIdentityMatrix = false;
    rotation.M[10] = z.Z;

    glitch::core::matrix4 result = scale * rotation;
    std::memcpy(&m_unk_34, &result, 0x41);
}
