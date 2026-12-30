#include "game/HudRadar.h"

void HudRadar::ClearTargets()
{
    m_unk_C.clear();
}

void HudRadar::SetPosition(int x, int y)
{
    m_unk_30.SetPosition(x, y);
    for (int i = 0; i < 10; ++i)
        m_unk_198[i].SetPosition(x, y);
}

void HudRadar::FadeIn()
{
    m_unk_24 = 0;
    m_unk_30.SetAlpha(m_alpha);
    for (int i = 0; i < 10; ++i)
        m_unk_198[i].SetAlpha(m_alpha);
}

void HudRadar::AddTarget(CGameObject *target)
{
    m_unk_C.insert(target);
}

void HudRadar::RemoveTarget(CGameObject *target)
{
    m_unk_C.erase(target);
}

void HudRadar::SetObjective(glitch::core::vector3df &objective)
{
    m_unk_2E = true;
    m_unk_0.X = objective.X;
    m_unk_0.Y = objective.Y;
    m_unk_0.Z = objective.Z;
}

void HudRadar::EnableObjective(bool enabled)
{
    m_unk_2E = enabled;
}

void HudRadar::SetAlpha(float alpha)
{
    m_alpha = alpha;
}

void HudRadar::ShowObjective(bool show)
{
    m_unk_2C = show;
}

void HudRadar::FadeOut()
{
    m_unk_24 = 2000;
}

void HudRadar::HideAll()
{
    m_unk_2C = false;
    m_unk_2D = false;
}

void HudRadar::ShowAll()
{
    if (m_unk_2E)
    {
        m_unk_2C = true;
        m_unk_2D = true;
    }
}
