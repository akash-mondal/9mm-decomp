#include "glitch/ps/PSConstants.h"
#include "game/CBullet.h"
#include <algorithm>

template<typename T>
inline const T &Max(const T &a, const T &b)
{
    return a > b ? a : b;
}

bool CBullet::UpdateBullet(int delta)
{
    if (m_unk_44 <= 0)
        return false;

    m_unk_1C = m_unk_10;

    const int step = delta <= m_unk_44 ? delta : m_unk_44;
    const float time = step;
    m_unk_34.Z -= time * m_unk_4C;
    m_unk_10 = m_unk_10 + m_unk_34 * time + m_unk_28 * time;
    m_unk_44 -= step;
    m_unk_50 += step;
    return true;
}

void CBullet::Launch(const glitch::core::vector3df &start, const glitch::core::vector3df &end, bool isVisible, float speed, glitch::core::vector3df wind, float gravity, int age, float damage)
{
    m_unk_48 = isVisible;
    m_unk_4 = end - start;
    float length = m_unk_4.getLength();
    const float distance = std::max(0.01f, length);
    m_unk_4 *= 1.0f / distance;
    m_unk_40 = speed * 0.001f;
    m_unk_44 = static_cast<int>(distance / m_unk_40);
    m_unk_10 = start;
    m_unk_1C = start;
    m_unk_28 = wind;
    m_unk_4C = gravity;
    m_unk_54 = damage;
    m_unk_34 = m_unk_4 * m_unk_40;
    m_unk_50 = age;
}

CBullet::~CBullet()
{
}

CBullet::CBullet()
    : m_unk_4(0.0f), m_unk_10(0.0f), m_unk_1C(0.0f), m_unk_28(0.0f), m_unk_34(0.0f)
{
}
