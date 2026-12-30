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
