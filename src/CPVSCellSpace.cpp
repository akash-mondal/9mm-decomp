#include "glitch/ps/PSConstants.h"
#include "game/CPVSCellSpace.h"
#include <emmintrin.h>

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

int CPVSCellSpace::getCellForPositionXYZ(const glitch::core::vector3df &position,
                                         unsigned int &cellX,
                                         unsigned int &cellY,
                                         unsigned int &cellZ) const
{
    glitch::core::vector3df delta = position - m_unk_0;
    if (delta.X < 0.0f || delta.Y < 0.0f || delta.Z < 0.0f)
        return -1;

    delta.X /= m_unk_C.X;
    cellX = FloatToUnsigned(delta.X);

    delta.Y /= m_unk_18.Y;
    cellY = FloatToUnsigned(delta.Y);

    delta.Z /= m_unk_24.Z;
    cellZ = FloatToUnsigned(delta.Z);

    if (cellX < m_unk_78)
        if (cellY < m_unk_7C)
            if (cellZ < m_unk_80)
                return static_cast<int>((cellY + cellZ * m_unk_7C) * m_unk_78 + cellX);

    return -1;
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
