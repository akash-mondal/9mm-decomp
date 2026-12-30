#include "game/CLevel.h"
#include "game/CZonesManager.h"
#include "functions.h"
#include "globals.h"
#include "game/PlayerComponent.h"
#include "game/CWayPointObject.h"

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

void CLevel::SetDownScale(float value)
{
    m_downScale = value;
}

PlayerComponent *CLevel::GetPlayerComponent()
{
    return m_playerComponent;
}

void CLevel::SetFirstWaypoint(CWayPointObject *value)
{
    m_firstWaypoint = value;
}

void CLevel::RequestEndLevel(bool enabled)
{
    m_unk_168 = 1;
    m_unk_169 = enabled;
}

void CLevel::StartPostEffect(int value)
{
    if (m_postEffects) {
        m_unk_17C = value;
        m_unk_180 = 0;
    }
}
