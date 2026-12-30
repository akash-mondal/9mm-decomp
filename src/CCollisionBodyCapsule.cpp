#include "game/CCollisionBodyCapsule.h"
#include "functions.h"
#include "globals.h"

float CCollisionBodyCapsule::GetHeight()
{
    float amount = m_unk_34 - m_unk_40, v1 = m_unk_30 - m_unk_3C, v3 = m_unk_2C - m_unk_38;
    return sqrtf(v3 * v3 + v1 * v1 + amount * amount);
}
