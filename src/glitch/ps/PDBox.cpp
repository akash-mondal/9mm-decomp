#include "glitch/ps/PDBox.h"
#include "functions.h"
#include "globals.h"

float glitch::ps::PDBox::size() const
{
    return m_unk_28;
}

bool glitch::ps::PDBox::getType() const
{
    return 0;
}

glitch::ps::PDBox::~PDBox()
{
}

bool glitch::ps::PDBox::within(const glitch::core::vector3df &vector3df2) const
{
    return !(!(vector3df2.X < m_unk_4.X) && !(m_unk_10.X < vector3df2.X) && !(vector3df2.Y < m_unk_4.Y) && !(m_unk_10.Y < vector3df2.Y) && !(vector3df2.Z < m_unk_4.Z)) ? 0 : !(m_unk_10.Z < vector3df2.Z);
}

glitch::ps::PDBox::PDBox(const glitch::core::vector3df &vector3df2, const glitch::core::vector3df &vector3df3)
{
    m_unk_4.X = 0.0f;
    m_unk_4.Y = 0.0f;
    m_unk_4.Z = 0.0f;
    m_unk_10.X = 0.0f;
    m_unk_10.Y = 0.0f;
    m_unk_10.Z = 0.0f;
    m_unk_1C = 0.0f;
    m_unk_20 = 0.0f;
    m_unk_24 = 0.0f;
    m_unk_38 = 0.0f;
    m_unk_3C = 0.0f;
    m_unk_40 = 0.0f;
    m_unk_44 = 0.0f;
    m_unk_48 = 0.0f;
    m_unk_4C = 0.0f;
    m_unk_50 = 0.0f;
    m_unk_54 = 0.0f;
    m_unk_58 = 0.0f;
    m_unk_4.X = vector3df2.X;
    m_unk_4.Y = vector3df2.Y;
    m_unk_4.Z = vector3df2.Z;
    m_unk_10.X = vector3df3.X;
    m_unk_10.Y = vector3df3.Y;
    m_unk_10.Z = vector3df3.Z;
    if (vector3df3.X < vector3df2.X) {
        m_unk_4.X = vector3df3.X;
        m_unk_10.X = vector3df2.X;
    }
    if (vector3df3.Y < vector3df2.Y) {
        m_unk_4.Y = vector3df3.Y;
        m_unk_10.Y = vector3df2.Y;
    }
    if (vector3df3.Z < vector3df2.Z) {
        m_unk_4.Z = vector3df3.Z;
        m_unk_10.Z = vector3df2.Z;
    }
    float amount = m_unk_10.Z - m_unk_4.Z;
    float amount2 = m_unk_10.Y - m_unk_4.Y;
    float amount3 = m_unk_10.X - m_unk_4.X;
    m_unk_1C = amount3;
    m_unk_20 = amount2;
    m_unk_24 = amount;
    m_unk_38 = amount3;
    m_unk_3C = 0.0f;
    m_unk_40 = 0.0f;
    m_unk_2C = amount3;
    m_unk_44 = 0.0f;
    m_unk_48 = amount2;
    m_unk_4C = 0.0f;
    m_unk_30 = amount2;
    m_unk_50 = 0.0f;
    m_unk_54 = 0.0f;
    m_unk_58 = amount;
    m_unk_34 = amount;
    m_unk_28 = amount3 + amount2 + amount;
}
