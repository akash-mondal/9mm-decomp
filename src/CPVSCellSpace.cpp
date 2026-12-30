#include "game/CPVSCellSpace.h"

static inline unsigned int cellIndexFromPosition(float value)
{
    if (!(value > 0.0f))
        value = 0.0f;
    if (value >= 4294967296.0f)
        return 0xffffffffU;
    if (value >= 2147483648.0f)
        return 0x80000000U + static_cast<unsigned int>(value - 2147483648.0f);
    return static_cast<unsigned int>(value);
}

CPVSCellSpace::CPVSCellSpace(const glitch::core::vector3df &origin,
                             const glitch::core::vector3df &xStep,
                             const glitch::core::vector3df &yStep,
                             const glitch::core::vector3df &zStep,
                             unsigned int width,
                             unsigned int height,
                             unsigned int depth)
    : m_unk_34(glitch::core::CMatrix4<float>::E_CONSTRUCTOR_2)
{
    m_unk_78 = width;
    m_unk_7C = height;
    m_unk_80 = depth;
    m_unk_0 = origin;
    m_unk_C = xStep;
    m_unk_18 = yStep;
    m_unk_24 = zStep;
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
    float deltaX = position.X - m_unk_0.X;
    float deltaY = position.Y - m_unk_0.Y;
    float deltaZ = position.Z - m_unk_0.Z;

    if (deltaX < 0.0f || deltaY < 0.0f || deltaZ < 0.0f)
        return -1;

    cellX = cellIndexFromPosition(deltaX / m_unk_C.X);
    cellY = cellIndexFromPosition(deltaY / m_unk_18.Y);
    unsigned int cellZIndex = cellIndexFromPosition(deltaZ / m_unk_24.Z);
    cellZ = cellZIndex;

    if (cellX < m_unk_78 && cellY < m_unk_7C && cellZIndex < m_unk_80)
        return static_cast<int>((cellY + cellZIndex * m_unk_7C) * m_unk_78 + cellX);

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

CPVSCellSpace::CPVSCellSpace()
    : m_unk_34(glitch::core::CMatrix4<float>::E_CONSTRUCTOR_2)
{
}
