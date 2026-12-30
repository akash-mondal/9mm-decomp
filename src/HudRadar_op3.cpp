#include "game/HudRadar.h"

void HudRadar::RemoveTarget(CGameObject *target)
{
    m_unk_C.erase(target);
}

void HudRadar::ClearTargets()
{
    m_unk_C.clear();
}
