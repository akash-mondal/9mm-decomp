#include "Menus/HudState.h"
#include "game/CGameObject.h"
#include "functions.h"
#include "globals.h"

void Menus::HudState::RemoveRadarTarget(CGameObject *gameObject)
{
    m_hudRadar.RemoveTarget(gameObject);
}

void Menus::HudState::AddKillNotification(int value, int value2, int value3, bool enabled)
{
    m_mpNotifier.AddKillNotification(value, value2, value3, enabled);
}

void Menus::HudState::AddNotification(int value, int value2)
{
    m_mpNotifier.AddNotification(value, value2);
}

void Menus::HudState::SetCrosshairColorTransform(unsigned int value, unsigned int value2)
{
    m_crosshairManager.SetCrosshairColorTransform(value, value2);
}
