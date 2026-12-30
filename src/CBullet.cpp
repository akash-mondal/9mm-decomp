#include "game/CBullet.h"

bool CBullet::UpdateBullet(int delta)
{
    if (m_unk_44 <= 0)
        return false;

    m_unk_1C = m_unk_10;

    int step = m_unk_44;
    if (delta <= m_unk_44)
        step = delta;

    float fstep = static_cast<float>(step);
    float fall = m_unk_3C - fstep * m_unk_4C;
    m_unk_3C = fall;
    float posZ = fstep * m_unk_30 + (fall * fstep + m_unk_10.Z);
    float posY = fstep * m_unk_2C + (fstep * m_unk_38 + m_unk_10.Y);
    float posX = fstep * m_unk_28 + (fstep * m_unk_34 + m_unk_10.X);
    m_unk_10.X = posX;
    m_unk_10.Y = posY;
    m_unk_10.Z = posZ;
    m_unk_44 -= step;
    m_unk_50 += step;
    return true;
}

CBullet::~CBullet()
{
}

CBullet::CBullet()
    : m_unk_4(0.0f),
      m_unk_10(0.0f),
      m_unk_1C(0.0f),
      m_unk_28(0.0f),
      m_unk_2C(0.0f),
      m_unk_30(0.0f),
      m_unk_34(0.0f),
      m_unk_38(0.0f),
      m_unk_3C(0.0f)
{
}
