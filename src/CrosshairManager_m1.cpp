#include "game/CrosshairManager.h"

#pragma clang optimize off
CrosshairManager::CrosshairManager()
    : m_unk_C(ECROSSHAIR_TYPE_0), m_unk_10(true)
{
    m_unk_14 = "pointer";
    m_unk_3C = "pointer_aim";
    m_unk_64 = "pointer_inactive";
    m_unk_8C = "pointer_headshot";

    m_unk_0.push_back(HitIndicator("pointer_multi1", false));
    m_unk_0.push_back(HitIndicator("pointer_multi2", false));
    m_unk_0.push_back(HitIndicator("pointer_multi3", false));
    m_unk_0.push_back(HitIndicator("pointer_multi4", false));
    m_unk_0.push_back(HitIndicator("pointer_multi5", false));
    m_unk_0.push_back(HitIndicator("pointer_multi6", false));
}
#pragma clang optimize on
