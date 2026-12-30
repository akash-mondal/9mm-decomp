#include "game/CLevel.h"
#include "game/CZonesManager.h"
#include "functions.h"
#include "globals.h"

CZonesManager *CLevel::GetZonesManager()
{
    return m_zonesManager;
}

void CLevel::EndCinematicEffect(int value)
{
    m_unk_94 = 0.0f;
    m_unk_98 = value;
}

float CLevel::GetDownScale()
{
    return m_downScale;
}

int CLevel::GetCinematicAlpha()
{
    return static_cast<int>((1.0f - m_unk_90) * 255.0f);
}
