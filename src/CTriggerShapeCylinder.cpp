#include "game/CTriggerShapeCylinder.h"
#include "game/Capsule.h"

bool CTriggerShapeCylinder::IntersectWith(const Capsule &capsule)
{
    if (capsule.m_unk_8 > m_unk_18 || m_unk_4.Z > capsule.m_unk_C.Z)
        return false;

    const float deltaX = m_unk_4.X - capsule.m_unk_0;
    const float deltaY = m_unk_4.Y - capsule.m_unk_4;
    const float radius = m_unk_1C + capsule.m_unk_18;
    return !(deltaX * deltaX + deltaY * deltaY > radius * radius);
}
