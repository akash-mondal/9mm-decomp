#include "game/CPVSCellSpace.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/vector3d.h"
#include <cmath>
#include <cstring>

void CPVSCellSpace::calcTransMatrix()
{
    glitch::core::vector3df x = m_unk_C;
    glitch::core::vector3df y = m_unk_18;
    glitch::core::vector3df z = m_unk_24;

    x.normalize();
    y.normalize();
    z.normalize();

    glitch::core::matrix4 scale(glitch::core::matrix4::E_CONSTRUCTOR_2);
    scale.M[0] = 1.0f / std::sqrt(m_unk_C.X * m_unk_C.X + m_unk_C.Y * m_unk_C.Y + m_unk_C.Z * m_unk_C.Z);
    scale.M[5] = 1.0f / std::sqrt(m_unk_18.X * m_unk_18.X + m_unk_18.Y * m_unk_18.Y + m_unk_18.Z * m_unk_18.Z);
    scale.definitelyIdentityMatrix = false;
    scale.M[10] = 1.0f / std::sqrt(m_unk_24.X * m_unk_24.X + m_unk_24.Y * m_unk_24.Y + m_unk_24.Z * m_unk_24.Z);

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
