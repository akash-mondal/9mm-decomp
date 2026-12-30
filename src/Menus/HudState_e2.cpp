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

void Menus::HudState::PickNotify(int value, int value2)
{
    m_pickableNotifier.PickNotify(value, value2);
}

void Menus::HudState::ClearRadarTargets()
{
    m_hudRadar.ClearTargets();
}

void Menus::HudState::SetCrosshairPosition(int value, int value2)
{
    m_crosshairManager.SetCrosshairPosition(value, value2);
}

void Menus::HudState::SetCrosshairScale(float value)
{
    m_crosshairManager.SetCrosshairScale(value);
}

void Menus::HudState::ShowHitIndicator(const glitch::core::vector3df &vector3df2)
{
    m_crosshairManager.ShowHitIndicator(vector3df2);
}

void Menus::HudState::AddRadarTarget(CGameObject *gameObject)
{
    m_hudRadar.AddTarget(gameObject);
}

void Menus::HudState::AddXPNotification(int value, int value2)
{
    m_mpNotifier.AddXPNotification(value, value2 & 0xf);
}
