#include "glitch/ps/PDSphere.h"
#include "functions.h"
#include "globals.h"

bool glitch::ps::PDSphere::getType() const
{
    return 1;
}

float glitch::ps::PDSphere::size() const
{
    return m_unk_24;
}

void glitch::ps::PDSphere::transform(const glitch::core::matrix4 &matrix42)
{
    float amount = matrix42.M[0xe];
    float amount2 = matrix42.M[0xd];
    m_unk_4.X = matrix42.M[0xc];
    m_unk_4.Y = amount2;
    m_unk_4.Z = amount;
}

glitch::ps::PDSphere::~PDSphere()
{
}

bool glitch::ps::PDSphere::within(const glitch::core::vector3df &vector3df2) const
{
    float amount = vector3df2.Z - m_unk_4.Z, v1 = vector3df2.Y - m_unk_4.Y, v3 = vector3df2.X - m_unk_4.X, v4 = v3 * v3 + v1 * v1 + amount * amount;
    return v4 <= m_unk_18 ? m_unk_1C <= v4 : 0;
}
